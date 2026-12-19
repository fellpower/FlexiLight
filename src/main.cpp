/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  WS2812 machine status lighting for grblHAL / FlexiHAL
 *
 *  File:        main.cpp
 *  Description: Main application entry point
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

#include <Arduino.h>
#include <esp_ota_ops.h>

#include "app_settings.h"
#include "config.h"
#include "cooling_controller.h"
#include "grbl_parser.h"
#include "led_controller.h"
#include "network_manager.h"
#include "settings_store.h"
#include "uart_diagnostics.h"
#include "web_interface.h"

HardwareSerial GrblSerial(1);

GrblParser parser;
LedController ledController;
CoolingController coolingController;

MachineState lastLedState =
    MachineState::Unknown;

unsigned long firmwareBootStartedAt = 0;
unsigned long lastOtaConfirmationAttemptAt = 0;
bool firmwareBootConfirmationChecked = false;

void updateWifiStatusLed()
{
  static unsigned long lastBlinkAt = 0;
  static bool ledOn = false;
  const unsigned long now = millis();

  if (networkIsConnected())
  {
    ledOn = true;
  }
  else if (networkIsConfigPortalActive())
  {
    if (now - lastBlinkAt >= 500)
    {
      lastBlinkAt = now;
      ledOn = !ledOn;
    }
  }
  else
  {
    ledOn = false;
    lastBlinkAt = now;
  }

  // XIAO ESP32-S3 user LED is connected to GPIO21 and is active-low.
  digitalWrite(LED_BUILTIN, ledOn ? LOW : HIGH);
}

void confirmOtaFirmwareAfterStableBoot()
{
  const unsigned long now = millis();
  if (firmwareBootConfirmationChecked ||
      now - firmwareBootStartedAt < 30000UL ||
      (lastOtaConfirmationAttemptAt != 0 &&
       now - lastOtaConfirmationAttemptAt < 5000UL))
  {
    return;
  }

  lastOtaConfirmationAttemptAt = now;

  const esp_partition_t *runningPartition = esp_ota_get_running_partition();
  if (runningPartition == nullptr)
    return;

  esp_ota_img_states_t imageState;
  if (esp_ota_get_state_partition(runningPartition, &imageState) != ESP_OK)
    return;

  if (imageState != ESP_OTA_IMG_PENDING_VERIFY)
  {
    firmwareBootConfirmationChecked = true;
    return;
  }

  const esp_err_t result = esp_ota_mark_app_valid_cancel_rollback();
  if (result == ESP_OK)
  {
    firmwareBootConfirmationChecked = true;
    completeSettingsMigration();
    Serial.println("[OTA] Firmware confirmed after stable startup.");
  }
  else
    Serial.printf("[OTA] Could not confirm firmware (%d).\n", static_cast<int>(result));
}

void setup()
{
  firmwareBootStartedAt = millis();

  pinMode(FAN_PWM_PIN, OUTPUT);
  digitalWrite(FAN_PWM_PIN, LOW);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);

  Serial.begin(115200);

  unsigned long serialWaitStart =
      millis();

  while (
      !Serial &&
      millis() - serialWaitStart < 5000)
  {
    delay(10);
  }

  Serial.println();

  Serial.println(
      "========================================");

  Serial.println(
      " FlexiLight");

  Serial.println(
      " XIAO ESP32-S3");

  Serial.println(
      "========================================");

  Serial.println();

  loadSettings();

  pinMode(settings.fanPwmPin, OUTPUT);
  digitalWrite(settings.fanPwmPin, LOW);

  Serial.print(
      "grblHAL RX GPIO:   ");

  Serial.println(
      settings.grblRxPin);

  Serial.print(
      "grblHAL baud rate: ");

  Serial.println(
      settings.grblBaudRate);

  Serial.println();

  GrblSerial.begin(
      settings.grblBaudRate,
      SERIAL_8N1,
      settings.grblRxPin,
      -1);
  uartDiagnosticsInitialize(settings.grblRxPin, settings.grblBaudRate,
                            uart_get_RxPin(1), GrblSerial.baudRate());
  GrblSerial.onReceiveError([](hardwareSerial_error_t error)
                            { uartDiagnosticsRecordError(static_cast<uint8_t>(error)); });

  ledController.begin();

  coolingController.begin();

  networkBegin();

  webInterfaceBegin(
      &parser,
      &ledController,
      &coolingController);

  Serial.println();

  Serial.println(
      "UART listener started.");

  Serial.println(
      "Waiting for grblHAL status reports...");

  Serial.println();
}

void loop()
{
  while (
      GrblSerial.available() > 0)
  {
    char c =
        GrblSerial.read();

    uartDiagnosticsRecordByte(static_cast<uint8_t>(c));
    parser.processByte(c);
  }

  MachineState currentState =
      parser.getState();

  if (
      currentState != lastLedState)
  {
    lastLedState =
        currentState;

    ledController.setState(
        currentState);
  }

  ledController.update();

  coolingController.update();

  networkUpdate();

  updateWifiStatusLed();

  webInterfaceUpdate();

  confirmOtaFirmwareAfterStableBoot();
}
