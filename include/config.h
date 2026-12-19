/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        config.h
 *  Description: Central hardware and application configuration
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

// ================================================================
// Project information
// ================================================================

#define PROJECT_URL "https://github.com/fellpower/FlexiLight"
#define DISCORD_URL "https://discord.gg/gt8bQxcrQ"

#define PROJECT_COPYRIGHT_YEAR "2026"
#define PROJECT_AUTHOR "fellpower"

// ================================================================
// Firmware information
// ================================================================

#define FIRMWARE_NAME "FlexiLight"
#define FIRMWARE_VERSION "0.2.4"

// ================================================================
// WS2812 LED Strip
// ================================================================

#define LED_COUNT 144
#define LED_DATA_PIN D2
#define LED_BRIGHTNESS 80

// ================================================================
// grblHAL UART
// ================================================================

// Passive listener only.
//
// FlexiHAL TX -> ESP32 RX
// FlexiHAL GND -> ESP32 GND
//
// No ESP32 TX connection to FlexiHAL.

#define GRBL_RX_PIN D8
#define GRBL_BAUD 115200

// ================================================================
// Cooling hardware
// ================================================================

// Defaults for the current XIAO ESP32-S3 cooling harness; hardware pins are
// persisted and must remain distinct in the shared pin-layout validator.
#define FAN_PWM_PIN D10
#define FAN_PWM_FREQUENCY 25000
#define FAN_PWM_CHANNEL 7
#define FAN_PWM_RESOLUTION_BITS 10
#define DS18B20_DATA_PIN D4
#define DS18B20_CONVERSION_MS 750
#define COOLING_SAMPLE_INTERVAL_MS 1000UL
#define COOLING_SENSOR_SCAN_INTERVAL_MS 5000UL
#define COOLING_SENSOR_STALE_MS 3500UL
#define COOLING_AUTO_HYSTERESIS_DECI_C 5
#define COOLING_AUTO_RAMP_DECI_C 100
#define COOLING_AUTO_STOP_HYSTERESIS_DECI_C 5
#define COOLING_PWM_RAMP_INTERVAL_MS 50UL
#define COOLING_PWM_RAMP_DUTY_STEP 8
#define COOLING_FAN_START_BOOST_MS 500UL

// ================================================================
// WiFi
// ================================================================

#define WIFI_ENABLED 1

#define WIFI_CONFIG_AP_NAME "FlexiLight-Setup"
#define WIFI_CONFIG_AP_PASSWORD ""

#define WIFI_CONNECT_TIMEOUT_MS 15000
#define WIFI_RECONNECT_INTERVAL_MS 10000
#define WIFI_DRIVER_RESTART_AFTER_ATTEMPTS 3
#define WIFI_DEVICE_RESTART_AFTER_MS 600000UL

// ================================================================
// Debug
// ================================================================

#define DEBUG_ENABLED 1
#define DEBUG_RAW_STATUS 0
