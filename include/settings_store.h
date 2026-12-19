/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        settings_store.h
 *  Description: Persistent settings storage interface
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

void loadSettings();
void saveSettings();
void completeSettingsMigration();
void resetSettings();
