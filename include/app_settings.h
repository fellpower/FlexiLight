/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        app_settings.h
 *  Description: Runtime configurable application settings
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

#pragma once

#include <Arduino.h>
#include <FastLED.h>

#include "led_config.h"


enum class WebLanguage : uint8_t
{
    English = 0,
    German = 1
};

constexpr uint8_t MAX_COOLING_SENSORS = 8;
constexpr size_t COOLING_SENSOR_NAME_LENGTH = 25;

struct CoolingSensorConfig
{
    uint8_t rom[8];
    char name[COOLING_SENSOR_NAME_LENGTH];
    uint8_t targetTemperatureC;
};


struct AppSettings
{
    uint8_t ledDataPin;
    uint8_t grblRxPin;
    uint8_t fanPwmPin;
    uint8_t ds18b20Pin;
    uint32_t grblBaudRate;
    uint16_t ledCount;
    uint8_t ledBrightness;

    bool fanAutomatic;
    uint8_t fanManualPercent;
    uint8_t fanMinimumPercent;
    uint8_t fanTargetTemperatureC;
    uint8_t coolingSensorCount;
    CoolingSensorConfig coolingSensors[MAX_COOLING_SENSORS];

    WebLanguage language;


    /*
     * ------------------------------------------------------------
     * Web authentication
     * ------------------------------------------------------------
     *
     * The actual password is NEVER stored.
     *
     * Only:
     * - username
     * - random salt
     * - salted SHA-256 hash
     *
     * are persisted in NVS.
     */

    bool webAuthEnabled;

    String webAuthUsername;

    String webAuthSalt;

    String webAuthHash;


    /*
     * ------------------------------------------------------------
     * LED states
     * ------------------------------------------------------------
     */

    LedStateConfig idle;
    LedStateConfig run;
    LedStateConfig jog;
    LedStateConfig home;
    LedStateConfig hold;
    LedStateConfig door;
    LedStateConfig alarm;
    LedStateConfig tool;
    LedStateConfig check;
    LedStateConfig sleep;
};


extern AppSettings settings;
extern bool legacyCoolingSensorMigrationPending;


AppSettings makeDefaultSettings();

void loadDefaultSettings();

bool isConfigurablePin(uint8_t pin);
bool isValidHardwarePinLayout(uint8_t ledPin, uint8_t grblRxPin, uint8_t fanPwmPin, uint8_t ds18b20Pin);
bool isValidGrblBaudRate(uint32_t baudRate);
