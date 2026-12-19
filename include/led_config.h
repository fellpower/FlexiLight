/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        led_config.h
 *  Description: LED colors and visual state configuration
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

#include <FastLED.h>

// ================================================================
// Effect types
// ================================================================

enum class EffectType
{
    Solid,
    Blink,
    Pulse,
    Chase,
    KnightRider
};

// ================================================================
// State visual configuration
// ================================================================

struct LedStateConfig
{
    CRGB color;
    EffectType effect;
    uint16_t speedMs;
    uint16_t blockLength;
    uint16_t tailLength;

    LedStateConfig(CRGB color = CRGB::Black, EffectType effect = EffectType::Solid,
                   uint16_t speedMs = 0, uint16_t blockLength = 8, uint16_t tailLength = 3)
        : color(color), effect(effect), speedMs(speedMs), blockLength(blockLength), tailLength(tailLength) {}
};

// ================================================================
// Machine state colors / effects
// ================================================================

static const LedStateConfig LED_STATE_IDLE = {
    CRGB::White,
    EffectType::Solid,
    0};

static const LedStateConfig LED_STATE_RUN = {
    CRGB::White,
    EffectType::Solid,
    0};

static const LedStateConfig LED_STATE_JOG = {
    CRGB::Green,
    EffectType::Solid,
    0};

static const LedStateConfig LED_STATE_HOME = {
    CRGB::Cyan,
    EffectType::Chase,
    60};

static const LedStateConfig LED_STATE_HOLD = {
    CRGB::Yellow,
    EffectType::Pulse,
    20};

static const LedStateConfig LED_STATE_DOOR = {
    CRGB::Yellow,
    EffectType::Pulse,
    20};

static const LedStateConfig LED_STATE_ALARM = {
    CRGB::Red,
    EffectType::Blink,
    350};

static const LedStateConfig LED_STATE_TOOL = {
    CRGB::Blue,
    EffectType::Pulse,
    25};

static const LedStateConfig LED_STATE_CHECK = {
    CRGB::Magenta,
    EffectType::Solid,
    0};

static const LedStateConfig LED_STATE_SLEEP = {
    CRGB::Black,
    EffectType::Solid,
    0};

static const LedStateConfig LED_STATE_UNKNOWN = {
    CRGB::Black,
    EffectType::Solid,
    0};

static const LedStateConfig LED_STATE_DISCONNECTED = {
    CRGB::Black,
    EffectType::Solid,
    0};