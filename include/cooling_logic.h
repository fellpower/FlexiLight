#pragma once

#include "config.h"

#include <stdint.h>

constexpr bool isValidCoolingSettings(
    uint8_t manualPercent,
    uint8_t minimumPercent,
    uint8_t targetTemperatureC)
{
    return manualPercent <= 100 &&
           minimumPercent <= 100 &&
           targetTemperatureC <= 115;
}

constexpr bool shouldStartAutomaticCooling(
    int16_t temperatureDeciC,
    uint8_t targetTemperatureC)
{
    return temperatureDeciC >
           static_cast<int16_t>(targetTemperatureC) * 10 + COOLING_AUTO_HYSTERESIS_DECI_C;
}

constexpr bool shouldStopAutomaticCooling(
    int16_t temperatureDeciC,
    uint8_t targetTemperatureC)
{
    return temperatureDeciC <=
           static_cast<int16_t>(targetTemperatureC) * 10 - COOLING_AUTO_STOP_HYSTERESIS_DECI_C;
}

// The minimum duty is maintained through the setpoint deadband. Above it,
// output ramps linearly to 100% over 10 C; sensor faults always fail safe.
constexpr uint8_t calculateAutomaticFanPercent(
    bool sensorValid,
    int16_t temperatureDeciC,
    uint8_t minimumPercent,
    uint8_t targetTemperatureC)
{
    return (!sensorValid || minimumPercent > 100 || targetTemperatureC > 115)
               ? 100
               : temperatureDeciC <= static_cast<int16_t>(targetTemperatureC) * 10 + COOLING_AUTO_HYSTERESIS_DECI_C
                     ? minimumPercent
                     : temperatureDeciC >= static_cast<int16_t>(targetTemperatureC) * 10 + COOLING_AUTO_RAMP_DECI_C
                           ? 100
                           : static_cast<uint8_t>(
                                 minimumPercent +
                                 ((100U - minimumPercent) *
                                  static_cast<uint16_t>(temperatureDeciC - (static_cast<int16_t>(targetTemperatureC) * 10 + COOLING_AUTO_HYSTERESIS_DECI_C))) /
                                     static_cast<uint16_t>(COOLING_AUTO_RAMP_DECI_C - COOLING_AUTO_HYSTERESIS_DECI_C));
}

static_assert(calculateAutomaticFanPercent(false, 400, 25, 40) == 100,
              "Automatic cooling must fail safe to full fan on sensor error.");
static_assert(calculateAutomaticFanPercent(true, 399, 25, 40) == 25,
              "Automatic cooling must maintain minimum output below the setpoint.");
static_assert(calculateAutomaticFanPercent(true, 404, 25, 40) == 25,
              "Automatic cooling must remain steady inside its setpoint deadband.");
static_assert(calculateAutomaticFanPercent(true, 452, 25, 40) == 62,
              "Automatic cooling must ramp smoothly toward full output.");
static_assert(calculateAutomaticFanPercent(true, 500, 25, 40) == 100,
              "Automatic cooling must reach full output 10 C above its setpoint.");
static_assert(shouldStartAutomaticCooling(406, 40),
              "Automatic cooling should start above its upper hysteresis threshold.");
static_assert(!shouldStartAutomaticCooling(405, 40),
              "Automatic cooling should stay at minimum inside its start hysteresis threshold.");
static_assert(shouldStopAutomaticCooling(395, 40),
              "Automatic cooling should stop below its lower hysteresis threshold.");
static_assert(!shouldStopAutomaticCooling(396, 40),
              "Automatic cooling should stay active inside its stop hysteresis threshold.");
