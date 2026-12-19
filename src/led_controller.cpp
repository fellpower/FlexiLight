/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        led_controller.cpp
 *  Description: WS2812 machine status LED controller implementation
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

#include "led_controller.h"

#include "app_settings.h"

LedController::LedController()
    : currentState(MachineState::Unknown),
      currentConfig(&LED_STATE_UNKNOWN),
      previewActive(false),
      previewUntil(0),
      lastEffectUpdate(0),
      blinkState(false),
      pulseBrightness(40),
      pulseDirection(1),
      chasePosition(0),
      knightPosition(0),
      knightDirection(1)
{
}

void LedController::begin()
{
#define ADD_LEDS_FOR_PIN(pin) \
    case pin: FastLED.addLeds<WS2812B, pin, GRB>(leds, LED_COUNT); break

    switch (settings.ledDataPin)
    {
        ADD_LEDS_FOR_PIN(D0);
        ADD_LEDS_FOR_PIN(D1);
        ADD_LEDS_FOR_PIN(D2);
        ADD_LEDS_FOR_PIN(D3);
        ADD_LEDS_FOR_PIN(D4);
        ADD_LEDS_FOR_PIN(D5);
        ADD_LEDS_FOR_PIN(D6);
        ADD_LEDS_FOR_PIN(D7);
        ADD_LEDS_FOR_PIN(D8);
        ADD_LEDS_FOR_PIN(D9);
        ADD_LEDS_FOR_PIN(D10);
        default:
            settings.ledDataPin = LED_DATA_PIN;
            FastLED.addLeds<WS2812B, LED_DATA_PIN, GRB>(leds, LED_COUNT);
            break;
    }

#undef ADD_LEDS_FOR_PIN

    FastLED.setBrightness(
        settings.ledBrightness);

    FastLED.clear(true);

#if DEBUG_ENABLED
    Serial.println("[LED] Controller initialized");

    Serial.print("[LED] Count: ");
    Serial.println(settings.ledCount);

    Serial.print("[LED] Data GPIO: ");
    Serial.println(settings.ledDataPin);

    Serial.print("[LED] Brightness: ");
    Serial.println(settings.ledBrightness);
#endif
}

uint16_t LedController::activeLedCount() const
{
    if (settings.ledCount < 1)
    {
        return 1;
    }

    if (settings.ledCount > LED_COUNT)
    {
        return LED_COUNT;
    }

    return settings.ledCount;
}

void LedController::resetEffect()
{
    lastEffectUpdate = 0;

    blinkState = false;

    pulseBrightness = 40;
    pulseDirection = 1;

    chasePosition = 0;
    knightPosition = 0;
    knightDirection = 1;
}

void LedController::setState(
    MachineState state)
{
    if (
        state == currentState &&
        !previewActive)
    {
        return;
    }

    previewActive = false;

    currentState = state;

    currentConfig =
        configForState(state);

    resetEffect();

#if DEBUG_ENABLED
    Serial.print("[LED] State: ");

    Serial.println(
        GrblParser::stateToString(state));
#endif

    if (
        currentConfig->effect ==
        EffectType::Solid)
    {
        applySolid();
    }
}

void LedController::refresh()
{
    previewActive = false;

    currentConfig =
        configForState(currentState);

    resetEffect();

    FastLED.setBrightness(
        settings.ledBrightness);

    if (
        currentConfig->effect ==
        EffectType::Solid)
    {
        applySolid();
    }
}

void LedController::preview(
    const LedStateConfig &config,
    uint32_t durationMs)
{
    previewConfig = config;

    currentConfig =
        &previewConfig;

    previewActive = true;

    previewUntil =
        millis() + durationMs;

    resetEffect();

#if DEBUG_ENABLED
    Serial.println(
        "[LED] Preview started");
#endif

    if (
        currentConfig->effect ==
        EffectType::Solid)
    {
        applySolid();
    }
}

void LedController::restoreCurrentState()
{
    previewActive = false;

    currentConfig =
        configForState(currentState);

    resetEffect();

#if DEBUG_ENABLED
    Serial.println(
        "[LED] Preview ended");
#endif

    if (
        currentConfig->effect ==
        EffectType::Solid)
    {
        applySolid();
    }
}

void LedController::update()
{
    if (
        previewActive &&
        static_cast<int32_t>(
            millis() - previewUntil) >= 0)
    {
        restoreCurrentState();
    }

    switch (currentConfig->effect)
    {
    case EffectType::Solid:
        break;

    case EffectType::Blink:
        applyBlink();
        break;

    case EffectType::Pulse:
        applyPulse();
        break;

    case EffectType::Chase:
        applyChase();
        break;

    case EffectType::KnightRider:
        applyKnightRider();
        break;
    }
}

void LedController::applySolid()
{
    fill_solid(
        leds,
        LED_COUNT,
        CRGB::Black);

    fill_solid(
        leds,
        activeLedCount(),
        currentConfig->color);

    FastLED.setBrightness(
        settings.ledBrightness);

    FastLED.show();
}

void LedController::applyBlink()
{
    if (
        millis() - lastEffectUpdate <
        currentConfig->speedMs)
    {
        return;
    }

    lastEffectUpdate =
        millis();

    blinkState =
        !blinkState;

    fill_solid(
        leds,
        LED_COUNT,
        CRGB::Black);

    if (blinkState)
    {
        fill_solid(
            leds,
            activeLedCount(),
            currentConfig->color);
    }

    FastLED.setBrightness(
        settings.ledBrightness);

    FastLED.show();
}

void LedController::applyPulse()
{
    if (
        millis() - lastEffectUpdate <
        currentConfig->speedMs)
    {
        return;
    }

    lastEffectUpdate =
        millis();

    if (pulseDirection > 0)
    {
        if (pulseBrightness >= 245)
        {
            pulseBrightness = 255;

            pulseDirection = -1;
        }
        else
        {
            pulseBrightness += 10;
        }
    }
    else
    {
        if (pulseBrightness <= 50)
        {
            pulseBrightness = 40;

            pulseDirection = 1;
        }
        else
        {
            pulseBrightness -= 10;
        }
    }

    fill_solid(
        leds,
        LED_COUNT,
        CRGB::Black);

    fill_solid(
        leds,
        activeLedCount(),
        currentConfig->color);

    uint8_t scaledBrightness =
        map(
            pulseBrightness,
            0,
            255,
            0,
            settings.ledBrightness);

    FastLED.setBrightness(
        scaledBrightness);

    FastLED.show();
}

void LedController::applyChase()
{
    if (
        millis() - lastEffectUpdate <
        currentConfig->speedMs)
    {
        return;
    }

    lastEffectUpdate =
        millis();

    fill_solid(
        leds,
        LED_COUNT,
        CRGB::Black);

    uint16_t count =
        activeLedCount();

    const uint8_t chaseLength = 8;

    for (
        uint8_t i = 0;
        i < chaseLength;
        i++)
    {
        uint16_t index =
            (chasePosition + i) %
            count;

        uint8_t brightness =
            map(
                i,
                0,
                chaseLength - 1,
                50,
                255);

        CRGB color =
            currentConfig->color;

        color.nscale8_video(
            brightness);

        leds[index] =
            color;
    }

    chasePosition++;

    if (
        chasePosition >= count)
    {
        chasePosition = 0;
    }

    FastLED.setBrightness(
        settings.ledBrightness);

    FastLED.show();
}

void LedController::applyKnightRider()
{
    const uint16_t count = activeLedCount();
    const uint16_t length = constrain(currentConfig->blockLength, 1, count);
    const uint16_t limit = count - length;
    if (lastEffectUpdate != 0 && (limit == 0 || millis() - lastEffectUpdate < currentConfig->speedMs))
        return;

    fill_solid(leds, LED_COUNT, CRGB::Black);
    const uint16_t tail = min(currentConfig->tailLength, static_cast<uint16_t>(length - 1));
    for (uint16_t offset = 0; offset < length; ++offset)
    {
        // Distance from the leading edge, using the direction of this frame.
        const uint16_t distance = knightDirection > 0 ? length - 1 - offset : offset;
        CRGB color = currentConfig->color;
        if (tail > 0 && distance >= length - tail)
        {
            const uint16_t remaining = length - distance;
            const uint8_t level = static_cast<uint8_t>((255UL * remaining) / (tail + 1));
            color.nscale8_video(level);
        }
        leds[knightPosition + offset] = color;
    }
    FastLED.setBrightness(settings.ledBrightness);
    FastLED.show();
    lastEffectUpdate = millis();

    if (limit == 0)
        return;
    if (knightPosition == limit)
        knightDirection = -1;
    else if (knightPosition == 0)
        knightDirection = 1;
    knightPosition = static_cast<uint16_t>(static_cast<int>(knightPosition) + knightDirection);
}

const LedStateConfig *
LedController::configForState(
    MachineState state)
{
    switch (state)
    {
    case MachineState::Idle:
        return &settings.idle;

    case MachineState::Run:
        return &settings.run;

    case MachineState::Jog:
        return &settings.jog;

    case MachineState::Home:
        return &settings.home;

    case MachineState::Hold:
        return &settings.hold;

    case MachineState::Door:
        return &settings.door;

    case MachineState::Alarm:
        return &settings.alarm;

    case MachineState::Tool:
        return &settings.tool;

    case MachineState::Check:
        return &settings.check;

    case MachineState::Sleep:
        return &settings.sleep;

    case MachineState::Disconnected:
    case MachineState::Unknown:
    default:
        return &LED_STATE_UNKNOWN;
    }
}
