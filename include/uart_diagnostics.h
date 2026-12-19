#pragma once

#include <Arduino.h>

struct UartDiagnosticsSnapshot
{
    bool initialized;
    int8_t rxPin;
    uint32_t baudRate;
    uint8_t requestedRxPin;
    uint32_t requestedBaudRate;
    uint64_t bytesReceived;
    uint32_t bytesPerSecond;
    uint32_t lastByteAtMs;
    uint64_t testPatternBytes;
    uint64_t testPatternRuns;
    uint32_t longestTestPatternRun;
    uint32_t errorCounts[5];

    uint32_t gpio4IoMuxRaw;
    uint32_t gpio4EnableRaw;
    uint32_t gpio4OutputRaw;
    uint32_t gpio4InputRaw;
    uint32_t gpio4PadRaw;
    uint32_t gpio4MatrixInputRaw;
    uint32_t gpio4MatrixOutputRaw;
    uint32_t uartConf0Raw;
    uint32_t uartClockDividerRaw;
    uint32_t uartInterruptStatusRaw;
    uint32_t uartStatusRaw;

    int8_t gpio4InputEnabled;
    int8_t gpio4OutputEnabled;
    int8_t gpio4EffectiveOutputEnable;
    int8_t gpio4OpenDrain;
    int8_t gpio4PullUp;
    int8_t gpio4PullDown;
    int8_t gpio4LogicLevel;
    int8_t gpio4IoMuxFunction;
    int8_t gpio4MatrixInputEnabled;
    int8_t gpio4MatrixInputInverted;
    int8_t gpio4MatrixInputPin;
    int8_t gpio4UartRxRouted;
    int16_t gpio4MatrixOutputSignal;
    int8_t gpio4PeripheralOutputEnableSelected;
    int8_t gpio4OutputEnableInverted;
    int8_t gpio4MayDriveLine;
    int8_t uartHardwareState;
};

void uartDiagnosticsInitialize(uint8_t requestedRxPin, uint32_t requestedBaud,
                               int8_t actualRxPin, uint32_t actualBaud);
void uartDiagnosticsRecordByte(uint8_t value);
void uartDiagnosticsRecordError(uint8_t errorCode);
UartDiagnosticsSnapshot uartDiagnosticsSnapshot();
size_t uartDiagnosticsRead(uint64_t requestedSequence, uint8_t *output,
                           size_t outputCapacity, uint64_t &nextSequence,
                           uint64_t &droppedBytes);
