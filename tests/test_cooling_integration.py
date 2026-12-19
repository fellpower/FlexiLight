import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def source(relative_path):
    return (ROOT / relative_path).read_text(encoding="utf-8")


class CoolingIntegrationTests(unittest.TestCase):
    def test_settings_layout_and_persisted_hardware_values_are_wired(self):
        settings_page = source("include/web_settings.h")
        common_style = source("include/web_style.h")
        web_interface = source("src/web_interface.cpp")

        self.assertIn("width:calc(100% - 32px);", common_style)
        self.assertIn("max-width:1300px;", common_style)
        self.assertIn("width:calc(100% - 24px);", common_style)
        self.assertIn("html.reserve(\n        90000);", settings_page)
        self.assertIn("const String page = buildSettingsPage();", web_interface)
        self.assertIn("sendPage(page);", web_interface)
        for field in ("ledDataPin", "grblRxPin", "fanPwmPin", "ds18b20Pin", "grblBaud"):
            self.assertRegex(
                settings_page,
                rf"document\.getElementById\('{field}'\)\.value = String\(data\.{field}\)",
            )
        self.assertIn("if (!response.ok) throw new Error('settings_load_failed');", settings_page)
        self.assertIn('id="hardwareSaveButton"', settings_page)
        self.assertIn("loadSettings();", settings_page)
        self.assertIn("saveHardwareSettings", settings_page)

    def test_settings_language_and_hardware_saves_use_shared_settings_api(self):
        settings_page = source("include/web_settings.h")
        language_source = source("include/web_strings.h")

        self.assertIn("function applyPageLanguage(\n    language)", settings_page)
        self.assertIn("setLanguage(\n        language", settings_page)
        self.assertIn("body.set('language', document.getElementById('language').value);", settings_page)
        self.assertIn("fetch('/api/settings/save', { method:'POST', body:body })", settings_page)
        self.assertIn("fetch('/api/settings/save', {method:'POST', body})", settings_page)
        self.assertIn("if (previousLanguage !== currentLanguage)", language_source)

    def test_configurable_hardware_pins_share_four_way_conflict_validation(self):
        config = source("include/config.h")
        app_settings = source("src/app_settings.cpp")
        led_controller = source("src/led_controller.cpp")
        web_settings = source("include/web_settings.h")

        self.assertIn("#define FAN_PWM_PIN D10", config)
        self.assertIn("#define DS18B20_DATA_PIN D4", config)
        self.assertIn("#define FAN_PWM_FREQUENCY 25000", config)
        pin_function = re.search(r"bool isConfigurablePin\(uint8_t pin\)(.*?)\n}", app_settings, re.S)
        self.assertIsNotNone(pin_function)
        self.assertIn("D4", pin_function.group(1))
        self.assertIn("D10", pin_function.group(1))
        self.assertIn("ADD_LEDS_FOR_PIN(D4)", led_controller)
        self.assertIn("ADD_LEDS_FOR_PIN(D10)", led_controller)
        self.assertIn('value="5">D4 / GPIO 5', web_settings)
        self.assertIn('id="ds18b20Pin"', web_settings)
        self.assertIn("defaults.ds18b20Pin = DS18B20_DATA_PIN", app_settings)
        self.assertIn("ledPin != ds18b20Pin", app_settings)
        self.assertIn("grblRxPin != ds18b20Pin", app_settings)
        self.assertIn("fanPwmPin != ds18b20Pin", app_settings)
        self.assertIn("newDs18b20Pin", source("src/web_interface.cpp"))
        self.assertIn('value="9">D10 / GPIO 9', web_settings)

    def test_v1_to_v4_settings_migrate_to_v5_without_losing_rollback_compatibility(self):
        settings_store = source("src/settings_store.cpp")
        self.assertRegex(settings_store, r"SETTINGS_VERSION\s*=\s*5")
        self.assertIn("storedVersion != 1 && storedVersion != 2 && storedVersion != 3 && storedVersion != 4 && storedVersion != SETTINGS_VERSION", settings_store)
        self.assertIn("settingsMigrationDeferred = storedVersion > 0", settings_store)
        self.assertIn("settingsMigrationDeferred ? deferredSettingsVersion", settings_store)
        self.assertIn("legacyCoolingSensorMigrationPending ? legacySettingsVersion : SETTINGS_VERSION", settings_store)
        self.assertIn("void completeSettingsMigration()", settings_store)
        self.assertIn("completeSettingsMigration();", source("src/main.cpp"))
        self.assertIn('preferences.getUChar("ds_pin", settings.ds18b20Pin)', settings_store)
        self.assertIn('preferences.getBytes("cool_sensors", settings.coolingSensors, expectedSize)', settings_store)
        self.assertIn('preferences.putBytes("cool_sensors", settings.coolingSensors', settings_store)
        self.assertIn("legacyCoolingSensorMigrationPending", settings_store)
        self.assertIn("legacyCoolingSensorMigrationPending ? legacySettingsVersion", settings_store)
        migration = re.search(r"if \(storedVersion < SETTINGS_VERSION\)\s*\{.*?saveSettings\(\);", settings_store, re.S)
        self.assertIsNotNone(migration)
        for key in ("fan_auto", "fan_manual", "fan_min", "fan_target", "fan_pwm", "ds_pin"):
            self.assertRegex(settings_store, rf'preferences\.put(?:Bool|UChar)\("{key}"')

    def test_cooling_page_routes_and_complete_localization(self):
        web_interface = source("src/web_interface.cpp")
        web_common = source("include/web_common.h")
        translations = source("include/web_strings.h")

        self.assertIn('"/cooling", HTTP_GET, handleCoolingPage', web_interface)
        self.assertIn('"/api/cooling/status", HTTP_GET, handleCoolingStatus', web_interface)
        self.assertIn('"/api/cooling/settings", HTTP_POST, handleCoolingSave', web_interface)
        self.assertIn('href=\\"/cooling\\"', web_common)
        cooling_page = source("include/web_cooling.h")
        self.assertIn('/assets/translations.js', cooling_page)
        self.assertIn("window.addEventListener('flexilight:languagechange'", cooling_page)
        self.assertIn("message.textContent = tr('coolingSaved')", cooling_page)
        self.assertIn("if (!response.ok) throw", cooling_page)
        self.assertIn("setInterval(refreshCooling, 1000)", cooling_page)
        for element_id in ("coolingOutput", "coolingModeStatus", "coolingSensorCount", "coolingMode",
                           "manualFanPercent", "minimumFanPercent", "saveCoolingSettings",
                           "scanCoolingSensors", "configuredSensors", "discoveredSensors"):
            self.assertIn(f'id="{element_id}"', cooling_page)
        self.assertIn("fetch('/api/cooling/status'", cooling_page)
        self.assertIn("fetch('/api/cooling/settings'", cooling_page)
        self.assertIn("fetch('/api/cooling/scan'", cooling_page)
        for field in ("configuredSensorCount", "discoveredSensorCount", "targetTemperatureC", "requestedPercent", "outputPercent"):
            self.assertIn(field, web_interface)
        for route in ("/api/cooling/scan", "/api/cooling/sensors/add", "/api/cooling/sensors/update", "/api/cooling/sensors/remove"):
            self.assertIn(route, web_interface)
        self.assertNotIn("coolingSensorCrc", cooling_page)
        self.assertIn("dirtySensorEdits.has(sensor.rom)", cooling_page)
        self.assertIn("oneWire.begin(settings.ds18b20Pin)", source("src/cooling_controller.cpp"))

        en_start = translations.index("    en: {")
        de_start = translations.index("    de: {")
        en_keys = set(re.findall(r"(?m)^        ([A-Za-z][A-Za-z0-9_]*):", translations[en_start:de_start]))
        de_keys = set(re.findall(r"(?m)^        ([A-Za-z][A-Za-z0-9_]*):", translations[de_start:]))
        required = {
            "fans", "pageTitleCooling", "coolingStatus", "temperature", "sensorStatus",
            "sensorInitializing", "sensorReady", "sensorError", "fanOutput", "fanControl",
            "coolingMode", "automaticMode", "manualMode", "manualOutput", "minimumFanPower",
            "targetTemperature", "romCrcStatus", "crcValid", "crcInvalid", "crcUnavailable",
            "fanPwmPin", "ds18b20Pin", "saveCoolingSettings", "coolingSaved",
            "coolingSaveFailed", "fanPwmError", "invalidCoolingSettings", "ds18b20RomId",
            "sensorMissing", "sensorInvalidFamily", "sensorInvalidCrc", "sensorReadError",
            "firmwareUpdate", "firmwareUpdateHelp", "firmwareFile", "firmwareChooseFile",
            "firmwareInstall", "firmwareUpdateConfirm", "firmwareUpdateProgress",
            "firmwareUpdateSuccess", "firmwareUpdateFailed", "firmwareImageInvalid",
            "firmwareFirstFlashRejected", "firmwareWrongChip", "firmwareWrongProduct",
            "firmwareNoOtaPartition", "firmwareImageTooLarge", "firmwareUploadRequired",
            "firmwareUploading",
        }
        self.assertTrue(required.issubset(en_keys))
        self.assertTrue(required.issubset(de_keys))

    def test_cooling_status_json_does_not_emit_empty_sensor_valid_field(self):
        web_interface = source("src/web_interface.cpp")
        status_builder = web_interface.split(
            "String buildCoolingStatusJson()", 1
        )[1].split("void handleCoolingStatus()", 1)[0]
        self.assertNotIn('json += ",\\"sensorValid\\":";', status_builder)
        self.assertIn('json += ",\\"outputPercent\\":";', status_builder)

    def test_language_switch_does_not_reload_and_unchanged_labels_are_not_rewritten(self):
        translations = source("include/web_strings.h")
        change_language = translations.split("async function changeLanguage(language)", 1)[1].split("setLanguage(currentLanguage);", 1)[0]
        self.assertNotIn("location.reload", change_language)
        self.assertIn("document.documentElement.lang === 'de'", translations)
        self.assertIn("if (element.textContent !== translatedText)", translations)
        self.assertIn("flexilight:languagechange", translations)

    def test_cooling_updates_are_non_blocking_and_sensor_fault_fails_safe(self):
        controller = source("src/cooling_controller.cpp")
        logic = source("include/cooling_logic.h")
        main = source("src/main.cpp")
        config = source("include/config.h")

        self.assertIn("sensors.setWaitForConversion(false)", controller)
        self.assertIn("DS18B20_CONVERSION_MS", controller)
        self.assertNotIn("delay(", controller)
        self.assertIn("coolingController.update();", main)
        self.assertIn("!sensorValid", logic)
        self.assertIn("? 100", logic)
        self.assertIn("COOLING_AUTO_STOP_HYSTERESIS_DECI_C 5", config)
        self.assertIn("COOLING_PWM_RAMP_INTERVAL_MS 50UL", config)
        self.assertIn("COOLING_PWM_RAMP_DUTY_STEP 8", config)
        self.assertIn("COOLING_FAN_START_BOOST_MS 500UL", config)
        self.assertIn("shouldStartAutomaticCooling", controller)
        self.assertIn("shouldStopAutomaticCooling", controller)
        self.assertIn("failSafeFullSpeed", controller)
        self.assertIn("appliedDuty = maximumDuty", controller)
        self.assertIn("targetPercent < settings.fanMinimumPercent", controller)
        self.assertIn("runtime.filteredTemperatureC += (reading - runtime.filteredTemperatureC) * 0.4f", controller)
        self.assertIn("COOLING_SENSOR_STALE_MS", controller)
        self.assertIn("settings.coolingSensorCount == 0", controller)
        self.assertIn("unavailable", controller)

    def test_cooling_status_refresh_syncs_remote_forms_without_clobbering_edits(self):
        cooling_page = source("include/web_cooling.h")
        status_api = source("src/web_interface.cpp").split(
            "String buildCoolingStatusJson()", 1
        )[1].split("void handleCoolingStatus()", 1)[0]

        for field in ("automatic", "manualPercent", "minimumPercent", "targetTemperatureC"):
            self.assertIn(f'\\"{field}\\"', status_api)
        for control in ("coolingMode", "manualFanPercent", "minimumFanPercent"):
            self.assertIn(f"'{control}'", cooling_page)
        self.assertIn("data.sensors.map(sensor => sensor.requestedPercent", cooling_page)
        self.assertIn("sensor.requestedPercent === maxRequest", cooling_page)
        self.assertIn("dirtySensorEdits", cooling_page)
        self.assertIn("setInterval(refreshCooling, 1000)", cooling_page)
        self.assertIn("coolingDirtyFields.has(id)", cooling_page)
        self.assertIn("document.activeElement === field", cooling_page)
        self.assertIn("coolingDirtyFields.clear()", cooling_page)
        self.assertIn("coolingSaveAwaitingSync", cooling_page)

    def test_ds18b20_rom_identity_validates_family_and_crc(self):
        controller = source("src/cooling_controller.cpp")
        cooling_page = source("include/web_cooling.h")

        self.assertIn("address[0] != 0x28", controller)
        self.assertIn("OneWire::crc8(address, 7) != address[7]", controller)
        self.assertIn("String CoolingController::sensorId() const", controller)
        self.assertIn("result.reserve(16)", controller)
        self.assertIn("sensorUnavailable", cooling_page)
        self.assertIn("MAX_COOLING_SENSORS = 8", source("include/app_settings.h"))

    def test_multi_sensor_control_is_rom_keyed_and_uses_highest_pwm_request(self):
        controller = source("src/cooling_controller.cpp")
        header = source("include/cooling_controller.h")
        logic = source("include/cooling_logic.h")
        self.assertIn("MAX_COOLING_SENSORS = 8", source("include/app_settings.h"))
        self.assertIn("sameRom(runtimeSensors[j].address, config.rom)", controller)
        self.assertIn("runtime.requestedPercent > maximumRequested", controller)
        self.assertIn("config.targetTemperatureC", controller)
        self.assertIn("legacyCoolingSensorMigrationPending && settings.coolingSensorCount == 0 && discoveredCount == 1", controller)
        self.assertIn("discoveredCount > 1", controller)
        self.assertIn("COOLING_SENSOR_STALE_MS", source("include/config.h"))
        self.assertIn("CoolingSensorReading", header)
        self.assertIn("calculateAutomaticFanPercent", controller)
        self.assertIn("settings.coolingSensors", source("src/settings_store.cpp"))

    def test_multi_sensor_ui_is_live_mobile_localized_and_protects_edits(self):
        page = source("include/web_cooling.h")
        style = source("include/web_style.h")
        translations = source("include/web_strings.h")
        for item in ("scanCoolingSensors", "configuredSensors", "discoveredSensors", "sensorUnavailable", "fanRequestWinner"):
            self.assertIn(item, page)
        self.assertIn("setInterval(refreshCooling, 1000)", page)
        self.assertIn("document.activeElement !== name", page)
        self.assertIn("document.activeElement !== target", page)
        self.assertIn("dirtySensorEdits", page)
        self.assertIn("@media(max-width:560px){.cooling-grid", style)
        en_start = translations.index("    en: {")
        de_start = translations.index("    de: {")
        en_keys = set(re.findall(r"(?m)^        ([A-Za-z][A-Za-z0-9_]*):", translations[en_start:de_start]))
        de_keys = set(re.findall(r"(?m)^        ([A-Za-z][A-Za-z0-9_]*):", translations[de_start:]))
        required = {"sensorCount", "configuredSensors", "availableSensors", "scanSensors", "sensorName", "addSensor",
                    "removeSensor", "saveSensor", "noConfiguredSensors", "noAvailableSensors", "sensorUnavailable",
                    "sensorScanFailed", "sensorSaveFailed", "fanRequest", "fanRequestWinner"}
        self.assertTrue(required.issubset(en_keys))
        self.assertTrue(required.issubset(de_keys))

    def test_ota_uses_two_slots_and_rejects_first_flash_images(self):
        partitions = source("partitions_8mb_ota.csv")
        platformio = source("platformio.ini")
        merge_script = source("merge_bin.py")
        web_interface = source("src/web_interface.cpp")
        system_page = source("include/web_sections.h")
        main = source("src/main.cpp")

        self.assertIn("board_build.partitions = partitions_8mb_ota.csv", platformio)
        self.assertIn("app0,       app,  ota_0", partitions)
        self.assertIn("app1,       app,  ota_1", partitions)
        self.assertIn("0x330000", partitions)
        self.assertIn("flexilight-xiao-esp32s3-first-flash.bin", merge_script)
        self.assertIn("flexilight-xiao-esp32s3-ota.bin", merge_script)
        self.assertIn('"/api/system/update", HTTP_POST', web_interface)
        self.assertIn("Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)", web_interface)
        self.assertIn("Update.end(true)", web_interface)
        self.assertIn("isCurrentFactoryImageLayout()", web_interface)
        self.assertIn("ESP32-S3 image chip ID", web_interface)
        self.assertIn("FLEXILIGHT_XIAO_ESP32S3_OTA_V1", web_interface)
        self.assertIn("esp_ota_mark_app_valid_cancel_rollback", main)
        self.assertIn("firmwareConfirmDialog", system_page)

    def test_ota_confirmation_uses_responsive_localized_dialog(self):
        system_page = source("include/web_sections.h")
        translations = source("include/web_strings.h")
        style = source("include/web_style.h")
        ota_script = system_page.split(
            "document.getElementById('firmwareUpdateForm').addEventListener", 1
        )[1].split("document.getElementById('restartButton')", 1)[0]

        self.assertIn('<dialog id="firmwareConfirmDialog"', system_page)
        self.assertIn("firmwareConfirmDialog').showModal()", ota_script)
        self.assertIn("firmwareCancelButton').addEventListener", ota_script)
        self.assertIn("firmwareConfirmButton').addEventListener", ota_script)
        self.assertIn("uploadFirmware();", ota_script)
        self.assertNotIn("confirm(", ota_script)
        self.assertIn("request.send(formData);", ota_script)
        self.assertIn("firmwareUpdateFailed", ota_script)
        self.assertIn("@media(max-width:560px){.firmware-confirm-card", style)

        en_start = translations.index("    en: {")
        de_start = translations.index("    de: {")
        en_keys = set(re.findall(r"(?m)^        ([A-Za-z][A-Za-z0-9_]*):", translations[en_start:de_start]))
        de_keys = set(re.findall(r"(?m)^        ([A-Za-z][A-Za-z0-9_]*):", translations[de_start:]))
        for key in ("firmwareConfirmTitle", "firmwareConfirmMessage", "cancel"):
            self.assertIn(key, en_keys)
            self.assertIn(key, de_keys)


if __name__ == "__main__":
    unittest.main()
