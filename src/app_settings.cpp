/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        app_settings.cpp
 *  Description: Runtime application settings and defaults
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

#include "app_settings.h"

#include "config.h"

#include <string.h>


AppSettings settings;
bool legacyCoolingSensorMigrationPending = false;


AppSettings makeDefaultSettings()
{
    AppSettings defaults;


    /*
     * ------------------------------------------------------------
     * Global LED settings
     * ------------------------------------------------------------
     */

    defaults.ledDataPin = LED_DATA_PIN;

    defaults.grblRxPin = GRBL_RX_PIN;
    defaults.fanPwmPin = FAN_PWM_PIN;
    defaults.ds18b20Pin = DS18B20_DATA_PIN;
    defaults.grblBaudRate = GRBL_BAUD;

    defaults.ledCount =
        LED_COUNT;

    defaults.ledBrightness =
        LED_BRIGHTNESS;

    defaults.fanAutomatic = true;
    defaults.fanManualPercent = 0;
    defaults.fanMinimumPercent = 25;
    defaults.fanTargetTemperatureC = 40;
    defaults.coolingSensorCount = 0;
    memset(defaults.coolingSensors, 0, sizeof(defaults.coolingSensors));


    /*
     * ------------------------------------------------------------
     * Web interface
     * ------------------------------------------------------------
     */

    defaults.language =
        WebLanguage::English;


    /*
     * Web authentication is intentionally disabled by default.
     *
     * This prevents a fresh device or restored configuration from
     * locking the user out of the web interface.
     */

    defaults.webAuthEnabled =
        false;

    defaults.webAuthUsername =
        "admin";

    defaults.webAuthSalt =
        "";

    defaults.webAuthHash =
        "";


    /*
     * ------------------------------------------------------------
     * LED states
     * ------------------------------------------------------------
     */

    defaults.idle = {
        CRGB::White,
        EffectType::Solid,
        1};


    defaults.run = {
        CRGB::White,
        EffectType::Solid,
        1};


    defaults.jog = {
        CRGB::Green,
        EffectType::Solid,
        1};


    defaults.home = {
        CRGB::Cyan,
        EffectType::Chase,
        60};


    defaults.hold = {
        CRGB::Yellow,
        EffectType::Pulse,
        20};


    defaults.door = {
        CRGB::Yellow,
        EffectType::Pulse,
        20};


    defaults.alarm = {
        CRGB::Red,
        EffectType::Blink,
        350};


    defaults.tool = {
        CRGB::Blue,
        EffectType::Pulse,
        25};


    defaults.check = {
        CRGB::Magenta,
        EffectType::Solid,
        1};


    defaults.sleep = {
        CRGB::Black,
        EffectType::Solid,
        1};


    return defaults;
}


void loadDefaultSettings()
{
    settings =
        makeDefaultSettings();
    legacyCoolingSensorMigrationPending = false;
}


bool isConfigurablePin(uint8_t pin)
{
    return pin == D0 || pin == D1 || pin == D2 || pin == D3 || pin == D4 ||
           pin == D5 || pin == D6 || pin == D7 || pin == D8 ||
           pin == D9 || pin == D10;
}

bool isValidHardwarePinLayout(uint8_t ledPin, uint8_t grblRxPin, uint8_t fanPwmPin, uint8_t ds18b20Pin)
{
    return isConfigurablePin(ledPin) &&
           isConfigurablePin(grblRxPin) &&
           isConfigurablePin(fanPwmPin) &&
           isConfigurablePin(ds18b20Pin) &&
           ledPin != grblRxPin &&
           ledPin != fanPwmPin &&
           ledPin != ds18b20Pin &&
           grblRxPin != fanPwmPin &&
           grblRxPin != ds18b20Pin &&
           fanPwmPin != ds18b20Pin;
}

bool isValidGrblBaudRate(uint32_t baudRate)
{
    return baudRate == 9600 || baudRate == 19200 || baudRate == 38400 ||
           baudRate == 57600 || baudRate == 115200 || baudRate == 230400;
}
