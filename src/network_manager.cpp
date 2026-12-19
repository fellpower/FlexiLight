/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        network_manager.cpp
 *  Description: Non-blocking WiFi connection management implementation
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

#include "network_manager.h"

#include <WiFi.h>
#include <WiFiManager.h>
#include <esp_wifi.h>

#include "config.h"

#if __has_include("wlan_secrets.h")
#include "wlan_secrets.h"
#else
#define WIFI_DEFAULT_SSID ""
#define WIFI_DEFAULT_PASSWORD ""
#endif

namespace
{
    WiFiManager wifiManager;
    bool configPortalActive = false;
    bool connectedPreviously = false;
    bool reconnectAttemptPending = false;
    unsigned long reconnectAttemptStartedAt = 0;
    unsigned long lastReconnectAttemptAt = 0;
    uint32_t reconnectCount = 0;
    uint8_t consecutiveFailures = 0;
    bool hasDisconnected = false;
    unsigned long lastDisconnectAt = 0;
    unsigned long offlineSince = 0;
    volatile uint8_t lastDisconnectReason = 0;

    bool fixedCredentialsAvailable()
    {
        return strlen(WIFI_DEFAULT_SSID) > 0;
    }

    bool beginStationConnection(bool restartDriver = false)
    {
        if (restartDriver)
        {
#if DEBUG_ENABLED
            Serial.println("[WIFI] Restarting WiFi driver.");
#endif
            WiFi.disconnect(false, false);
            WiFi.mode(WIFI_OFF);
            delay(20);
        }

        WiFi.mode(WIFI_STA);
        WiFi.setAutoReconnect(true);
        bool credentialsAvailable = fixedCredentialsAvailable();
        if (!credentialsAvailable)
        {
            wifi_config_t stationConfig = {};
            credentialsAvailable = esp_wifi_get_config(WIFI_IF_STA, &stationConfig) == ESP_OK &&
                                   stationConfig.sta.ssid[0] != '\0';
        }
        if (fixedCredentialsAvailable())
            WiFi.begin(WIFI_DEFAULT_SSID, WIFI_DEFAULT_PASSWORD);
        else
            WiFi.begin();

        reconnectAttemptPending = true;
        reconnectAttemptStartedAt = millis();
        lastReconnectAttemptAt = reconnectAttemptStartedAt;
        return credentialsAvailable;
    }

    void startConfigurationPortal()
    {
        WiFi.mode(WIFI_AP_STA);
        wifiManager.setDebugOutput(false);
        wifiManager.setConfigPortalBlocking(false);
        if (strlen(WIFI_CONFIG_AP_PASSWORD) >= 8)
            wifiManager.startConfigPortal(WIFI_CONFIG_AP_NAME, WIFI_CONFIG_AP_PASSWORD);
        else
            wifiManager.startConfigPortal(WIFI_CONFIG_AP_NAME);
        configPortalActive = wifiManager.getConfigPortalActive();
#if DEBUG_ENABLED
        Serial.print("[WIFI] Setup portal requested: ");
        Serial.println(WIFI_CONFIG_AP_NAME);
        Serial.print("[WIFI] Setup AP IP: ");
        Serial.println(WiFi.softAPIP());
#endif
    }

    void noteConnected()
    {
        connectedPreviously = true;
        reconnectAttemptPending = false;
        consecutiveFailures = 0;
        offlineSince = 0;
        if (configPortalActive)
        {
            configPortalActive = false;
            if (wifiManager.getConfigPortalActive())
                wifiManager.stopConfigPortal();
        }
#if DEBUG_ENABLED
        Serial.print("[WIFI] Connected to ");
        Serial.print(WiFi.SSID());
        Serial.print(" at ");
        Serial.println(WiFi.localIP());
#endif
    }
}

void networkBegin()
{
#if WIFI_ENABLED
    wifiManager.setDebugOutput(false);
    wifiManager.setEnableConfigPortal(false);
    WiFi.persistent(true);
    WiFi.onEvent([](WiFiEvent_t event, WiFiEventInfo_t info)
    {
        if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED)
        {
            lastDisconnectReason = info.wifi_sta_disconnected.reason;
#if DEBUG_ENABLED
            Serial.print("[WIFI] Station disconnected, reason: ");
            Serial.println(lastDisconnectReason);
#endif
        }
    });
    offlineSince = millis();
    const bool credentialsAvailable = beginStationConnection();
    if (!credentialsAvailable)
        startConfigurationPortal();
#if DEBUG_ENABLED
    Serial.println("[WIFI] Initial connection started (non-blocking).");
#endif
#endif
}

void networkUpdate()
{
#if WIFI_ENABLED
    const unsigned long now = millis();
    if (WiFi.status() == WL_CONNECTED)
    {
        if (!connectedPreviously) noteConnected();
        return;
    }

    if (connectedPreviously)
    {
        connectedPreviously = false;
        reconnectAttemptPending = false;
        hasDisconnected = true;
        lastDisconnectAt = now;
        offlineSince = now;
#if DEBUG_ENABLED
        Serial.println("[WIFI] Connection lost; LED and UART operation continue.");
#endif
    }

    if (configPortalActive)
    {
        wifiManager.process();
        if (WiFi.status() == WL_CONNECTED) noteConnected();
        return;
    }

    if (reconnectAttemptPending)
    {
        if (now - reconnectAttemptStartedAt < WIFI_CONNECT_TIMEOUT_MS) return;
        reconnectAttemptPending = false;
        ++consecutiveFailures;
        if (!hasDisconnected && !fixedCredentialsAvailable())
        {
            startConfigurationPortal();
            return;
        }
    }

    if (now - lastReconnectAttemptAt < WIFI_RECONNECT_INTERVAL_MS) return;

    if (hasDisconnected &&
        offlineSince != 0 &&
        now - offlineSince >= WIFI_DEVICE_RESTART_AFTER_MS)
    {
#if DEBUG_ENABLED
        Serial.println("[WIFI] Recovery failed for too long; restarting device.");
#endif
        delay(50);
        ESP.restart();
    }

    ++reconnectCount;
    const bool restartDriver =
        consecutiveFailures >= WIFI_DRIVER_RESTART_AFTER_ATTEMPTS;

    if (restartDriver)
        consecutiveFailures = 0;

    if (!restartDriver && WiFi.reconnect())
    {
        reconnectAttemptPending = true;
        reconnectAttemptStartedAt = now;
        lastReconnectAttemptAt = now;
    }
    else
    {
        beginStationConnection(restartDriver);
    }
#if DEBUG_ENABLED
    Serial.print("[WIFI] Reconnect attempt #");
    Serial.print(reconnectCount);
    Serial.print(", last reason: ");
    Serial.println(lastDisconnectReason);
#endif
#endif
}

bool networkIsConnected()
{
#if WIFI_ENABLED
    return WiFi.status() == WL_CONNECTED;
#else
    return false;
#endif
}

bool networkIsConfigPortalActive()
{
    return configPortalActive;
}

String networkGetIPAddress() { return networkIsConnected() ? WiFi.localIP().toString() : String(); }
String networkGetSSID() { return networkIsConnected() ? WiFi.SSID() : String(); }
int32_t networkGetRSSI() { return networkIsConnected() ? WiFi.RSSI() : 0; }

uint8_t networkGetSignalQuality()
{
    const int32_t rssi = networkGetRSSI();
    if (rssi <= -100 || rssi == 0) return 0;
    if (rssi >= -50) return 100;
    return static_cast<uint8_t>(2 * (rssi + 100));
}

uint32_t networkGetReconnectCount() { return reconnectCount; }
bool networkHasDisconnected() { return hasDisconnected; }
uint32_t networkGetLastDisconnectMillis() { return hasDisconnected ? lastDisconnectAt : 0; }
uint32_t networkGetMillisSinceLastDisconnect() { return hasDisconnected ? millis() - lastDisconnectAt : 0; }

bool networkHasFixedCredentials()
{
#if WIFI_ENABLED
    return fixedCredentialsAvailable();
#else
    return false;
#endif
}

bool networkForgetWiFi()
{
#if WIFI_ENABLED
    wifiManager.resetSettings();
    return true;
#else
    return false;
#endif
}
