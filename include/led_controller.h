/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        led_controller.h
 *  Description: WS2812 machine status LED controller interface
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

#include "config.h"
#include "grbl_parser.h"
#include "led_config.h"

class LedController
{
public:
    LedController();

    void begin();
    void setState(MachineState state);
    void update();

    // Re-apply current runtime settings.
    void refresh();

    // Temporarily preview a color/effect configuration.
    void preview(
        const LedStateConfig &config,
        uint32_t durationMs = 5000);

private:
    CRGB leds[LED_COUNT];

    MachineState currentState;
    const LedStateConfig *currentConfig;

    LedStateConfig previewConfig;

    bool previewActive;
    uint32_t previewUntil;

    unsigned long lastEffectUpdate;

    bool blinkState;
    uint8_t pulseBrightness;
    int8_t pulseDirection;
    uint16_t chasePosition;
    uint16_t knightPosition;
    int8_t knightDirection;

    uint16_t activeLedCount() const;

    void resetEffect();
    void restoreCurrentState();

    void applySolid();
    void applyBlink();
    void applyPulse();
    void applyChase();
    void applyKnightRider();

    const LedStateConfig *configForState(
        MachineState state);
};