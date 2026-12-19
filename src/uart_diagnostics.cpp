#include "uart_diagnostics.h"

#include <driver/gpio.h>
#include <soc/gpio_reg.h>
#include <soc/gpio_sig_map.h>
#include <soc/io_mux_reg.h>
#include <soc/soc.h>
#include <soc/uart_reg.h>
#include <hal/gpio_types.h>
#include <freertos/FreeRTOS.h>
#include <freertos/portmacro.h>

namespace
{
    constexpr size_t UART_RING_CAPACITY = 1024;
    constexpr size_t UART_RATE_WINDOW_MS = 1000;
    constexpr size_t UART_RATE_STALE_MS = 1500;
    constexpr uint32_t UART_55_PATTERN_MIN_RUN = 4;

    uint8_t uartRing[UART_RING_CAPACITY] = {};
    portMUX_TYPE uartDiagnosticsMux = portMUX_INITIALIZER_UNLOCKED;
    uint64_t uartTotalBytes = 0;
    uint64_t uart55Bytes = 0;
    uint64_t uart55Runs = 0;
    uint32_t uart55CurrentRun = 0;
    uint32_t uart55LongestRun = 0;
    uint32_t uartErrorCounts[5] = {};
    uint32_t uartLastByteAtMs = 0;
    uint32_t uartRateWindowStartedAtMs = 0;
    uint32_t uartRateWindowBytes = 0;
    uint32_t uartBytesPerSecond = 0;
    int8_t uartActiveRxPin = -1;
    uint32_t uartActiveBaudRate = 0;
    uint8_t uartRequestedRxPin = 0;
    uint32_t uartRequestedBaudRate = 0;
    bool uartIsInitialized = false;

    int8_t triState(bool value) { return value ? 1 : 0; }
}

void uartDiagnosticsInitialize(uint8_t requestedRxPin, uint32_t requestedBaud,
                               int8_t actualRxPin, uint32_t actualBaud)
{
    uartRequestedRxPin = requestedRxPin;
    uartRequestedBaudRate = requestedBaud;
    uartActiveRxPin = actualRxPin;
    uartActiveBaudRate = actualBaud;
    // HardwareSerial::begin() has no success return. Treat its observable HAL
    // pin and hardware baud readback as the initialization result, not the inputs.
    const uint32_t difference = actualBaud > requestedBaud ? actualBaud - requestedBaud : requestedBaud - actualBaud;
    uartIsInitialized = actualRxPin >= 0 && actualRxPin == requestedRxPin && requestedBaud != 0 &&
                        actualBaud != 0 && difference <= requestedBaud / 100U;
    uartRateWindowStartedAtMs = millis();
}

void uartDiagnosticsRecordByte(uint8_t value)
{
    const uint32_t now = millis();
    portENTER_CRITICAL(&uartDiagnosticsMux);
    uartRing[uartTotalBytes % UART_RING_CAPACITY] = value;
    ++uartTotalBytes;
    if (value == 0x55)
    {
        ++uart55Bytes;
        if (uart55CurrentRun < UINT32_MAX)
            ++uart55CurrentRun;
        if (uart55CurrentRun > uart55LongestRun)
            uart55LongestRun = uart55CurrentRun;
        if (uart55CurrentRun == UART_55_PATTERN_MIN_RUN)
            ++uart55Runs;
    }
    else
    {
        uart55CurrentRun = 0;
    }
    portEXIT_CRITICAL(&uartDiagnosticsMux);
    portENTER_CRITICAL(&uartDiagnosticsMux);
    uartLastByteAtMs = now;
    portEXIT_CRITICAL(&uartDiagnosticsMux);
    ++uartRateWindowBytes;

    const uint32_t elapsed = now - uartRateWindowStartedAtMs;
    if (elapsed >= UART_RATE_WINDOW_MS)
    {
        uartBytesPerSecond = elapsed > 0
                                 ? static_cast<uint32_t>(
                                       (static_cast<uint64_t>(uartRateWindowBytes) * 1000ULL) / elapsed)
                                 : 0;
        uartRateWindowBytes = 0;
        uartRateWindowStartedAtMs = now;
    }
}

void uartDiagnosticsRecordError(uint8_t errorCode)
{
    // HardwareSerial error values: 1=break, 2=buffer full, 3=FIFO overflow,
    // 4=frame, 5=parity. The callback runs in the Arduino UART event task.
    if (errorCode < 1 || errorCode > 5)
        return;
    portENTER_CRITICAL(&uartDiagnosticsMux);
    if (uartErrorCounts[errorCode - 1] < UINT32_MAX)
        ++uartErrorCounts[errorCode - 1];
    portEXIT_CRITICAL(&uartDiagnosticsMux);
}

UartDiagnosticsSnapshot uartDiagnosticsSnapshot()
{
    const uint32_t now = millis();
    UartDiagnosticsSnapshot snapshot = {};
    snapshot.initialized = uartIsInitialized;
    snapshot.rxPin = uartActiveRxPin;
    snapshot.baudRate = uartActiveBaudRate;
    snapshot.requestedRxPin = uartRequestedRxPin;
    snapshot.requestedBaudRate = uartRequestedBaudRate;

    portENTER_CRITICAL(&uartDiagnosticsMux);
    snapshot.bytesReceived = uartTotalBytes;
    snapshot.lastByteAtMs = uartLastByteAtMs;
    snapshot.bytesPerSecond = uartTotalBytes != 0 && now - uartLastByteAtMs <= UART_RATE_STALE_MS
                                  ? uartBytesPerSecond
                                  : 0;
    snapshot.testPatternBytes = uart55Bytes;
    snapshot.testPatternRuns = uart55Runs;
    snapshot.longestTestPatternRun = uart55LongestRun;
    for (size_t i = 0; i < 5; ++i)
        snapshot.errorCounts[i] = uartErrorCounts[i];
    portEXIT_CRITICAL(&uartDiagnosticsMux);

    const uint32_t ioMux = REG_READ(IO_MUX_GPIO4_REG);
    const uint32_t gpioEnable = REG_READ(GPIO_ENABLE_REG);
    const uint32_t gpioOutput = REG_READ(GPIO_OUT_REG);
    const uint32_t gpioInput = REG_READ(GPIO_IN_REG);
    const uint32_t gpioPad = REG_READ(GPIO_PIN4_REG);
    const uint32_t matrixInput = REG_READ(GPIO_FUNC15_IN_SEL_CFG_REG);
    const uint32_t matrixOutput = REG_READ(GPIO_FUNC4_OUT_SEL_CFG_REG);

    snapshot.gpio4IoMuxRaw = ioMux;
    snapshot.gpio4EnableRaw = gpioEnable;
    snapshot.gpio4OutputRaw = gpioOutput;
    snapshot.gpio4InputRaw = gpioInput;
    snapshot.gpio4PadRaw = gpioPad;
    snapshot.gpio4MatrixInputRaw = matrixInput;
    snapshot.gpio4MatrixOutputRaw = matrixOutput;
    snapshot.uartConf0Raw = REG_READ(UART_CONF0_REG(1));
    snapshot.uartClockDividerRaw = REG_READ(UART_CLKDIV_REG(1));
    snapshot.uartInterruptStatusRaw = REG_READ(UART_INT_ST_REG(1));
    snapshot.uartStatusRaw = REG_READ(UART_STATUS_REG(1));

    snapshot.gpio4InputEnabled = triState((ioMux & FUN_IE) != 0);
    snapshot.gpio4OutputEnabled = triState((gpioEnable & BIT(4)) != 0);
    snapshot.gpio4OpenDrain = triState((gpioPad & GPIO_PIN4_PAD_DRIVER) != 0);
    snapshot.gpio4PullUp = triState((ioMux & FUN_PU) != 0);
    snapshot.gpio4PullDown = triState((ioMux & FUN_PD) != 0);
    snapshot.gpio4LogicLevel = snapshot.gpio4InputEnabled == 1
                                   ? static_cast<int8_t>(gpio_get_level(GPIO_NUM_4))
                                   : -1;
    snapshot.gpio4IoMuxFunction = static_cast<int8_t>((ioMux & MCU_SEL_M) >> MCU_SEL_S);
    snapshot.gpio4MatrixInputEnabled = triState((matrixInput & GPIO_SIG15_IN_SEL) != 0);
    snapshot.gpio4MatrixInputInverted = triState((matrixInput & GPIO_FUNC15_IN_INV_SEL) != 0);
    snapshot.gpio4MatrixInputPin = snapshot.gpio4MatrixInputEnabled == 1
                                       ? static_cast<int8_t>(matrixInput & GPIO_FUNC15_IN_SEL_M)
                                       : -1;
    snapshot.gpio4UartRxRouted = snapshot.gpio4MatrixInputEnabled == 1
                                     ? triState(snapshot.gpio4MatrixInputPin == 4 &&
                                                snapshot.gpio4InputEnabled == 1)
                                     : 0; // GPIO4 has no dedicated UART1 RX IO-MUX function.
    snapshot.gpio4MatrixOutputSignal = static_cast<int16_t>(matrixOutput & GPIO_FUNC4_OUT_SEL_M);
    snapshot.gpio4PeripheralOutputEnableSelected =
        triState((matrixOutput & GPIO_FUNC4_OEN_SEL) != 0);
    snapshot.gpio4OutputEnableInverted = triState((matrixOutput & GPIO_FUNC4_OEN_INV_SEL) != 0);

    snapshot.gpio4EffectiveOutputEnable = snapshot.gpio4PeripheralOutputEnableSelected == 0
                                              ? snapshot.gpio4OutputEnabled
                                              : -1;
    const bool outputEnabledByGpio = snapshot.gpio4EffectiveOutputEnable == 1;
    if (snapshot.gpio4EffectiveOutputEnable < 0)
        snapshot.gpio4MayDriveLine = 1; // conservative: peripheral OEN is not exposed as GPIO readback.
    else if (!outputEnabledByGpio)
        snapshot.gpio4MayDriveLine = 0;
    else if (snapshot.gpio4OpenDrain == 1 &&
             snapshot.gpio4MatrixOutputSignal == SIG_GPIO_OUT_IDX &&
             (gpioOutput & BIT(4)) != 0)
        snapshot.gpio4MayDriveLine = 0; // open-drain high releases the pad.
    else
        snapshot.gpio4MayDriveLine = 1;

    const uint32_t baudDifference = uartActiveBaudRate > uartRequestedBaudRate
                                        ? uartActiveBaudRate - uartRequestedBaudRate
                                        : uartRequestedBaudRate - uartActiveBaudRate;
    const bool baudMatches = uartRequestedBaudRate != 0 &&
                             baudDifference <= (uartRequestedBaudRate / 100U);
    if (uartActiveBaudRate == 0 || uartActiveRxPin != uartRequestedRxPin || !baudMatches)
        snapshot.uartHardwareState = 0;
    else if (uartRequestedRxPin == 4 && snapshot.gpio4UartRxRouted == 1)
        snapshot.uartHardwareState = 1;
    else if (uartRequestedRxPin == 4 && snapshot.gpio4UartRxRouted == 0)
        snapshot.uartHardwareState = 0;
    else
        snapshot.uartHardwareState = -1;

    return snapshot;
}

size_t uartDiagnosticsRead(uint64_t requestedSequence, uint8_t *output,
                           size_t outputCapacity, uint64_t &nextSequence,
                           uint64_t &droppedBytes)
{
    portENTER_CRITICAL(&uartDiagnosticsMux);
    const uint64_t totalBytes = uartTotalBytes;
    const uint64_t oldestSequence = totalBytes > UART_RING_CAPACITY
                                        ? uartTotalBytes - UART_RING_CAPACITY
                                        : 0;
    uint64_t sequence = requestedSequence;
    if (sequence < oldestSequence)
    {
        droppedBytes = oldestSequence - sequence;
        sequence = oldestSequence;
    }
    else
    {
        droppedBytes = 0;
    }
    if (sequence > totalBytes)
        sequence = totalBytes;

    size_t count = 0;
    while (sequence < totalBytes && count < outputCapacity)
    {
        output[count++] = uartRing[sequence % UART_RING_CAPACITY];
        ++sequence;
    }
    nextSequence = sequence;
    portEXIT_CRITICAL(&uartDiagnosticsMux);
    return count;
}
