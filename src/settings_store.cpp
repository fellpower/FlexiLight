/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        settings_store.cpp
 *  Description: Persistent settings storage using ESP32 Preferences
 *
 *  Copyright (c) 2026 fellpower
 *
 *  Licensed under the MIT License.
 *  See LICENSE file in the project root for full license information.
 *
 *  Project:
 *  https://github.com/fellpower/FlexiLight
 *
 * ================================================================
 */

#include "settings_store.h"

#include <Preferences.h>
#include <esp_ota_ops.h>
#include <OneWire.h>
#include <string.h>

#include "app_settings.h"
#include "config.h"
#include "cooling_logic.h"


namespace
{
    Preferences preferences;


    constexpr const char *NVS_NAMESPACE =
        "ledstatus";


    constexpr uint16_t SETTINGS_VERSION =
        5;

    bool settingsMigrationDeferred =
        false;
    uint16_t deferredSettingsVersion =
        0;
    uint16_t legacySettingsVersion =
        0;

    bool isPendingOtaBoot()
    {
        const esp_partition_t *runningPartition = esp_ota_get_running_partition();
        if (runningPartition == nullptr)
            return false;

        esp_ota_img_states_t imageState;
        return esp_ota_get_state_partition(runningPartition, &imageState) == ESP_OK &&
               imageState == ESP_OTA_IMG_PENDING_VERIFY;
    }


    uint32_t colorToUint32(
        const CRGB &color)
    {
        return
            (static_cast<uint32_t>(
                 color.r)
             << 16) |

            (static_cast<uint32_t>(
                 color.g)
             << 8) |

            static_cast<uint32_t>(
                color.b);
    }


    CRGB uint32ToColor(
        uint32_t value)
    {
        return CRGB(
            static_cast<uint8_t>(
                (value >> 16) &
                0xFF),

            static_cast<uint8_t>(
                (value >> 8) &
                0xFF),

            static_cast<uint8_t>(
                value &
                0xFF));
    }


    WebLanguage uint8ToLanguage(
        uint8_t value)
    {
        if (
            value ==
            static_cast<uint8_t>(
                WebLanguage::German))
        {
            return
                WebLanguage::German;
        }


        return
            WebLanguage::English;
    }


    void saveStateConfig(
        const char *prefix,
        const LedStateConfig &config)
    {
        String colorKey =
            String(prefix) +
            "_c";

        String effectKey =
            String(prefix) +
            "_e";

        String speedKey =
            String(prefix) +
            "_s";


        preferences.putUInt(
            colorKey.c_str(),
            colorToUint32(
                config.color));


        preferences.putUChar(
            effectKey.c_str(),
            static_cast<uint8_t>(
                config.effect));


        preferences.putUShort(
            speedKey.c_str(),
            config.speedMs);
        preferences.putUShort((String(prefix) + "_b").c_str(), config.blockLength);
        preferences.putUShort((String(prefix) + "_t").c_str(), config.tailLength);
    }


    void loadStateConfig(
        const char *prefix,
        LedStateConfig &config)
    {
        String colorKey =
            String(prefix) +
            "_c";

        String effectKey =
            String(prefix) +
            "_e";

        String speedKey =
            String(prefix) +
            "_s";


        uint32_t defaultColor =
            colorToUint32(
                config.color);


        config.color =
            uint32ToColor(
                preferences.getUInt(
                    colorKey.c_str(),
                    defaultColor));


        config.effect =
            static_cast<EffectType>(
                preferences.getUChar(
                    effectKey.c_str(),
                    static_cast<uint8_t>(
                        config.effect)));


        config.blockLength = preferences.getUShort((String(prefix) + "_b").c_str(), 8);
        config.tailLength = preferences.getUShort((String(prefix) + "_t").c_str(), 3);
        config.speedMs =
            preferences.getUShort(
                speedKey.c_str(),
                config.speedMs);
    }
}


void loadSettings()
{
    /*
     * Always start with compile-time defaults.
     *
     * Any NVS key which does not yet exist therefore automatically
     * falls back to a safe default.
     */

    loadDefaultSettings();
    settingsMigrationDeferred = false;
    deferredSettingsVersion = 0;
    legacyCoolingSensorMigrationPending = false;
    legacySettingsVersion = 0;


    preferences.begin(
        NVS_NAMESPACE,
        true);


    uint16_t storedVersion =
        preferences.getUShort(
            "version",
            0);

    settingsMigrationDeferred = storedVersion > 0 &&
                                storedVersion < SETTINGS_VERSION &&
                                isPendingOtaBoot();
    if (settingsMigrationDeferred)
        deferredSettingsVersion = storedVersion;


    if (storedVersion == 0)
    {
        preferences.end();


#if DEBUG_ENABLED

        Serial.println(
            "[SETTINGS] No valid stored settings found.");

        Serial.println(
            "[SETTINGS] Using defaults.");

#endif


        /*
         * Store fresh defaults so future boots can load them.
         */

        saveSettings();


        return;
    }

    if (storedVersion != 1 && storedVersion != 2 && storedVersion != 3 && storedVersion != 4 && storedVersion != SETTINGS_VERSION)
    {
        preferences.end();
#if DEBUG_ENABLED
        Serial.print("[SETTINGS] Unsupported stored settings version: ");
        Serial.println(storedVersion);
        Serial.println("[SETTINGS] Existing NVS data was left untouched.");
#endif
        return;
    }


    /*
     * ------------------------------------------------------------
     * Global LED settings
     * ------------------------------------------------------------
     */

    settings.ledBrightness =
        preferences.getUChar(
            "brightness",
            settings.ledBrightness);

    settings.ledDataPin =
        preferences.getUChar(
            "led_pin",
            settings.ledDataPin);

    settings.grblRxPin =
        preferences.getUChar(
            "grbl_rx",
            settings.grblRxPin);

    if (storedVersion >= 2)
        settings.fanPwmPin = preferences.getUChar("fan_pwm", settings.fanPwmPin);

    // This key did not exist before schema v4; a missing key keeps D4/GPIO5.
    settings.ds18b20Pin = preferences.getUChar("ds_pin", settings.ds18b20Pin);

    settings.grblBaudRate = preferences.getUInt("grbl_baud", settings.grblBaudRate);
    if (!isValidGrblBaudRate(settings.grblBaudRate))
        settings.grblBaudRate = GRBL_BAUD;

    if (!isValidHardwarePinLayout(
            settings.ledDataPin,
            settings.grblRxPin,
            settings.fanPwmPin,
            settings.ds18b20Pin))
    {
        settings.ledDataPin = LED_DATA_PIN;
        settings.grblRxPin = GRBL_RX_PIN;
        settings.fanPwmPin = FAN_PWM_PIN;
        settings.ds18b20Pin = DS18B20_DATA_PIN;
    }


    settings.ledCount =
        preferences.getUShort(
            "ledcount",
            settings.ledCount);

    if (storedVersion >= 2)
    {
        settings.fanAutomatic = preferences.getBool("fan_auto", settings.fanAutomatic);
        settings.fanManualPercent = preferences.getUChar("fan_manual", settings.fanManualPercent);
        settings.fanMinimumPercent = preferences.getUChar("fan_min", settings.fanMinimumPercent);
        settings.fanTargetTemperatureC = storedVersion >= 3
                                             ? preferences.getUChar("fan_target", settings.fanTargetTemperatureC)
                                             : preferences.getUChar("fan_start", settings.fanTargetTemperatureC);
    }

    if (!isValidCoolingSettings(
            settings.fanManualPercent,
            settings.fanMinimumPercent,
            settings.fanTargetTemperatureC))
    {
        const AppSettings defaults = makeDefaultSettings();
        settings.fanManualPercent = defaults.fanManualPercent;
        settings.fanMinimumPercent = defaults.fanMinimumPercent;
        settings.fanTargetTemperatureC = defaults.fanTargetTemperatureC;
    }

    legacyCoolingSensorMigrationPending = storedVersion >= 2 && storedVersion < SETTINGS_VERSION;
    legacySettingsVersion = legacyCoolingSensorMigrationPending ? storedVersion : 0;
    if (storedVersion >= SETTINGS_VERSION)
    {
        uint8_t count = preferences.getUChar("cool_count", 0);
        const size_t expectedSize = sizeof(settings.coolingSensors);
        if (count <= MAX_COOLING_SENSORS && preferences.getBytesLength("cool_sensors") == expectedSize &&
            preferences.getBytes("cool_sensors", settings.coolingSensors, expectedSize) == expectedSize)
        {
            uint8_t validCount = 0;
            for (uint8_t i = 0; i < count; ++i)
            {
                CoolingSensorConfig candidate = settings.coolingSensors[i];
                candidate.name[sizeof(candidate.name) - 1] = '\0';
                if (candidate.rom[0] != 0x28 || OneWire::crc8(candidate.rom, 7) != candidate.rom[7] ||
                    candidate.targetTemperatureC > 115)
                    continue;
                bool duplicate = false;
                for (uint8_t j = 0; j < validCount; ++j)
                    duplicate |= memcmp(settings.coolingSensors[j].rom, candidate.rom, 8) == 0;
                if (!duplicate)
                    settings.coolingSensors[validCount++] = candidate;
            }
            settings.coolingSensorCount = validCount;
        }
    }


    /*
     * ------------------------------------------------------------
     * Language
     * ------------------------------------------------------------
     */

    settings.language =
        uint8ToLanguage(
            preferences.getUChar(
                "language",
                static_cast<uint8_t>(
                    settings.language)));


    /*
     * ------------------------------------------------------------
     * Web authentication
     * ------------------------------------------------------------
     */

    settings.webAuthEnabled =
        preferences.getBool(
            "auth_en",
            settings.webAuthEnabled);


    settings.webAuthUsername =
        preferences.getString(
            "auth_user",
            settings.webAuthUsername);


    settings.webAuthSalt =
        preferences.getString(
            "auth_salt",
            settings.webAuthSalt);


    settings.webAuthHash =
        preferences.getString(
            "auth_hash",
            settings.webAuthHash);


    /*
     * Safety check:
     *
     * Authentication cannot be active without a username, salt and
     * password hash.
     *
     * This makes a corrupt or incomplete NVS configuration fail
     * safely OPEN instead of permanently locking the user out.
     */

    if (
        settings.webAuthUsername.length() == 0 ||
        settings.webAuthSalt.length() == 0 ||
        settings.webAuthHash.length() == 0)
    {
        settings.webAuthEnabled =
            false;
    }


    /*
     * ------------------------------------------------------------
     * LED states
     * ------------------------------------------------------------
     */

    loadStateConfig(
        "idle",
        settings.idle);


    loadStateConfig(
        "run",
        settings.run);


    loadStateConfig(
        "jog",
        settings.jog);


    loadStateConfig(
        "home",
        settings.home);


    loadStateConfig(
        "hold",
        settings.hold);


    loadStateConfig(
        "door",
        settings.door);


    loadStateConfig(
        "alarm",
        settings.alarm);


    loadStateConfig(
        "tool",
        settings.tool);


    loadStateConfig(
        "check",
        settings.check);


    loadStateConfig(
        "sleep",
        settings.sleep);


    preferences.end();

    if (storedVersion < SETTINGS_VERSION)
    {
        // Keep NVS readable by the previous firmware until an OTA trial boot
        // is confirmed, so rollback remains compatible with the prior schema.
        if (!settingsMigrationDeferred && !legacyCoolingSensorMigrationPending)
            saveSettings();
#if DEBUG_ENABLED
        Serial.printf("[SETTINGS] Settings schema v%u -> v%u %s.\n",
                      storedVersion,
                      SETTINGS_VERSION,
                      settingsMigrationDeferred ? "migration deferred until OTA confirmation" : "migration complete");
#endif
    }


#if DEBUG_ENABLED

    Serial.println(
        "[SETTINGS] Loaded from NVS.");


    Serial.print(
        "[SETTINGS] Language: ");

    Serial.println(
        settings.language ==
                WebLanguage::German
            ? "de"
            : "en");


    Serial.print(
        "[SETTINGS] Web authentication: ");

    Serial.println(
        settings.webAuthEnabled
            ? "ENABLED"
            : "DISABLED");

#endif
}


void saveSettings()
{
    preferences.begin(
        NVS_NAMESPACE,
        false);


    preferences.putUShort(
        "version",
        settingsMigrationDeferred ? deferredSettingsVersion
                                  : legacyCoolingSensorMigrationPending ? legacySettingsVersion : SETTINGS_VERSION);


    /*
     * ------------------------------------------------------------
     * Global LED settings
     * ------------------------------------------------------------
     */

    preferences.putUChar(
        "brightness",
        settings.ledBrightness);

    preferences.putUChar(
        "led_pin",
        settings.ledDataPin);

    preferences.putUChar(
        "grbl_rx",
        settings.grblRxPin);

    preferences.putUInt("grbl_baud", settings.grblBaudRate);

    preferences.putBool("fan_auto", settings.fanAutomatic);
    preferences.putUChar("fan_manual", settings.fanManualPercent);
    preferences.putUChar("fan_min", settings.fanMinimumPercent);
    preferences.putUChar("fan_target", settings.fanTargetTemperatureC);
    preferences.putUChar("fan_start", settings.fanTargetTemperatureC);
    preferences.putUChar("fan_full", settings.fanTargetTemperatureC > 115
                                          ? 125
                                          : settings.fanTargetTemperatureC + 10);
    preferences.putUChar("fan_pwm", settings.fanPwmPin);
    preferences.putUChar("ds_pin", settings.ds18b20Pin);
    preferences.putUChar("cool_count", settings.coolingSensorCount);
    preferences.putBytes("cool_sensors", settings.coolingSensors, sizeof(settings.coolingSensors));


    preferences.putUShort(
        "ledcount",
        settings.ledCount);


    /*
     * ------------------------------------------------------------
     * Language
     * ------------------------------------------------------------
     */

    preferences.putUChar(
        "language",
        static_cast<uint8_t>(
            settings.language));


    /*
     * ------------------------------------------------------------
     * Web authentication
     * ------------------------------------------------------------
     */

    preferences.putBool(
        "auth_en",
        settings.webAuthEnabled);


    preferences.putString(
        "auth_user",
        settings.webAuthUsername);


    preferences.putString(
        "auth_salt",
        settings.webAuthSalt);


    preferences.putString(
        "auth_hash",
        settings.webAuthHash);


    /*
     * ------------------------------------------------------------
     * LED states
     * ------------------------------------------------------------
     */

    saveStateConfig(
        "idle",
        settings.idle);


    saveStateConfig(
        "run",
        settings.run);


    saveStateConfig(
        "jog",
        settings.jog);


    saveStateConfig(
        "home",
        settings.home);


    saveStateConfig(
        "hold",
        settings.hold);


    saveStateConfig(
        "door",
        settings.door);


    saveStateConfig(
        "alarm",
        settings.alarm);


    saveStateConfig(
        "tool",
        settings.tool);


    saveStateConfig(
        "check",
        settings.check);


    saveStateConfig(
        "sleep",
        settings.sleep);


    preferences.end();


#if DEBUG_ENABLED

    Serial.println(
        "[SETTINGS] Saved to NVS.");

#endif
}


void completeSettingsMigration()
{
    if (!settingsMigrationDeferred)
        return;

    settingsMigrationDeferred = false;
    deferredSettingsVersion = 0;
    if (!legacyCoolingSensorMigrationPending)
        saveSettings();

#if DEBUG_ENABLED
    Serial.println("[SETTINGS] Deferred settings migration completed.");
#endif
}


void resetSettings()
{
    settingsMigrationDeferred = false;
    deferredSettingsVersion = 0;

    preferences.begin(
        NVS_NAMESPACE,
        false);


    preferences.clear();


    preferences.end();


    /*
     * Restore compile-time defaults.
     *
     * This intentionally also:
     *
     * - restores English
     * - disables web authentication
     * - removes username/password hash data
     */

    loadDefaultSettings();
    legacySettingsVersion = 0;


    saveSettings();


#if DEBUG_ENABLED

    Serial.println(
        "[SETTINGS] Reset to defaults.");

#endif
}
