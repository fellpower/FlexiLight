import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def source(path):
    return (ROOT / path).read_text(encoding="utf-8")


class OtaRuntimeDiagnosticTests(unittest.TestCase):
    def test_status_exposes_build_hash_and_running_partition_boot_state(self):
        web = source("src/web_interface.cpp")
        status = web[web.index("String buildStatusJson()") :]
        self.assertIn("esp_ota_get_app_elf_sha256(elfSha256, sizeof(elfSha256))", status)
        self.assertIn('"\\\"buildId\\\":\\\""', status)
        self.assertIn("esp_ota_get_running_partition()", status)
        self.assertIn('"\\\"otaPartition\\\":\\\""', status)
        self.assertIn("esp_ota_get_state_partition(runningPartition, &imageState)", status)
        for state in ("new", "pending_verify", "valid", "invalid", "aborted", "undefined"):
            self.assertIn(f'json += "{state}"', status)

    def test_system_page_shows_localized_runtime_ota_diagnostics(self):
        page = source("include/web_sections.h")
        strings = source("include/web_strings.h")
        system_page = page[page.index("inline String buildSystemPage()") : page.index("inline String buildDiagnosticsPage()")]
        for field in ("buildId", "otaPartition", "otaBootState"):
            self.assertIn(f'data-status="{field}"', system_page)
            self.assertEqual(len(re.findall(rf"\b{field}\s*:", strings)), 2)
        self.assertIn("'Build ID'", strings)
        self.assertIn("'Build-Kennung'", strings)

    def test_partition_layout_and_ota_writer_are_not_changed(self):
        partitions = source("partitions_8mb_ota.csv")
        web = source("src/web_interface.cpp")
        self.assertRegex(partitions, r"app0,\s*app,\s*ota_0,\s*0x10000,\s*0x330000")
        self.assertRegex(partitions, r"app1,\s*app,\s*ota_1,\s*0x340000,\s*0x330000")
        self.assertIn("Update.end(true)", web)


if __name__ == "__main__":
    unittest.main()
