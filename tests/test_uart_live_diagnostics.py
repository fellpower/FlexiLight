import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def source(path):
    return (ROOT / path).read_text(encoding="utf-8")


class UartLiveDiagnosticsTests(unittest.TestCase):
    def test_raw_capture_is_passive_and_precedes_parser(self):
        main = source("src/main.cpp")
        capture = main.index("uartDiagnosticsRecordByte(static_cast<uint8_t>(c));")
        parser = main.index("parser.processByte(c);", capture)
        self.assertLess(capture, parser)
        self.assertIn("GrblSerial.begin(", main)
        self.assertIn("settings.grblRxPin,\n      -1", main)
        self.assertIn("uartDiagnosticsInitialize(settings.grblRxPin, settings.grblBaudRate,", main)
        self.assertIn("uart_get_RxPin(1), GrblSerial.baudRate()", main)

    def test_fixed_ring_and_bounded_reads(self):
        diagnostics = source("src/uart_diagnostics.cpp")
        web = source("src/web_interface.cpp")
        self.assertIn("constexpr size_t UART_RING_CAPACITY = 1024;", diagnostics)
        self.assertIn("uint8_t uartRing[UART_RING_CAPACITY]", diagnostics)
        self.assertIn("count < outputCapacity", diagnostics)
        self.assertIn("uint8_t bytes[160]", web)
        self.assertTrue('dropped' in web, "ring-overflow count is not exposed")

    def test_parser_counts_completed_valid_and_invalid_status_reports(self):
        parser = source("src/grbl_parser.cpp")
        header = source("include/grbl_parser.h")
        self.assertIn("++validStatusCount;", parser)
        self.assertIn("++invalidStatusCount;", parser)
        self.assertIn("uint32_t getValidStatusCount() const;", header)
        self.assertIn("uint32_t getInvalidStatusCount() const;", header)

    def test_status_api_and_console_route_are_authenticated_and_no_store(self):
        web = source("src/web_interface.cpp")
        for field in ("uartInitialized", "uartHardwareState", "uartRxPin", "uartBaud", "uartBytesReceived",
                      "uartBytesPerSecond", "uartValidStatuses", "uartInvalidStatuses",
                      "uart55Bytes", "uart55Runs", "uartFrameErrors", "gpio4MayDriveLine",
                      "gpio4MatrixOutputSignal", "gpio4OenInverted", "gpio4IoMuxRaw",
                      "uartLastByteAgeMs", "uartLastValidStatusAgeMs"):
            self.assertTrue(field in web, f"missing API field {field}")
        self.assertIn('server.on("/api/diagnostics/uart/live", HTTP_GET, handleUartLiveData)', web)
        self.assertIn("if (!requireAuthentication())", web)
        self.assertIn("server.sendHeader(\"Cache-Control\", \"no-store\")", web)
        self.assertIn("/api/diagnostics/uart/live?since=", source("include/web_sections.h"))

    def test_diagnostics_ui_and_all_new_labels_are_localized(self):
        page = source("include/web_sections.h")
        strings = source("include/web_strings.h")
        keys = ("uartInitialized", "uartBytesReceived", "uartBytesPerSecond", "uartValidStatuses",
                "uartInvalidStatuses", "uartLastByte", "uartLastValidStatus", "uartLiveConsole",
                "uartConsoleStart", "uartConsoleStop", "uartConsoleClear", "uartConsoleAutoscroll",
                "uartConsoleCopy", "uartConsoleDisplay", "uartConsoleStopped", "uartConsoleRunning",
                "uartConsoleDropped", "uartConsoleCopied", "uartConsoleCopyFailed",
                "requestFailedRetrying", "gpio4HardwareDiagnostics", "uartHardwareState",
                "gpio4LogicLevel", "gpio4InputEnabled", "gpio4GpioOutputEnable",
                "gpio4EffectiveOutputEnable", "gpio4MayDriveLine", "gpio4OutputMode",
                "gpio4PullUp", "gpio4PullDown", "gpio4IoMuxFunction", "gpio4MatrixInput",
                "gpio4MatrixOutput", "rawRegisterValues", "gpio4DiagnosticNote", "inverted", "uart55Bytes",
                "uart55Runs", "uart55LongestRun", "uartBreakErrors", "uartBufferFullErrors",
                "uartFifoOverflowErrors", "uartFrameErrors", "uartParityErrors", "verified",
                "failed", "unknown", "enabled", "disabled", "high", "low",
                "pushPull", "openDrain")
        self.assertTrue("start.addEventListener" in page, "live-console start handler missing")
        self.assertTrue("stop.addEventListener" in page, "live-console stop handler missing")
        self.assertTrue("uartConsoleClear" in page, "clear control missing")
        self.assertTrue("navigator.clipboard.writeText" in page, "copy control missing")
        self.assertIn("retryDelay=Math.min(retryDelay*2,4000)", page)
        self.assertIn("requestFailedRetrying", page)
        self.assertNotIn("message.textContent=trKey('requestFailed');setActive(false)", page)
        self.assertIn("'\\\\x'+value.toString(16)", page)
        for key in keys:
            with self.subTest(key=key):
                self.assertEqual(len(re.findall(rf"\b{key}\s*:", strings)), 2)

    def test_firmware_version_bumped_without_changing_pins_or_ota_layout(self):
        config = source("include/config.h")
        self.assertIn('#define FIRMWARE_VERSION "0.2.4"', config)
        self.assertIn("#define LED_DATA_PIN D2", config)
        self.assertIn("#define GRBL_RX_PIN D8", config)
        self.assertIn("#define FAN_PWM_PIN D10", config)
        self.assertIn("#define DS18B20_DATA_PIN D4", config)
        partitions = source("partitions_8mb_ota.csv")
        self.assertRegex(partitions, r"app0,\s*app,\s*ota_0,\s*0x10000,\s*0x330000")
        self.assertRegex(partitions, r"app1,\s*app,\s*ota_1,\s*0x340000,\s*0x330000")

    def test_gpio4_reads_all_drive_enable_sources_and_preserves_raw_registers(self):
        diagnostics = source("src/uart_diagnostics.cpp")
        self.assertIn("REG_READ(GPIO_FUNC4_OUT_SEL_CFG_REG)", diagnostics)
        self.assertIn("GPIO_FUNC4_OEN_SEL", diagnostics)
        self.assertIn("GPIO_FUNC4_OEN_INV_SEL", diagnostics)
        self.assertIn("GPIO_FUNC4_OUT_SEL_M", diagnostics)
        self.assertIn("GPIO_FUNC15_IN_SEL_CFG_REG", diagnostics)
        self.assertIn("GPIO_ENABLE_REG", diagnostics)
        self.assertIn("IO_MUX_GPIO4_REG", diagnostics)
        self.assertIn("UART_INT_ST_REG(1)", diagnostics)
        self.assertIn("gpio4EffectiveOutputEnable", diagnostics)
        self.assertIn("gpio4EffectiveOutputEnable < 0", diagnostics)

    def test_uart_error_callback_only_counts_reported_events(self):
        main = source("src/main.cpp")
        diagnostics = source("src/uart_diagnostics.cpp")
        self.assertIn("GrblSerial.onReceiveError", main)
        self.assertIn("uartDiagnosticsRecordError", main)
        self.assertIn("UART_55_PATTERN_MIN_RUN = 4", diagnostics)
        self.assertIn("uartErrorCounts[errorCode - 1]", diagnostics)


if __name__ == "__main__":
    unittest.main()
