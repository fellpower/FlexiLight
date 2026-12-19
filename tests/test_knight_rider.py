import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

class KnightRiderContract(unittest.TestCase):
    def read(self, path):
        return (ROOT / path).read_text(encoding="utf-8")

    def test_effect_ids_and_animation(self):
        config = self.read("include/led_config.h")
        self.assertIn("Solid,\n    Blink,\n    Pulse,\n    Chase,\n    KnightRider", config)
        animation = self.read("src/led_controller.cpp")
        self.assertIn("constrain(currentConfig->blockLength, 1, count)", animation)
        self.assertIn("count - length", animation)
        self.assertIn("knightDirection = -1", animation)
        self.assertIn("knightDirection = 1", animation)

    def test_tail_configuration(self):
        config = self.read("include/led_config.h")
        self.assertIn("uint16_t tailLength = 3", config)
        animation = self.read("src/led_controller.cpp")
        self.assertIn("length - 1 - offset : offset", animation)
        self.assertIn("currentConfig->tailLength", animation)
        store = self.read("src/settings_store.cpp")
        self.assertEqual(store.count('String(prefix) + "_t"'), 2)
        for page in ("include/web_led.h", "include/web_dashboard.h", "include/web_settings.h"):
            self.assertIn("tailLength", self.read(page))
        self.assertEqual(self.read("include/web_strings.h").count("tailLength:"), 2)

    def test_persistence_and_preview(self):
        store = self.read("src/settings_store.cpp")
        self.assertIn('String(prefix) + "_b"', store)
        web = self.read("src/web_interface.cpp")
        self.assertIn('return "knightRider"', web)
        self.assertIn('preview.blockLength = constrain', web)
        for page in ("include/web_led.h", "include/web_dashboard.h"):
            self.assertIn("blockLength", self.read(page))
        strings = self.read("include/web_strings.h")
        self.assertEqual(strings.count("blockLength:"), 2)

if __name__ == "__main__":
    unittest.main()
