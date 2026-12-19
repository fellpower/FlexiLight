/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        network_manager.h
 *  Description: WiFi connection and configuration interface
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

void networkBegin();
void networkUpdate();
bool networkIsConnected();
bool networkIsConfigPortalActive();
String networkGetIPAddress();
String networkGetSSID();
int32_t networkGetRSSI();
uint8_t networkGetSignalQuality();
uint32_t networkGetReconnectCount();
bool networkHasDisconnected();
uint32_t networkGetLastDisconnectMillis();
uint32_t networkGetMillisSinceLastDisconnect();
bool networkHasFixedCredentials();
bool networkForgetWiFi();
