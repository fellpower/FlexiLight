/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        web_interface.cpp
 *  Description: Web server and API endpoints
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

#include "web_interface.h"

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>
#include <Update.h>
#include <esp_ota_ops.h>
#include <stdlib.h>

#include <mbedtls/base64.h>

#include "app_settings.h"
#include "config.h"
#include "cooling_controller.h"
#include "cooling_logic.h"
#include "grbl_parser.h"
#include "led_controller.h"
#include "network_manager.h"
#include "settings_store.h"
#include "uart_diagnostics.h"

#include "web_auth.h"
#include "web_common.h"
#include "web_cooling.h"
#include "web_dashboard.h"
#include "web_led.h"
#include "web_sections.h"
#include "web_settings.h"


namespace
{
    String uint64ToString(uint64_t value);
    String diagnosticTriState(int8_t value, const char *trueValue, const char *falseValue);

    WebServer server(80);

    GrblParser *parserReference =
        nullptr;

    LedController *ledReference =
        nullptr;

    CoolingController *coolingReference =
        nullptr;

    bool webServerStarted =
        false;

    constexpr char OTA_IMAGE_SIGNATURE[] =
        "FLEXILIGHT_XIAO_ESP32S3_OTA_V1";

    constexpr size_t FACTORY_PARTITION_PROBE_OFFSET =
        0x8000;

    constexpr size_t FACTORY_PARTITION_PROBE_SIZE =
        4 * 32;

    struct FirmwareUploadState
    {
        bool authenticated = false;
        bool fileSeen = false;
        bool active = false;
        bool fileFinished = false;
        bool successful = false;
        bool failed = false;
        bool headerChecked = false;
        bool targetChipValid = false;
        bool imageSignatureFound = false;
        bool factoryImageDetected = false;
        size_t bytesReceived = 0;
        size_t signatureMatched = 0;
        uint8_t imageHeader[16] = {};
        size_t imageHeaderBytes = 0;
        uint8_t partitionProbe[FACTORY_PARTITION_PROBE_SIZE] = {};
        const char *errorCode = nullptr;
    } firmwareUpload;

    bool restartPending =
        false;

    unsigned long restartRequestedAt =
        0;


    // ================================================================
    // JSON helpers
    // ================================================================

    String escapeJson(
        const String &input)
    {
        String output;

        output.reserve(
            input.length() + 8);

        for (
            size_t i = 0;
            i < input.length();
            i++)
        {
            char c =
                input[i];

            switch (c)
            {
                case '\\':
                    output += "\\\\";
                    break;

                case '"':
                    output += "\\\"";
                    break;

                case '\n':
                    output += "\\n";
                    break;

                case '\r':
                    output += "\\r";
                    break;

                case '\t':
                    output += "\\t";
                    break;

                default:
                    output += c;
                    break;
            }
        }

        return output;
    }


    String colorToHtml(
        const CRGB &color)
    {
        char buffer[8];

        snprintf(
            buffer,
            sizeof(buffer),
            "#%02X%02X%02X",
            color.r,
            color.g,
            color.b);

        return String(
            buffer);
    }


    bool htmlToColor(
        String value,
        CRGB &color)
    {
        value.trim();

        if (
            value.length() == 7 &&
            value[0] == '#')
        {
            value.remove(
                0,
                1);
        }

        if (
            value.length() != 6)
        {
            return false;
        }

        char *end =
            nullptr;

        uint32_t rgb =
            strtoul(
                value.c_str(),
                &end,
                16);

        if (
            end == nullptr ||
            *end != '\0')
        {
            return false;
        }

        color =
            CRGB(
                static_cast<uint8_t>(
                    (rgb >> 16) &
                    0xFF),

                static_cast<uint8_t>(
                    (rgb >> 8) &
                    0xFF),

                static_cast<uint8_t>(
                    rgb &
                    0xFF));

        return true;
    }


    // ================================================================
    // LED effect helpers
    // ================================================================

    String effectToString(
        EffectType effect)
    {
        switch (effect)
        {
            case EffectType::Solid:
                return "solid";

            case EffectType::Blink:
                return "blink";

            case EffectType::Pulse:
                return "pulse";

            case EffectType::Chase:
                return "chase";

            case EffectType::KnightRider:
                return "knightRider";

            default:
                return "solid";
        }
    }


    EffectType stringToEffect(
        const String &value)
    {
        if (
            value == "blink")
        {
            return
                EffectType::Blink;
        }

        if (
            value == "pulse")
        {
            return
                EffectType::Pulse;
        }

        if (value == "knightRider")
            return EffectType::KnightRider;

        if (
            value == "chase")
        {
            return
                EffectType::Chase;
        }

        return
            EffectType::Solid;
    }


    // ================================================================
    // Machine state helpers
    // ================================================================

    MachineState getMachineState()
    {
        if (
            parserReference == nullptr)
        {
            return
                MachineState::Unknown;
        }

        return
            parserReference->getState();
    }


    const LedStateConfig *configForState(
        const AppSettings &source,
        MachineState state)
    {
        switch (state)
        {
            case MachineState::Idle:
                return &source.idle;

            case MachineState::Run:
                return &source.run;

            case MachineState::Jog:
                return &source.jog;

            case MachineState::Home:
                return &source.home;

            case MachineState::Hold:
                return &source.hold;

            case MachineState::Door:
                return &source.door;

            case MachineState::Alarm:
                return &source.alarm;

            case MachineState::Tool:
                return &source.tool;

            case MachineState::Check:
                return &source.check;

            case MachineState::Sleep:
                return &source.sleep;

            default:
                return nullptr;
        }
    }


    String getMachineStateColor()
    {
        MachineState state =
            getMachineState();

        const LedStateConfig *config =
            configForState(
                settings,
                state);

        if (
            config == nullptr ||
            state == MachineState::Sleep)
        {
            return
                "#667085";
        }

        return
            colorToHtml(
                config->color);
    }


    // ================================================================
    // HTTP Basic Authentication
    // ================================================================

    void sendAuthenticationRequest()
    {
        server.sendHeader(
            "WWW-Authenticate",
            "Basic realm=\"FlexiLight\"");

        server.sendHeader(
            "Cache-Control",
            "no-store");

        server.send(
            401,
            "text/plain",
            "Authentication required");
    }


    bool decodeBasicCredentials(
        const String &authorization,
        String &username,
        String &password)
    {
        const String prefix =
            "Basic ";

        if (
            !authorization.startsWith(
                prefix))
        {
            return false;
        }

        String encoded =
            authorization.substring(
                prefix.length());

        encoded.trim();

        if (
            encoded.length() == 0)
        {
            return false;
        }

        size_t decodedLength =
            0;

        size_t bufferLength =
            (
                encoded.length() *
                3
            ) /
            4 +
            4;

        unsigned char *buffer =
            new unsigned char[
                bufferLength + 1
            ];

        if (
            buffer == nullptr)
        {
            return false;
        }

        int result =
            mbedtls_base64_decode(
                buffer,
                bufferLength,
                &decodedLength,
                reinterpret_cast<
                    const unsigned char *>(
                    encoded.c_str()),
                encoded.length());

        if (
            result != 0)
        {
            delete[] buffer;

            return false;
        }

        buffer[decodedLength] =
            '\0';

        String credentials =
            String(
                reinterpret_cast<char *>(
                    buffer));

        delete[] buffer;

        int separator =
            credentials.indexOf(
                ':');

        if (
            separator < 0)
        {
            return false;
        }

        username =
            credentials.substring(
                0,
                separator);

        password =
            credentials.substring(
                separator + 1);

        return true;
    }


    bool authenticationValid()
    {
        if (
            !WebAuth::isEnabled())
        {
            return true;
        }

        if (
            !server.hasHeader(
                "Authorization"))
        {
            return false;
        }

        String username;
        String password;

        if (
            !decodeBasicCredentials(
                server.header(
                    "Authorization"),
                username,
                password))
        {
            return false;
        }

        if (
            username !=
            settings.webAuthUsername)
        {
            return false;
        }

        return
            WebAuth::verifyPassword(
                password);
    }


    bool requireAuthentication()
    {
        if (
            authenticationValid())
        {
            return true;
        }

#if DEBUG_ENABLED

        Serial.println(
            "[WEB] Authentication required.");

#endif

        sendAuthenticationRequest();

        return false;
    }


    bool requireAuthenticationIfEnabled()
    {
        if (
            !WebAuth::isEnabled())
        {
            return true;
        }

        return
            requireAuthentication();
    }


    // ================================================================
    // Settings JSON
    // ================================================================

    void appendStateJson(
        String &json,
        const char *name,
        const LedStateConfig &config,
        bool comma)
    {
        json += "\"";
        json += name;
        json += "\":{";

        json += "\"color\":\"";

        json +=
            colorToHtml(
                config.color);

        json += "\",";

        json += "\"effect\":\"";

        json +=
            effectToString(
                config.effect);

        json += "\",";

        json += "\"speed\":";

        json +=
            String(
                config.speedMs);

        json += ",\"blockLength\":";
        json += String(config.blockLength);
        json += ",\"tailLength\":";
        json += String(config.tailLength);

        json += "}";

        if (comma)
        {
            json += ",";
        }
    }


    String buildSettingsJson(
        const AppSettings &source)
    {
        String json;

        json.reserve(
            2800);

        json += "{";


        // ------------------------------------------------------------
        // Language
        // ------------------------------------------------------------

        json +=
            "\"language\":\"";

        json +=
            webLanguageCode(
                source.language);

        json +=
            "\",";


        // ------------------------------------------------------------
        // Authentication
        // ------------------------------------------------------------

        json +=
            "\"authEnabled\":";

        json +=
            source.webAuthEnabled
                ? "true"
                : "false";

        json += ",";


        json +=
            "\"authHasPassword\":";

        json +=
            (
                source.webAuthSalt.length() > 0 &&
                source.webAuthHash.length() > 0
            )
                ? "true"
                : "false";

        json += ",";


        json +=
            "\"authUsername\":\"";

        json +=
            escapeJson(
                source.webAuthUsername);

        json +=
            "\",";


        // ------------------------------------------------------------
        // WiFi information
        // ------------------------------------------------------------

        json +=
            "\"wifiSsid\":\"";

        json +=
            escapeJson(
                networkGetSSID());

        json +=
            "\",";


        json +=
            "\"wifiIp\":\"";

        json +=
            escapeJson(
                networkGetIPAddress());

        json +=
            "\",";


        json +=
            "\"wifiFixedCredentials\":";

        json +=
            networkHasFixedCredentials()
                ? "true"
                : "false";

        json +=
            ",";


        // ------------------------------------------------------------
        // Global LED configuration
        // ------------------------------------------------------------

        json +=
            "\"ledCount\":";

        json +=
            String(
                source.ledCount);

        json += ",";

        json += "\"ledDataPin\":";
        json += String(source.ledDataPin);
        json += ",";

        json += "\"grblRxPin\":";
        json += String(source.grblRxPin);
        json += ",";
        json += "\"fanPwmPin\":";
        json += String(source.fanPwmPin);
        json += ",";
        json += "\"ds18b20Pin\":";
        json += String(source.ds18b20Pin);
        json += ",";
        json += "\"grblBaud\":";
        json += String(source.grblBaudRate);
        json += ",";


        json +=
            "\"maxLedCount\":";

        json +=
            String(
                LED_COUNT);

        json += ",";


        json +=
            "\"brightness\":";

        json +=
            String(
                source.ledBrightness);

        json += ",";


        // ------------------------------------------------------------
        // LED states
        // ------------------------------------------------------------

        json +=
            "\"states\":{";


        appendStateJson(
            json,
            "idle",
            source.idle,
            true);

        appendStateJson(
            json,
            "run",
            source.run,
            true);

        appendStateJson(
            json,
            "jog",
            source.jog,
            true);

        appendStateJson(
            json,
            "home",
            source.home,
            true);

        appendStateJson(
            json,
            "hold",
            source.hold,
            true);

        appendStateJson(
            json,
            "door",
            source.door,
            true);

        appendStateJson(
            json,
            "alarm",
            source.alarm,
            true);

        appendStateJson(
            json,
            "tool",
            source.tool,
            true);

        appendStateJson(
            json,
            "check",
            source.check,
            true);

        appendStateJson(
            json,
            "sleep",
            source.sleep,
            false);


        json += "}";

        json += "}";

        return json;
    }


    // ================================================================
    // Status + Diagnostics JSON
    // ================================================================

    String buildStatusJson()
    {
        String json;

        json.reserve(
            3200);

        json += "{";


        json +=
            "\"state\":\"";

        json +=
            GrblParser::stateToString(
                getMachineState());

        json += "\",";


        json +=
            "\"stateColor\":\"";

        json +=
            getMachineStateColor();

        json += "\",";


        json +=
            "\"language\":\"";

        json +=
            webLanguageCode(
                settings.language);

        json += "\",";


        json +=
            "\"ledCount\":";

        json +=
            String(
                settings.ledCount);

        json += ",";


        json +=
            "\"brightness\":";

        json +=
            String(
                settings.ledBrightness);

        json += ",";


        // ------------------------------------------------------------
        // Diagnostics
        // ------------------------------------------------------------

        json +=
            "\"firmware\":\"";

        json +=
            FIRMWARE_VERSION;

        json += "\",";

        const esp_app_desc_t *appDescription = esp_ota_get_app_description();
        json += "\"buildId\":\"";
        if (appDescription != nullptr)
        {
            char elfSha256[65] = {};
            if (esp_ota_get_app_elf_sha256(elfSha256, sizeof(elfSha256)) > 0)
                json += elfSha256;
            else
                json += "unavailable";
        }
        json += "\",";

        const esp_partition_t *runningPartition = esp_ota_get_running_partition();
        json += "\"otaPartition\":\"";
        if (runningPartition != nullptr && runningPartition->label[0] != '\0')
            json += escapeJson(runningPartition->label);
        else
            json += "unknown";
        json += "\",";

        json += "\"otaBootState\":\"";
        if (runningPartition == nullptr)
        {
            json += "unknown";
        }
        else
        {
            esp_ota_img_states_t imageState;
            if (esp_ota_get_state_partition(runningPartition, &imageState) == ESP_OK)
            {
                switch (imageState)
                {
                case ESP_OTA_IMG_NEW: json += "new"; break;
                case ESP_OTA_IMG_PENDING_VERIFY: json += "pending_verify"; break;
                case ESP_OTA_IMG_VALID: json += "valid"; break;
                case ESP_OTA_IMG_INVALID: json += "invalid"; break;
                case ESP_OTA_IMG_ABORTED: json += "aborted"; break;
                case ESP_OTA_IMG_UNDEFINED: json += "undefined"; break;
                default: json += "unknown"; break;
                }
            }
            else
            {
                json += "unavailable";
            }
        }
        json += "\",";


        json +=
            "\"chip\":\"";

        json +=
            escapeJson(
                ESP.getChipModel());

        json += "\",";


        json +=
            "\"cores\":";

        json +=
            String(
                ESP.getChipCores());

        json += ",";


        json +=
            "\"cpuMHz\":";

        json +=
            String(
                ESP.getCpuFreqMHz());

        json += ",";


        json +=
            "\"flashBytes\":";

        json +=
            String(
                ESP.getFlashChipSize());

        json += ",";


        json +=
            "\"freeHeap\":";

        json +=
            String(
                ESP.getFreeHeap());

        json += ",";


        json +=
            "\"uptimeMs\":";

        json +=
            String(
                millis());

        json += ",";

        const UartDiagnosticsSnapshot uart = uartDiagnosticsSnapshot();
        json += "\"uartInitialized\":";
        json += uart.initialized ? "true" : "false";
        json += ",\"uartHardwareState\":\"";
        json += uart.uartHardwareState > 0 ? "verified" : uart.uartHardwareState == 0 ? "failed" : "unknown";
        json += "\"";
        json += ",\"uartRxPin\":";
        json += uart.rxPin >= 0 ? String(uart.rxPin) : String("null");
        json += ",\"uartBaud\":";
        json += String(uart.baudRate);
        json += ",\"uartRequestedRxPin\":";
        json += String(uart.requestedRxPin);
        json += ",\"uartRequestedBaud\":";
        json += String(uart.requestedBaudRate);
        json += ",\"uartBytesReceived\":";
        json += String(static_cast<unsigned long long>(uart.bytesReceived));
        json += ",\"uartBytesPerSecond\":";
        json += String(uart.bytesPerSecond);
        json += ",\"uart55Bytes\":";
        json += uint64ToString(uart.testPatternBytes);
        json += ",\"uart55Runs\":";
        json += uint64ToString(uart.testPatternRuns);
        json += ",\"uart55LongestRun\":";
        json += String(uart.longestTestPatternRun);
        static const char *uartErrorKeys[] = {"uartBreakErrors", "uartBufferFullErrors",
                                               "uartFifoOverflowErrors", "uartFrameErrors",
                                               "uartParityErrors"};
        for (size_t errorIndex = 0; errorIndex < 5; ++errorIndex)
        {
            json += ",\"";
            json += uartErrorKeys[errorIndex];
            json += "\":";
            json += String(uart.errorCounts[errorIndex]);
        }
        json += ",\"gpio4InputEnabled\":\"";
        json += diagnosticTriState(uart.gpio4InputEnabled, "enabled", "disabled");
        json += "\",\"gpio4GpioOutputEnable\":\"";
        json += diagnosticTriState(uart.gpio4OutputEnabled, "enabled", "disabled");
        json += "\",\"gpio4EffectiveOutputEnable\":\"";
        json += diagnosticTriState(uart.gpio4EffectiveOutputEnable, "enabled", "disabled");
        json += "\",\"gpio4OutputMode\":\"";
        json += uart.gpio4OpenDrain < 0 ? "unknown" : uart.gpio4OpenDrain ? "openDrain" : "pushPull";
        json += "\",\"gpio4PullUp\":\"";
        json += diagnosticTriState(uart.gpio4PullUp, "enabled", "disabled");
        json += "\",\"gpio4PullDown\":\"";
        json += diagnosticTriState(uart.gpio4PullDown, "enabled", "disabled");
        json += "\",\"gpio4LogicLevel\":\"";
        json += uart.gpio4LogicLevel < 0 ? "unknown" : uart.gpio4LogicLevel ? "high" : "low";
        json += "\",\"gpio4IoMuxFunction\":";
        json += String(uart.gpio4IoMuxFunction);
        json += ",\"gpio4MatrixInputEnabled\":\"";
        json += diagnosticTriState(uart.gpio4MatrixInputEnabled, "enabled", "disabled");
        json += "\",\"gpio4MatrixInputInverted\":\"";
        json += diagnosticTriState(uart.gpio4MatrixInputInverted, "yes", "no");
        json += "\",\"gpio4MatrixInputPin\":";
        json += String(uart.gpio4MatrixInputPin);
        json += ",\"gpio4UartRxRouted\":\"";
        json += diagnosticTriState(uart.gpio4UartRxRouted, "yes", "no");
        json += "\",\"gpio4MatrixOutputSignal\":";
        json += String(uart.gpio4MatrixOutputSignal);
        json += ",\"gpio4PeripheralOenSelected\":\"";
        json += diagnosticTriState(uart.gpio4PeripheralOutputEnableSelected, "yes", "no");
        json += "\",\"gpio4OenInverted\":\"";
        json += diagnosticTriState(uart.gpio4OutputEnableInverted, "yes", "no");
        json += "\",\"gpio4MayDriveLine\":\"";
        json += diagnosticTriState(uart.gpio4MayDriveLine, "yes", "no");
        json += "\"";
        static const char *registerKeys[] = {"gpio4IoMuxRaw", "gpio4EnableRaw", "gpio4OutputRaw",
                                              "gpio4InputRaw", "gpio4PadRaw", "gpio4MatrixInputRaw",
                                              "gpio4MatrixOutputRaw", "uartConf0Raw", "uartClockDividerRaw",
                                              "uartInterruptStatusRaw", "uartStatusRaw"};
        const uint32_t registerValues[] = {uart.gpio4IoMuxRaw, uart.gpio4EnableRaw, uart.gpio4OutputRaw,
                                           uart.gpio4InputRaw, uart.gpio4PadRaw, uart.gpio4MatrixInputRaw,
                                           uart.gpio4MatrixOutputRaw, uart.uartConf0Raw, uart.uartClockDividerRaw,
                                           uart.uartInterruptStatusRaw, uart.uartStatusRaw};
        for (size_t registerIndex = 0; registerIndex < 11; ++registerIndex)
        {
            char hexValue[11];
            snprintf(hexValue, sizeof(hexValue), "0x%08lX", static_cast<unsigned long>(registerValues[registerIndex]));
            json += ",\"";
            json += registerKeys[registerIndex];
            json += "\":\"";
            json += hexValue;
            json += "\"";
        }
        json += ",\"uartValidStatuses\":";
        json += String(parserReference != nullptr ? parserReference->getValidStatusCount() : 0);
        json += ",\"uartInvalidStatuses\":";
        json += String(parserReference != nullptr ? parserReference->getInvalidStatusCount() : 0);
        json += ",\"uartLastByteReceived\":";
        json += uart.bytesReceived != 0 ? "true" : "false";
        json += ",\"uartLastByteAgeMs\":";
        json += String(uart.bytesReceived != 0 ? millis() - uart.lastByteAtMs : 0);
        json += ",\"lastStatusReceived\":";
        const unsigned long lastStatusTime =
            parserReference != nullptr ? parserReference->getLastStatusTime() : 0;
        json += lastStatusTime != 0 ? "true" : "false";
        json += ",\"lastStatusAgeMs\":";
        json += String(lastStatusTime != 0 ? millis() - lastStatusTime : 0);
        json += ",\"uartLastValidStatusReceived\":";
        json += parserReference != nullptr && parserReference->getValidStatusCount() != 0 ? "true" : "false";
        json += ",\"uartLastValidStatusAgeMs\":";
        json += String(lastStatusTime != 0 ? millis() - lastStatusTime : 0);
        json += ",";


        // ------------------------------------------------------------
        // WiFi
        // ------------------------------------------------------------

        json +=
            "\"wifiConnected\":";

        json +=
            networkIsConnected()
                ? "true"
                : "false";

        json += ",";

        json += "\"portalActive\":";
        json += networkIsConfigPortalActive() ? "true" : "false";
        json += ",";


        json +=
            "\"wifiRssi\":";

        json +=
            String(
                networkGetRSSI());

        json += ",";


        json +=
            "\"wifiSignalQuality\":";

        json +=
            String(
                networkGetSignalQuality());

        json += ",";


        json +=
            "\"wifiReconnects\":";

        json +=
            String(
                networkGetReconnectCount());

        json += ",";


        json +=
            "\"wifiHasDisconnected\":";

        json +=
            networkHasDisconnected()
                ? "true"
                : "false";

        json += ",";


        json +=
            "\"wifiLastDisconnectMs\":";

        json +=
            String(
                networkGetLastDisconnectMillis());

        json += ",";


        json +=
            "\"wifiSinceDisconnectMs\":";

        json +=
            String(
                networkGetMillisSinceLastDisconnect());

        json += ",";


        json +=
            "\"ssid\":\"";

        json +=
            escapeJson(
                networkGetSSID());

        json += "\",";


        json +=
            "\"ip\":\"";

        json +=
            escapeJson(
                networkGetIPAddress());

        json += "\"";


        json += "}";

        return json;
    }


    // ================================================================
    // LED request parser
    // ================================================================

    void updateStateFromRequest(
        const char *prefix,
        LedStateConfig &config)
    {
        String colorKey =
            String(prefix) +
            "_color";

        String effectKey =
            String(prefix) +
            "_effect";

        String speedKey =
            String(prefix) +
            "_speed";


        if (
            server.hasArg(
                colorKey))
        {
            CRGB color;

            if (
                htmlToColor(
                    server.arg(
                        colorKey),
                    color))
            {
                config.color =
                    color;
            }
        }


        if (
            server.hasArg(
                effectKey))
        {
            config.effect =
                stringToEffect(
                    server.arg(
                        effectKey));
        }


        String blockKey = String(prefix) + "_blockLength";
        if (server.hasArg(blockKey))
            config.blockLength = constrain(server.arg(blockKey).toInt(), 1L, static_cast<long>(settings.ledCount));
        String tailKey = String(prefix) + "_tailLength";
        if (server.hasArg(tailKey))
            config.tailLength = constrain(server.arg(tailKey).toInt(), 0L, static_cast<long>(LED_COUNT - 1));

        if (
            server.hasArg(
                speedKey))
        {
            long speed =
                server.arg(
                          speedKey)
                    .toInt();

            if (
                speed < 1)
            {
                speed = 1;
            }

            if (
                speed > 5000)
            {
                speed = 5000;
            }

            config.speedMs =
                static_cast<uint16_t>(
                    speed);
        }
    }


    // ================================================================
    // Authentication API
    // ================================================================

    void handleAuthPassword()
    {
        if (
            !requireAuthenticationIfEnabled())
        {
            return;
        }


        if (
            !server.hasArg(
                "username") ||
            !server.hasArg(
                "password"))
        {
            server.send(
                400,
                "application/json",
                "{\"ok\":false,\"error\":\"missing_arguments\"}");

            return;
        }


        String username =
            server.arg(
                "username");

        String password =
            server.arg(
                "password");

        username.trim();


        if (
            username.length() == 0 ||
            password.length() == 0)
        {
            server.send(
                400,
                "application/json",
                "{\"ok\":false,\"error\":\"invalid_arguments\"}");

            return;
        }


        bool wasEnabled =
            settings.webAuthEnabled;


        if (
            !WebAuth::setPassword(
                username,
                password))
        {
            server.send(
                500,
                "application/json",
                "{\"ok\":false,\"error\":\"password_failed\"}");

            return;
        }


        settings.webAuthEnabled =
            wasEnabled;


        saveSettings();


#if DEBUG_ENABLED

        Serial.println(
            "[WEB] Authentication password updated.");

#endif


        server.send(
            200,
            "application/json",
            "{\"ok\":true}");
    }


    void handleAuthEnable()
    {
        if (
            !requireAuthenticationIfEnabled())
        {
            return;
        }


        if (
            !WebAuth::enable())
        {
            server.send(
                400,
                "application/json",
                "{\"ok\":false,\"error\":\"password_not_configured\"}");

            return;
        }


        saveSettings();


#if DEBUG_ENABLED

        Serial.println(
            "[WEB] Authentication enabled.");

#endif


        server.send(
            200,
            "application/json",
            "{\"ok\":true}");
    }


    void handleAuthDisable()
    {
        if (
            !requireAuthenticationIfEnabled())
        {
            return;
        }


        WebAuth::disable();

        saveSettings();


#if DEBUG_ENABLED

        Serial.println(
            "[WEB] Authentication disabled.");

#endif


        server.send(
            200,
            "application/json",
            "{\"ok\":true}");
    }


    void handleAuthRemove()
    {
        if (
            !requireAuthenticationIfEnabled())
        {
            return;
        }


        WebAuth::removePassword();

        settings.webAuthUsername =
            "admin";

        saveSettings();


#if DEBUG_ENABLED

        Serial.println(
            "[WEB] Authentication password removed.");

#endif


        server.send(
            200,
            "application/json",
            "{\"ok\":true}");
    }


    // ================================================================
    // WiFi API
    // ================================================================

    void handleWifiForget()
    {
        if (
            !requireAuthentication())
        {
            return;
        }


        /*
         * Credentials from wlan_secrets.h are part of the firmware
         * and cannot be removed at runtime.
         */

        if (
            networkHasFixedCredentials())
        {
#if DEBUG_ENABLED

            Serial.println(
                "[WEB] WiFi reset rejected: fixed credentials present.");

#endif

            server.send(
                409,
                "application/json",
                "{\"ok\":false,\"error\":\"fixed_credentials\"}");

            return;
        }


#if DEBUG_ENABLED

        Serial.println(
            "[WEB] WiFi reset requested.");

#endif


        bool resetOk =
            networkForgetWiFi();


        if (
            !resetOk)
        {
            server.send(
                500,
                "application/json",
                "{\"ok\":false,\"error\":\"reset_failed\"}");

            return;
        }


        /*
         * Send the HTTP response before restarting.
         *
         * A short delay gives the TCP stack enough time to transmit
         * the JSON response so the browser can display the message.
         */

        server.sendHeader(
            "Cache-Control",
            "no-store");


        server.send(
            200,
            "application/json",
            "{\"ok\":true,\"restarting\":true}");


#if DEBUG_ENABLED

        Serial.println(
            "[WEB] WiFi credentials removed.");

        Serial.println(
            "[WEB] Restarting device...");

#endif


        delay(
            750);


        ESP.restart();
    }


    // ================================================================
    // System API
    // ================================================================

    uint32_t readLittleEndian32(const uint8_t *data)
    {
        return static_cast<uint32_t>(data[0]) |
               (static_cast<uint32_t>(data[1]) << 8) |
               (static_cast<uint32_t>(data[2]) << 16) |
               (static_cast<uint32_t>(data[3]) << 24);
    }

    bool partitionProbeEntryMatches(
        size_t index,
        uint8_t type,
        uint8_t subtype,
        const char *label,
        uint32_t offset,
        uint32_t size)
    {
        const uint8_t *entry = firmwareUpload.partitionProbe + index * 32;
        const size_t labelLength = strlen(label);
        return entry[0] == 0xAA && entry[1] == 0x50 &&
               entry[2] == type && entry[3] == subtype &&
               readLittleEndian32(entry + 4) == offset &&
               readLittleEndian32(entry + 8) == size &&
               memcmp(entry + 12, label, labelLength) == 0 &&
               entry[12 + labelLength] == 0;
    }

    bool isCurrentFactoryImageLayout()
    {
        return partitionProbeEntryMatches(0, 1, 2, "nvs", 0x9000, 0x5000) &&
               partitionProbeEntryMatches(1, 1, 0, "otadata", 0xE000, 0x2000) &&
               partitionProbeEntryMatches(2, 0, 0x10, "app0", 0x10000, 0x330000) &&
               partitionProbeEntryMatches(3, 0, 0x11, "app1", 0x340000, 0x330000);
    }

    void failFirmwareUpload(const char *errorCode)
    {
        if (!firmwareUpload.failed)
            firmwareUpload.errorCode = errorCode;
        firmwareUpload.failed = true;
        firmwareUpload.active = false;
        if (Update.isRunning())
            Update.abort();
    }

    bool firmwareFilenameIsBin(String filename)
    {
        const int slash = filename.lastIndexOf('/');
        const int backslash = filename.lastIndexOf('\\');
        const int separator = slash > backslash ? slash : backslash;
        if (separator >= 0)
            filename = filename.substring(separator + 1);
        filename.toLowerCase();
        return filename.endsWith(".bin");
    }

    void handleFirmwareUploadChunk()
    {
        HTTPUpload &upload = server.upload();

        if (upload.status == UPLOAD_FILE_ABORTED)
        {
            if (Update.isRunning())
                Update.abort();
            firmwareUpload = FirmwareUploadState{};
            return;
        }

        if (upload.status == UPLOAD_FILE_START)
        {
            if (firmwareUpload.fileSeen)
            {
                failFirmwareUpload("invalid_image");
                return;
            }

            firmwareUpload = FirmwareUploadState{};
            firmwareUpload.fileSeen = true;

            if (!requireAuthentication())
                return;
            firmwareUpload.authenticated = true;

            if (upload.name != "firmware" || !firmwareFilenameIsBin(upload.filename))
            {
                failFirmwareUpload("invalid_image");
                return;
            }

            const esp_partition_t *nextPartition = esp_ota_get_next_update_partition(nullptr);
            if (nextPartition == nullptr ||
                nextPartition->type != ESP_PARTITION_TYPE_APP ||
                (nextPartition->subtype != ESP_PARTITION_SUBTYPE_APP_OTA_0 &&
                 nextPartition->subtype != ESP_PARTITION_SUBTYPE_APP_OTA_1))
            {
                failFirmwareUpload("no_ota_partition");
                return;
            }

            if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH))
            {
                failFirmwareUpload("no_ota_partition");
                return;
            }

            firmwareUpload.active = true;
            return;
        }

        if (!firmwareUpload.authenticated || firmwareUpload.failed)
            return;

        if (upload.status == UPLOAD_FILE_WRITE)
        {
            if (!firmwareUpload.active)
                return;

            const size_t chunkStart = firmwareUpload.bytesReceived;
            for (size_t i = 0; i < upload.currentSize; ++i)
            {
                const size_t position = chunkStart + i;
                const uint8_t byte = upload.buf[i];

                if (position < sizeof(firmwareUpload.imageHeader))
                {
                    firmwareUpload.imageHeader[position] = byte;
                    firmwareUpload.imageHeaderBytes = position + 1;
                }

                if (position >= FACTORY_PARTITION_PROBE_OFFSET &&
                    position < FACTORY_PARTITION_PROBE_OFFSET + FACTORY_PARTITION_PROBE_SIZE)
                {
                    firmwareUpload.partitionProbe[position - FACTORY_PARTITION_PROBE_OFFSET] = byte;
                }

                if (!firmwareUpload.imageSignatureFound)
                {
                    if (byte == OTA_IMAGE_SIGNATURE[firmwareUpload.signatureMatched])
                        ++firmwareUpload.signatureMatched;
                    else
                        firmwareUpload.signatureMatched = byte == OTA_IMAGE_SIGNATURE[0] ? 1 : 0;

                    if (firmwareUpload.signatureMatched == sizeof(OTA_IMAGE_SIGNATURE) - 1)
                        firmwareUpload.imageSignatureFound = true;
                }
            }

            const size_t newReceived = chunkStart + upload.currentSize;
            if (!firmwareUpload.headerChecked && firmwareUpload.imageHeaderBytes == sizeof(firmwareUpload.imageHeader))
            {
                firmwareUpload.headerChecked = true;
                if (firmwareUpload.imageHeader[0] != 0xE9)
                {
                    failFirmwareUpload("invalid_image");
                    return;
                }

                const uint16_t chipId = static_cast<uint16_t>(firmwareUpload.imageHeader[12]) |
                                        (static_cast<uint16_t>(firmwareUpload.imageHeader[13]) << 8);
                if (chipId != 9) // ESP32-S3 image chip ID
                {
                    failFirmwareUpload("wrong_chip");
                    return;
                }
                firmwareUpload.targetChipValid = true;
            }

            if (newReceived >= FACTORY_PARTITION_PROBE_OFFSET + FACTORY_PARTITION_PROBE_SIZE &&
                isCurrentFactoryImageLayout())
            {
                firmwareUpload.factoryImageDetected = true;
                failFirmwareUpload("first_flash_image");
                return;
            }

            const size_t written = Update.write(upload.buf, upload.currentSize);
            if (written != upload.currentSize)
            {
                failFirmwareUpload(Update.getError() == UPDATE_ERROR_SPACE
                                       ? "image_too_large"
                                       : "update_failed");
                return;
            }

            firmwareUpload.bytesReceived = newReceived;
            return;
        }

        if (upload.status == UPLOAD_FILE_END)
        {
            if (!firmwareUpload.active)
                return;

            if (upload.totalSize != firmwareUpload.bytesReceived ||
                firmwareUpload.bytesReceived < sizeof(firmwareUpload.imageHeader))
            {
                failFirmwareUpload("invalid_image");
                return;
            }

            firmwareUpload.active = false;
            firmwareUpload.fileFinished = true;
            return;
        }

    }

    void sendFirmwareUpdateFailure(const char *errorCode)
    {
        String json = "{\"ok\":false,\"error\":\"";
        json += errorCode;
        json += "\"}";
        server.sendHeader("Cache-Control", "no-store");
        server.send(400, "application/json", json);
    }

    void handleFirmwareUploadComplete()
    {
        if (!firmwareUpload.fileSeen)
        {
            if (!requireAuthentication())
                return;
            sendFirmwareUpdateFailure("no_file");
            firmwareUpload = FirmwareUploadState{};
            return;
        }

        if (!firmwareUpload.authenticated)
        {
            firmwareUpload = FirmwareUploadState{};
            return;
        }

        if (firmwareUpload.failed)
        {
            sendFirmwareUpdateFailure(firmwareUpload.errorCode != nullptr
                                          ? firmwareUpload.errorCode
                                          : "update_failed");
            firmwareUpload = FirmwareUploadState{};
            return;
        }

        if (!firmwareUpload.fileFinished || !firmwareUpload.headerChecked ||
            !firmwareUpload.targetChipValid)
        {
            failFirmwareUpload("invalid_image");
            sendFirmwareUpdateFailure(firmwareUpload.errorCode);
            firmwareUpload = FirmwareUploadState{};
            return;
        }

        if (!firmwareUpload.imageSignatureFound)
        {
            failFirmwareUpload("wrong_product");
            sendFirmwareUpdateFailure(firmwareUpload.errorCode);
            firmwareUpload = FirmwareUploadState{};
            return;
        }

        if (firmwareUpload.factoryImageDetected || isCurrentFactoryImageLayout())
        {
            failFirmwareUpload("first_flash_image");
            sendFirmwareUpdateFailure(firmwareUpload.errorCode);
            firmwareUpload = FirmwareUploadState{};
            return;
        }

        if (!Update.end(true))
        {
#if DEBUG_ENABLED
            Serial.print("[OTA] Image verification failed: ");
            Update.printError(Serial);
#endif
            failFirmwareUpload("invalid_image");
            sendFirmwareUpdateFailure(firmwareUpload.errorCode);
            firmwareUpload = FirmwareUploadState{};
            return;
        }

        firmwareUpload.successful = true;
        server.sendHeader("Cache-Control", "no-store");
        server.send(200, "application/json", "{\"ok\":true,\"restarting\":true}");
        restartPending = true;
        restartRequestedAt = millis();

#if DEBUG_ENABLED
        Serial.println("[OTA] FlexiLight OTA image verified; restart scheduled.");
#endif

        firmwareUpload = FirmwareUploadState{};
    }

    void handleSystemRestart()
    {
        if (!requireAuthentication())
        {
            return;
        }

        server.sendHeader(
            "Cache-Control",
            "no-store");

        server.send(
            202,
            "application/json",
            "{\"ok\":true,\"restarting\":true}");

        restartPending = true;
        restartRequestedAt = millis();

#if DEBUG_ENABLED
        Serial.println("[WEB] Manual restart requested.");
#endif
    }


    // ================================================================
    // Page handlers
    // ================================================================

    void handleDashboard()
    {
        if (
            !requireAuthentication())
        {
            return;
        }


        server.sendHeader(
            "Cache-Control",
            "no-store");


        server.send(
            200,
            "text/html",
            buildDashboardPage());
    }

    void sendPage(const String &page)
    {
        server.sendHeader("Cache-Control", "no-store");
        server.send(200, "text/html", page);
    }

    void handleWebStylesheet()
    {
        if (!requireAuthentication())
            return;
        server.sendHeader("Cache-Control", "no-store");
        server.send_P(200, PSTR("text/css"), WEB_STYLE, sizeof(WEB_STYLE) - 1);
    }

    void handleWebTranslations()
    {
        if (!requireAuthentication())
            return;
        server.sendHeader("Cache-Control", "no-store");
        server.send_P(200, PSTR("application/javascript"), WEB_TRANSLATIONS_JS,
                      sizeof(WEB_TRANSLATIONS_JS) - 1);
    }

    void handleLedPage() { if (requireAuthentication()) sendPage(buildLedPage()); }
    void handleWifiPage() { if (requireAuthentication()) sendPage(buildWifiPage()); }
    void handleSystemPage() { if (requireAuthentication()) sendPage(buildSystemPage()); }
    void handleDiagnosticsPage() { if (requireAuthentication()) sendPage(buildDiagnosticsPage()); }
    void handleCoolingPage() { if (requireAuthentication()) sendPage(buildCoolingPage()); }


    void handleSettingsPage()
    {
        if (
            !requireAuthentication())
        {
            return;
        }


        server.sendHeader(
            "Cache-Control",
            "no-store");


        // Keep the large generated page alive as a named object through the
        // complete synchronous WebServer response.
        const String page = buildSettingsPage();
        sendPage(page);
    }

    bool parseCoolingPercent(const String &input, uint8_t &value)
    {
        if (input.length() == 0)
            return false;

        uint16_t parsed = 0;
        for (size_t i = 0; i < input.length(); ++i)
        {
            const char character = input[i];
            if (character < '0' || character > '9')
                return false;

            parsed = static_cast<uint16_t>(parsed * 10 + (character - '0'));
            if (parsed > 100)
                return false;
        }

        value = static_cast<uint8_t>(parsed);
        return true;
    }

    bool parseCoolingTemperature(const String &input, uint8_t &value)
    {
        if (input.length() == 0)
            return false;

        uint16_t parsed = 0;
        for (size_t i = 0; i < input.length(); ++i)
        {
            const char character = input[i];
            if (character < '0' || character > '9')
                return false;

            parsed = static_cast<uint16_t>(parsed * 10 + (character - '0'));
            if (parsed > 125)
                return false;
        }

        value = static_cast<uint8_t>(parsed);
        return true;
    }

    bool parseCoolingRom(const String &input, uint8_t rom[8])
    {
        if (input.length() != 16)
            return false;
        for (uint8_t i = 0; i < 8; ++i)
        {
            uint8_t value = 0;
            for (uint8_t j = 0; j < 2; ++j)
            {
                const char c = input[i * 2 + j];
                uint8_t digit;
                if (c >= '0' && c <= '9') digit = c - '0';
                else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
                else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
                else return false;
                value = static_cast<uint8_t>((value << 4) | digit);
            }
            rom[i] = value;
        }
        return rom[0] == 0x28 && OneWire::crc8(rom, 7) == rom[7];
    }

    const char *coolingSensorStatusCode(CoolingSensorStatus status)
    {
        switch (status)
        {
            case CoolingSensorStatus::Initializing: return "initializing";
            case CoolingSensorStatus::Ready: return "ready";
            case CoolingSensorStatus::Missing: return "missing";
            case CoolingSensorStatus::InvalidFamily: return "invalid_family";
            case CoolingSensorStatus::InvalidCrc: return "invalid_crc";
            case CoolingSensorStatus::ReadError: return "read_error";
        }
        return "read_error";
    }

    String buildCoolingStatusJson()
    {
        String json;
        json.reserve(2500);
        json += "{\"language\":\"";
        json += webLanguageCode(settings.language);
        json += "\",\"initialized\":";
        json += coolingReference != nullptr && coolingReference->isInitialized() ? "true" : "false";
        json += ",\"pwmReady\":";
        json += coolingReference != nullptr && coolingReference->isPwmReady() ? "true" : "false";
        json += ",\"outputPercent\":";
        json += String(coolingReference != nullptr ? coolingReference->outputPercent() : 0);
        json += ",\"activePwmPin\":";
        json += String(coolingReference != nullptr ? coolingReference->activePwmPin() : settings.fanPwmPin);
        json += ",\"configuredPwmPin\":";
        json += String(settings.fanPwmPin);
        json += ",\"ds18b20Pin\":";
        json += String(settings.ds18b20Pin);
        json += ",\"automatic\":";
        json += settings.fanAutomatic ? "true" : "false";
        json += ",\"manualPercent\":";
        json += String(settings.fanManualPercent);
        json += ",\"minimumPercent\":";
        json += String(settings.fanMinimumPercent);
        json += ",\"legacyTargetTemperatureC\":";
        json += String(settings.fanTargetTemperatureC);
        json += ",\"configuredSensorCount\":";
        json += String(coolingReference != nullptr ? coolingReference->configuredSensorCount() : settings.coolingSensorCount);
        json += ",\"discoveredSensorCount\":";
        json += String(coolingReference != nullptr ? coolingReference->discoveredSensorCount() : 0);
        json += ",\"scanPending\":";
        json += coolingReference != nullptr && coolingReference->isSensorScanPending() ? "true" : "false";
        uint8_t reachableCount = 0;
        if (coolingReference != nullptr)
            for (uint8_t i = 0; i < settings.coolingSensorCount; ++i)
            {
                CoolingSensorReading reading;
                if (coolingReference->sensorReading(i, reading) && reading.valid)
                    ++reachableCount;
            }
        json += ",\"reachableSensorCount\":" + String(reachableCount);
        json += ",\"failSafe\":";
        json += settings.fanAutomatic &&
                        (legacyCoolingSensorMigrationPending ||
                         (settings.coolingSensorCount > 0 &&
                          (coolingReference == nullptr || !coolingReference->isSensorValid())))
                    ? "true" : "false";
        json += ",\"sensors\":[";
        for (uint8_t i = 0; i < settings.coolingSensorCount; ++i)
        {
            if (i) json += ',';
            const CoolingSensorConfig &config = settings.coolingSensors[i];
            CoolingSensorReading reading;
            if (coolingReference != nullptr) coolingReference->sensorReading(i, reading);
            static const char hex[] = "0123456789ABCDEF";
            String rom;
            rom.reserve(16);
            for (uint8_t byte : config.rom)
            {
                rom += hex[(byte >> 4) & 0x0F];
                rom += hex[byte & 0x0F];
            }
            json += "{\"rom\":\"" + rom + "\",\"name\":\"" + escapeJson(String(config.name)) +
                    "\",\"targetTemperatureC\":" + String(config.targetTemperatureC) +
                    ",\"valid\":" + String(reading.valid ? "true" : "false") +
                    ",\"status\":\"" + (reading.valid ? "ready" : "unavailable") + "\",\"temperatureC\":";
            json += reading.valid ? String(reading.temperatureC, 1) : "null";
            json += ",\"requestedPercent\":" + String(reading.requestedPercent) + "}";
        }
        json += "],\"discoveredSensors\":[";
        if (coolingReference != nullptr)
        {
            bool first = true;
            for (uint8_t i = 0; i < MAX_COOLING_SENSORS; ++i)
            {
                CoolingSensorReading reading;
                // The discovered list is also represented by configured readings;
                // use the controller's bus cache through a compact list accessor below.
                if (!coolingReference->discoveredSensor(i, reading)) break;
                if (!first) json += ',';
                first = false;
                static const char hex[] = "0123456789ABCDEF";
                String rom;
                for (uint8_t byte : reading.rom) { rom += hex[byte >> 4]; rom += hex[byte & 0x0F]; }
                json += "{\"rom\":\"" + rom + "\",\"configured\":" +
                        String(coolingReference->isConfigured(reading.rom) ? "true" : "false") + "}";
            }
        }
        json += "]";
        json += "}";
        return json;
    }

    void handleCoolingStatus()
    {
        if (!requireAuthentication())
            return;

        server.sendHeader("Cache-Control", "no-store");
        server.send(200, "application/json", buildCoolingStatusJson());
    }

    void handleCoolingSave()
    {
        if (!requireAuthentication())
            return;

        const String mode = server.arg("mode");
        uint8_t manualPercent = 0;
        uint8_t minimumPercent = 0;

        const bool validMode = mode == "auto" || mode == "manual";
        const bool validFields =
            parseCoolingPercent(server.arg("manualPercent"), manualPercent) &&
            parseCoolingPercent(server.arg("minimumPercent"), minimumPercent);

        if (!validMode || !validFields || minimumPercent > 100 || manualPercent > 100)
        {
            server.send(400, "application/json",
                        "{\"ok\":false,\"error\":\"invalid_cooling_settings\"}");
            return;
        }

        settings.fanAutomatic = mode == "auto";
        settings.fanManualPercent = manualPercent;
        settings.fanMinimumPercent = minimumPercent;

        saveSettings();
        if (coolingReference != nullptr)
            coolingReference->applySettings();

        server.send(200, "application/json", "{\"ok\":true}");
    }

    void handleCoolingScan()
    {
        if (!requireAuthentication()) return;
        if (coolingReference != nullptr) coolingReference->requestSensorScan();
        server.send(202, "application/json", "{\"ok\":true}");
    }

    void handleCoolingSensorMutation(bool remove)
    {
        if (!requireAuthentication()) return;
        uint8_t rom[8] = {};
        uint8_t target = 0;
        const String name = server.arg("name");
        const bool valid = parseCoolingRom(server.arg("rom"), rom) &&
                           (remove || (parseCoolingTemperature(server.arg("targetTemperatureC"), target) && target <= 115));
        if (!valid || coolingReference == nullptr)
        {
            server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_sensor\"}");
            return;
        }
        bool ok = false;
        if (remove)
            ok = coolingReference->removeSensor(rom);
        else if (server.arg("operation") == "add")
        {
            if (!coolingReference->isDiscovered(rom))
            {
                server.send(409, "application/json", "{\"ok\":false,\"error\":\"sensor_not_discovered\"}");
                return;
            }
            ok = coolingReference->addSensor(rom, name.c_str(), target);
        }
        else
            ok = coolingReference->updateSensor(rom, name.c_str(), target);
        if (!ok)
        {
            server.send(409, "application/json", "{\"ok\":false,\"error\":\"sensor_change_failed\"}");
            return;
        }
        server.send(200, "application/json", "{\"ok\":true}");
    }


    // ================================================================
    // Status API
    // ================================================================

    uint64_t parseUartSequence(const String &input)
    {
        uint64_t value = 0;
        for (size_t i = 0; i < input.length(); ++i)
        {
            const char c = input[i];
            if (c < '0' || c > '9')
                return 0;
            const uint8_t digit = static_cast<uint8_t>(c - '0');
            if (value > (UINT64_MAX - digit) / 10)
                return UINT64_MAX;
            value = value * 10 + digit;
        }
        return value;
    }

    String uint64ToString(uint64_t value)
    {
        char buffer[21];
        snprintf(buffer, sizeof(buffer), "%llu", static_cast<unsigned long long>(value));
        return String(buffer);
    }

    String diagnosticTriState(int8_t value, const char *trueValue, const char *falseValue)
    {
        if (value < 0)
            return "unknown";
        return value ? trueValue : falseValue;
    }

    void handleUartLiveData()
    {
        if (!requireAuthentication())
            return;

        uint8_t bytes[160];
        uint64_t nextSequence = 0;
        uint64_t droppedBytes = 0;
        const uint64_t requestedSequence = parseUartSequence(server.arg("since"));
        const size_t count = uartDiagnosticsRead(requestedSequence, bytes, sizeof(bytes),
                                                 nextSequence, droppedBytes);
        String json;
        json.reserve(430);
        json += "{\"next\":";
        json += uint64ToString(nextSequence);
        json += ",\"dropped\":";
        json += uint64ToString(droppedBytes);
        json += ",\"hex\":\"";
        static const char hex[] = "0123456789ABCDEF";
        for (size_t i = 0; i < count; ++i)
        {
            json += hex[bytes[i] >> 4];
            json += hex[bytes[i] & 0x0F];
        }
        json += "\"}";
        server.sendHeader("Cache-Control", "no-store");
        server.send(200, "application/json", json);
    }

    void handleStatus()
    {
        if (
            !requireAuthentication())
        {
            return;
        }


        server.sendHeader(
            "Cache-Control",
            "no-store");


        server.send(
            200,
            "application/json",
            buildStatusJson());
    }


    // ================================================================
    // Settings API
    // ================================================================

    void handleSettings()
    {
        if (
            !requireAuthentication())
        {
            return;
        }


        server.sendHeader(
            "Cache-Control",
            "no-store");


        server.send(
            200,
            "application/json",
            buildSettingsJson(
                settings));
    }


    void handleDefaults()
    {
        if (
            !requireAuthentication())
        {
            return;
        }


        AppSettings defaults =
            makeDefaultSettings();


        /*
         * Authentication is managed separately.
         */

        defaults.webAuthEnabled =
            settings.webAuthEnabled;

        defaults.webAuthUsername =
            settings.webAuthUsername;

        defaults.webAuthSalt =
            settings.webAuthSalt;

        defaults.webAuthHash =
            settings.webAuthHash;


        server.sendHeader(
            "Cache-Control",
            "no-store");


        server.send(
            200,
            "application/json",
            buildSettingsJson(
                defaults));
    }


    void handleSave()
    {
        if (
            !requireAuthentication())
        {
            return;
        }

        uint32_t newGrblBaudRate = settings.grblBaudRate;
        if (server.hasArg("grblBaud"))
        {
            const long requestedBaud = server.arg("grblBaud").toInt();
            if (requestedBaud < 0 || !isValidGrblBaudRate(static_cast<uint32_t>(requestedBaud)))
            {
                server.send(400, "application/json",
                            "{\"ok\":false,\"error\":\"invalid_grbl_baud\"}");
                return;
            }
            newGrblBaudRate = static_cast<uint32_t>(requestedBaud);
        }


        // ------------------------------------------------------------
        // Language
        // ------------------------------------------------------------

        if (
            server.hasArg(
                "language"))
        {
            String language =
                server.arg(
                    "language");


            settings.language =
                language == "de"
                    ? WebLanguage::German
                    : WebLanguage::English;
        }


        // ------------------------------------------------------------
        // Global LED settings
        // ------------------------------------------------------------

        uint8_t newLedPin = settings.ledDataPin;
        uint8_t newGrblPin = settings.grblRxPin;
        uint8_t newFanPwmPin = settings.fanPwmPin;
        uint8_t newDs18b20Pin = settings.ds18b20Pin;

        if (server.hasArg("ledDataPin"))
            newLedPin = static_cast<uint8_t>(server.arg("ledDataPin").toInt());

        if (server.hasArg("grblRxPin"))
            newGrblPin = static_cast<uint8_t>(server.arg("grblRxPin").toInt());

        if (server.hasArg("fanPwmPin"))
            newFanPwmPin = static_cast<uint8_t>(server.arg("fanPwmPin").toInt());

        if (server.hasArg("ds18b20Pin"))
            newDs18b20Pin = static_cast<uint8_t>(server.arg("ds18b20Pin").toInt());

        if (!isValidHardwarePinLayout(newLedPin, newGrblPin, newFanPwmPin, newDs18b20Pin))
        {
            server.send(400, "application/json",
                        "{\"ok\":false,\"error\":\"invalid_or_conflicting_pins\"}");
            return;
        }

        const bool pinRestartRequired =
            newLedPin != settings.ledDataPin ||
            newGrblPin != settings.grblRxPin ||
            newFanPwmPin != settings.fanPwmPin ||
            newDs18b20Pin != settings.ds18b20Pin;
        const bool restartRequired =
            pinRestartRequired || newGrblBaudRate != settings.grblBaudRate;

        settings.ledDataPin = newLedPin;
        settings.grblRxPin = newGrblPin;
        settings.fanPwmPin = newFanPwmPin;
        settings.ds18b20Pin = newDs18b20Pin;
        settings.grblBaudRate = newGrblBaudRate;

        if (
            server.hasArg(
                "ledCount"))
        {
            long value =
                server.arg(
                          "ledCount")
                    .toInt();


            if (
                value < 1)
            {
                value = 1;
            }


            if (
                value > LED_COUNT)
            {
                value =
                    LED_COUNT;
            }


            settings.ledCount =
                static_cast<uint16_t>(
                    value);
        }


        if (
            server.hasArg(
                "brightness"))
        {
            long value =
                server.arg(
                          "brightness")
                    .toInt();


            if (
                value < 0)
            {
                value = 0;
            }


            if (
                value > 255)
            {
                value = 255;
            }


            settings.ledBrightness =
                static_cast<uint8_t>(
                    value);
        }


        // ------------------------------------------------------------
        // LED state configuration
        // ------------------------------------------------------------

        updateStateFromRequest(
            "idle",
            settings.idle);

        updateStateFromRequest(
            "run",
            settings.run);

        updateStateFromRequest(
            "jog",
            settings.jog);

        updateStateFromRequest(
            "home",
            settings.home);

        updateStateFromRequest(
            "hold",
            settings.hold);

        updateStateFromRequest(
            "door",
            settings.door);

        updateStateFromRequest(
            "alarm",
            settings.alarm);

        updateStateFromRequest(
            "tool",
            settings.tool);

        updateStateFromRequest(
            "check",
            settings.check);

        updateStateFromRequest(
            "sleep",
            settings.sleep);


        // ------------------------------------------------------------
        // Persist
        // ------------------------------------------------------------

        saveSettings();


        if (
            ledReference != nullptr)
        {
            ledReference->refresh();
        }


#if DEBUG_ENABLED

        Serial.print(
            "[WEB] Settings saved. Language: ");

        Serial.println(
            webLanguageCode(
                settings.language));

#endif


        server.send(
            200,
            "application/json",
            restartRequired
                ? "{\"ok\":true,\"restartRequired\":true}"
                : "{\"ok\":true,\"restartRequired\":false}");
    }


    // ================================================================
    // LED Preview
    // ================================================================

    void handlePreview()
    {
        if (
            !requireAuthentication())
        {
            return;
        }


        if (
            ledReference == nullptr)
        {
            server.send(
                500,
                "application/json",
                "{\"ok\":false}");

            return;
        }


        LedStateConfig preview =
            {
                CRGB::White,
                EffectType::Solid,
                100
            };


        if (
            server.hasArg(
                "color"))
        {
            htmlToColor(
                server.arg(
                    "color"),
                preview.color);
        }


        if (
            server.hasArg(
                "effect"))
        {
            preview.effect =
                stringToEffect(
                    server.arg(
                        "effect"));
        }


        if (server.hasArg("blockLength"))
            preview.blockLength = constrain(server.arg("blockLength").toInt(), 1L, static_cast<long>(settings.ledCount));
        if (server.hasArg("tailLength"))
            preview.tailLength = constrain(server.arg("tailLength").toInt(), 0L, static_cast<long>(LED_COUNT - 1));

        if (
            server.hasArg(
                "speed"))
        {
            long value =
                server.arg(
                          "speed")
                    .toInt();


            if (
                value < 1)
            {
                value = 1;
            }


            if (
                value > 5000)
            {
                value = 5000;
            }


            preview.speedMs =
                static_cast<uint16_t>(
                    value);
        }


        ledReference->preview(
            preview,
            5000);


        server.send(
            200,
            "application/json",
            "{\"ok\":true}");
    }


    // ================================================================
    // 404
    // ================================================================

    void handleNotFound()
    {
        if (
            !requireAuthentication())
        {
            return;
        }


        server.send(
            404,
            "text/plain",
            "Not found");
    }
}


// ================================================================
// Web interface startup
// ================================================================

void webInterfaceBegin(
    GrblParser *parser,
    LedController *ledController,
    CoolingController *coolingController)
{
    parserReference =
        parser;

    ledReference =
        ledController;

    coolingReference =
        coolingController;


    // ------------------------------------------------------------
    // Required HTTP headers
    // ------------------------------------------------------------

    static const char *headerKeys[] =
        {
            "Authorization"
        };


    server.collectHeaders(
        headerKeys,
        1);


    // ------------------------------------------------------------
    // Pages
    // ------------------------------------------------------------

    server.on("/assets/flexilight.css", HTTP_GET, handleWebStylesheet);
    server.on("/assets/translations.js", HTTP_GET, handleWebTranslations);

    server.on(
        "/",
        HTTP_GET,
        handleDashboard);

    server.on("/led", HTTP_GET, handleLedPage);
    server.on("/wifi", HTTP_GET, handleWifiPage);
    server.on("/system", HTTP_GET, handleSystemPage);
    server.on("/diagnostics", HTTP_GET, handleDiagnosticsPage);
    server.on("/cooling", HTTP_GET, handleCoolingPage);
    server.on("/fan", HTTP_GET, handleCoolingPage);


    server.on(
        "/settings",
        HTTP_GET,
        handleSettingsPage);


    // ------------------------------------------------------------
    // Main API
    // ------------------------------------------------------------

    server.on(
        "/api/status",
        HTTP_GET,
        handleStatus);
    server.on("/api/diagnostics/uart/live", HTTP_GET, handleUartLiveData);

    server.on("/api/cooling/status", HTTP_GET, handleCoolingStatus);
    server.on("/api/cooling/settings", HTTP_POST, handleCoolingSave);
    server.on("/api/cooling/scan", HTTP_POST, handleCoolingScan);
    server.on("/api/cooling/sensors/add", HTTP_POST, []() { handleCoolingSensorMutation(false); });
    server.on("/api/cooling/sensors/update", HTTP_POST, []() { handleCoolingSensorMutation(false); });
    server.on("/api/cooling/sensors/remove", HTTP_POST, []() { handleCoolingSensorMutation(true); });
    server.on("/api/system/update", HTTP_POST,
              handleFirmwareUploadComplete, handleFirmwareUploadChunk);


    server.on(
        "/api/settings",
        HTTP_GET,
        handleSettings);


    server.on(
        "/api/settings/defaults",
        HTTP_GET,
        handleDefaults);


    server.on(
        "/api/settings/save",
        HTTP_POST,
        handleSave);


    server.on(
        "/api/settings/preview",
        HTTP_POST,
        handlePreview);


    // ------------------------------------------------------------
    // Authentication API
    // ------------------------------------------------------------

    server.on(
        "/api/auth/password",
        HTTP_POST,
        handleAuthPassword);


    server.on(
        "/api/auth/enable",
        HTTP_POST,
        handleAuthEnable);


    server.on(
        "/api/auth/disable",
        HTTP_POST,
        handleAuthDisable);


    server.on(
        "/api/auth/remove",
        HTTP_POST,
        handleAuthRemove);


    // ------------------------------------------------------------
    // WiFi API
    // ------------------------------------------------------------

    server.on(
        "/api/wifi/forget",
        HTTP_POST,
        handleWifiForget);


    server.on(
        "/api/system/restart",
        HTTP_POST,
        handleSystemRestart);


    // ------------------------------------------------------------
    // Fallback
    // ------------------------------------------------------------

    server.onNotFound(
        handleNotFound);


    if (networkIsConnected())
    {
        server.begin();
        webServerStarted = true;
    }


#if DEBUG_ENABLED

    Serial.println(
        "[WEB] Server started.");


    Serial.print(
        "[WEB] Open: http://");

    Serial.println(
        networkGetIPAddress());


    Serial.print(
        "[WEB] Firmware: ");

    Serial.println(
        FIRMWARE_VERSION);


    Serial.print(
        "[WEB] Chip: ");

    Serial.println(
        ESP.getChipModel());


    Serial.print(
        "[WEB] Authentication: ");

    Serial.println(
        WebAuth::isEnabled()
            ? "ENABLED"
            : "DISABLED");


    Serial.print(
        "[WEB] Fixed WiFi credentials: ");

    Serial.println(
        networkHasFixedCredentials()
            ? "YES"
            : "NO");

#endif
}


// ================================================================
// Web interface loop
// ================================================================

void webInterfaceUpdate()
{
    if (!webServerStarted && networkIsConnected())
    {
        server.begin();
        webServerStarted = true;
#if DEBUG_ENABLED
        Serial.println("[WEB] Server started after WiFi connection.");
#endif
    }

    if (webServerStarted)
    {
        server.handleClient();
    }

    if (restartPending && millis() - restartRequestedAt >= 750)
    {
        ESP.restart();
    }
}
