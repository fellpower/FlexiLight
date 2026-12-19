import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def source(path):
    return (ROOT / path).read_text(encoding="utf-8")


class CoolingSensorFeedbackTests(unittest.TestCase):
    def test_scan_exposes_pending_state_and_waits_for_completion(self):
        controller_header = source("include/cooling_controller.h")
        api = source("src/web_interface.cpp")
        ui = source("include/web_cooling.h")
        self.assertIn("bool isSensorScanPending() const { return scanRequested; }", controller_header)
        self.assertIn('json += ",\\"scanPending\\":";', api)
        self.assertIn("coolingReference->isSensorScanPending()", api)
        self.assertIn("button.textContent = tr('sensorScanning')", ui)
        self.assertIn("while (data.scanPending && Date.now() < deadline)", ui)
        self.assertIn("sensorScanNoNew", ui)
        self.assertIn("sensorScanResults", ui)

    def test_sensor_mutations_report_success_failure_and_guard_buttons(self):
        ui = source("include/web_cooling.h")
        self.assertIn("save: ['sensorSaved', 'sensorSaveFailed']", ui)
        self.assertIn("remove: ['sensorRemoved', 'sensorRemoveFailed']", ui)
        self.assertIn("tr('sensorAdded')", ui)
        self.assertIn("tr('sensorAddFailed')", ui)
        self.assertIn("finally { button.disabled = false; }", ui)
        self.assertIn("finally { button.disabled = false; }", ui)

    def test_all_new_feedback_strings_are_translated_in_german_and_english(self):
        strings = source("include/web_strings.h")
        keys = (
            "sensorScanning", "sensorScanResults", "sensorScanNoNew", "sensorScanTimeout",
            "sensorSaved", "sensorSaveFailed", "sensorAdded", "sensorAddFailed",
            "sensorRemoved", "sensorRemoveFailed",
        )
        for key in keys:
            with self.subTest(key=key):
                self.assertEqual(len(re.findall(rf"\b{key}\s*:", strings)), 2)


if __name__ == "__main__":
    unittest.main()
