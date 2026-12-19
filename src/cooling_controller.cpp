#include "cooling_controller.h"

#include <math.h>
#include <string.h>

#include "app_settings.h"
#include "config.h"
#include "cooling_logic.h"
#include "settings_store.h"

namespace
{
    bool sameRom(const uint8_t left[8], const uint8_t right[8])
    {
        return memcmp(left, right, 8) == 0;
    }

    int configuredIndex(const uint8_t rom[8])
    {
        for (uint8_t i = 0; i < settings.coolingSensorCount; ++i)
            if (sameRom(settings.coolingSensors[i].rom, rom))
                return i;
        return -1;
    }

}

CoolingController::CoolingController()
    : sensors(&oneWire)
{
}

bool CoolingController::begin()
{
    if (!isValidHardwarePinLayout(settings.ledDataPin, settings.grblRxPin, settings.fanPwmPin, settings.ds18b20Pin))
    {
        Serial.println("[COOLING] Invalid hardware pin layout; fan output remains off.");
        pwmReady = false;
        return false;
    }

    activePin = settings.fanPwmPin;
    pinMode(activePin, OUTPUT);
    digitalWrite(activePin, LOW);
    appliedPercent = 0;
    appliedDuty = targetDuty = 0;
    lastPwmRampAt = millis();

    const uint32_t actualFrequency = ledcSetup(FAN_PWM_CHANNEL, FAN_PWM_FREQUENCY, FAN_PWM_RESOLUTION_BITS);
    if (actualFrequency == 0)
    {
        Serial.println("[COOLING] LEDC initialization failed; fan output remains off.");
        return false;
    }
    ledcAttachPin(activePin, FAN_PWM_CHANNEL);
    ledcWrite(FAN_PWM_CHANNEL, 0);
    pwmReady = true;

    oneWire.begin(settings.ds18b20Pin);
    sensors.begin();
    sensors.setResolution(12);
    sensors.setWaitForConversion(false);
    sensors.setCheckForConversion(false);
    scanSensors();
    initialized = true;
    applySettings();
    Serial.printf("[COOLING] PWM GPIO %u at %u Hz; %u sensor(s) configured, %u discovered.\n",
                  activePin, actualFrequency, settings.coolingSensorCount, discoveredCount);
    return true;
}

uint8_t CoolingController::configuredSensorCount() const
{
    return settings.coolingSensorCount;
}

bool CoolingController::sensorReading(uint8_t index, CoolingSensorReading &reading) const
{
    if (index >= settings.coolingSensorCount)
        return false;
    const CoolingSensorConfig &config = settings.coolingSensors[index];
    memcpy(reading.rom, config.rom, 8);
    int runtimeIndex = -1;
    for (uint8_t i = 0; i < discoveredCount; ++i)
        if (sameRom(runtimeSensors[i].address, config.rom))
            runtimeIndex = i;
    if (runtimeIndex < 0)
    {
        reading.status = CoolingSensorStatus::Missing;
        return true;
    }
    const RuntimeSensor &runtime = runtimeSensors[runtimeIndex];
    reading.temperatureC = runtime.temperatureC;
    reading.requestedPercent = runtime.requestedPercent;
    reading.valid = runtime.valid && millis() - runtime.sampledAt <= COOLING_SENSOR_STALE_MS;
    reading.status = reading.valid ? CoolingSensorStatus::Ready :
                     runtime.discovered ? CoolingSensorStatus::ReadError : CoolingSensorStatus::Missing;
    return true;
}

bool CoolingController::isSensorValid() const
{
    if (settings.coolingSensorCount == 0)
        return false;
    for (uint8_t i = 0; i < settings.coolingSensorCount; ++i)
    {
        CoolingSensorReading reading;
        if (!sensorReading(i, reading) || !reading.valid)
            return false;
    }
    return true;
}

CoolingSensorStatus CoolingController::sensorStatus() const
{
    if (settings.coolingSensorCount == 0)
        return CoolingSensorStatus::Missing;
    return isSensorValid() ? CoolingSensorStatus::Ready : CoolingSensorStatus::Missing;
}

float CoolingController::temperatureC() const
{
    CoolingSensorReading reading;
    return sensorReading(0, reading) && reading.valid ? reading.temperatureC : 0.0f;
}

String CoolingController::sensorId() const
{
    if (settings.coolingSensorCount == 0)
        return String();
    static const char hex[] = "0123456789ABCDEF";
    String result;
    result.reserve(16);
    for (uint8_t i = 0; i < 8; ++i)
    {
        const uint8_t byte = settings.coolingSensors[0].rom[i];
        result += hex[(byte >> 4) & 0x0F];
        result += hex[byte & 0x0F];
    }
    return result;
}

bool CoolingController::isDiscovered(const uint8_t rom[8]) const
{
    for (uint8_t i = 0; i < discoveredCount; ++i)
        if (sameRom(runtimeSensors[i].address, rom))
            return true;
    return false;
}

bool CoolingController::isConfigured(const uint8_t rom[8]) const
{
    return configuredIndex(rom) >= 0;
}

bool CoolingController::discoveredSensor(uint8_t index, CoolingSensorReading &reading) const
{
    if (index >= discoveredCount)
        return false;
    const RuntimeSensor &runtime = runtimeSensors[index];
    memcpy(reading.rom, runtime.address, 8);
    reading.temperatureC = runtime.temperatureC;
    reading.requestedPercent = runtime.requestedPercent;
    reading.valid = runtime.valid && millis() - runtime.sampledAt <= COOLING_SENSOR_STALE_MS;
    reading.status = reading.valid ? CoolingSensorStatus::Ready : CoolingSensorStatus::ReadError;
    return true;
}

bool CoolingController::addSensor(const uint8_t rom[8], const char *name, uint8_t targetTemperatureC)
{
    if (settings.coolingSensorCount >= MAX_COOLING_SENSORS || !isDiscovered(rom) ||
        configuredIndex(rom) >= 0 || rom[0] != 0x28 || targetTemperatureC > 115)
        return false;
    CoolingSensorConfig &config = settings.coolingSensors[settings.coolingSensorCount++];
    memcpy(config.rom, rom, 8);
    strlcpy(config.name, name == nullptr || name[0] == '\0' ? "DS18B20" : name, sizeof(config.name));
    config.targetTemperatureC = targetTemperatureC;
    saveSettings();
    applySettings();
    return true;
}

bool CoolingController::updateSensor(const uint8_t rom[8], const char *name, uint8_t targetTemperatureC)
{
    const int index = configuredIndex(rom);
    if (index < 0 || targetTemperatureC > 115)
        return false;
    CoolingSensorConfig &config = settings.coolingSensors[index];
    strlcpy(config.name, name == nullptr || name[0] == '\0' ? "DS18B20" : name, sizeof(config.name));
    config.targetTemperatureC = targetTemperatureC;
    saveSettings();
    applySettings();
    return true;
}

bool CoolingController::removeSensor(const uint8_t rom[8])
{
    const int index = configuredIndex(rom);
    if (index < 0)
        return false;
    for (uint8_t i = static_cast<uint8_t>(index); i + 1 < settings.coolingSensorCount; ++i)
        settings.coolingSensors[i] = settings.coolingSensors[i + 1];
    --settings.coolingSensorCount;
    memset(&settings.coolingSensors[settings.coolingSensorCount], 0, sizeof(CoolingSensorConfig));
    saveSettings();
    applySettings();
    return true;
}

void CoolingController::scanSensors()
{
    RuntimeSensor previous[MAX_COOLING_SENSORS];
    memcpy(previous, runtimeSensors, sizeof(runtimeSensors));
    memset(runtimeSensors, 0, sizeof(runtimeSensors));
    discoveredCount = 0;
    DeviceAddress address = {};
    oneWire.reset_search();
    while (discoveredCount < MAX_COOLING_SENSORS && oneWire.search(address))
    {
        if (address[0] != 0x28 || OneWire::crc8(address, 7) != address[7])
            continue;
        bool duplicate = false;
        for (uint8_t i = 0; i < discoveredCount; ++i)
            duplicate |= sameRom(runtimeSensors[i].address, address);
        if (duplicate)
            continue;
        RuntimeSensor &runtime = runtimeSensors[discoveredCount++];
        for (const RuntimeSensor &oldRuntime : previous)
            if (oldRuntime.discovered && sameRom(oldRuntime.address, address))
                runtime = oldRuntime;
        memcpy(runtime.address, address, sizeof(DeviceAddress));
        runtime.discovered = true;
    }
    oneWire.reset_search();
    lastSensorScanAt = millis();
    scanRequested = false;

    if (legacyCoolingSensorMigrationPending && settings.coolingSensorCount == 0 && discoveredCount == 1)
    {
        CoolingSensorConfig &legacy = settings.coolingSensors[settings.coolingSensorCount++];
        memcpy(legacy.rom, runtimeSensors[0].address, 8);
        strlcpy(legacy.name, "DS18B20", sizeof(legacy.name));
        legacy.targetTemperatureC = settings.fanTargetTemperatureC;
        legacyCoolingSensorMigrationPending = false;
        saveSettings();
    }
    else if (legacyCoolingSensorMigrationPending && discoveredCount > 1)
    {
        // The old single-sensor schema had no ROM ID. Avoid guessing by bus order.
        legacyCoolingSensorMigrationPending = false;
        saveSettings();
    }

    if (!conversionPending && discoveredCount > 0)
    {
        sensors.requestTemperatures();
        conversionRequestedAt = millis();
        conversionPending = true;
    }
    initialSensorCheckPending = discoveredCount > 0 && settings.coolingSensorCount > 0;
    if (initialized)
        applySettings();
}

void CoolingController::finishTemperatureConversion()
{
    const unsigned long now = millis();
    for (uint8_t i = 0; i < discoveredCount; ++i)
    {
        RuntimeSensor &runtime = runtimeSensors[i];
        const float reading = sensors.getTempC(runtime.address);
        runtime.valid = isfinite(reading) && reading >= -55.0f && reading <= 125.0f && reading != DEVICE_DISCONNECTED_C;
        runtime.sampledAt = now;
        if (!runtime.valid)
            continue;
        runtime.temperatureC = reading;
        if (!runtime.filterInitialized)
        {
            runtime.filteredTemperatureC = reading;
            runtime.filterInitialized = true;
        }
        else
            runtime.filteredTemperatureC += (reading - runtime.filteredTemperatureC) * 0.4f;
    }
    conversionPending = false;
    initialSensorCheckPending = false;
    applySettings();
}

void CoolingController::update()
{
    if (!pwmReady)
        return;
    const unsigned long now = millis();
    if (conversionPending && now - conversionRequestedAt >= DS18B20_CONVERSION_MS)
        finishTemperatureConversion();
    if (scanRequested || now - lastSensorScanAt >= COOLING_SENSOR_SCAN_INTERVAL_MS)
        scanSensors();
    if (!conversionPending && discoveredCount > 0 && now - conversionRequestedAt >= COOLING_SAMPLE_INTERVAL_MS)
    {
        sensors.requestTemperatures();
        conversionRequestedAt = now;
        conversionPending = true;
    }
    applySettings();
}

void CoolingController::applySettings()
{
    if (!pwmReady || !initialized)
        return;
    uint8_t targetPercent = settings.fanManualPercent;
    bool failSafeFullSpeed = false;
    if (settings.fanAutomatic)
    {
        if (initialSensorCheckPending)
            return;
        bool unavailable = legacyCoolingSensorMigrationPending;
        uint8_t maximumRequested = settings.fanMinimumPercent;
        const unsigned long now = millis();
        for (uint8_t configIndex = 0; configIndex < settings.coolingSensorCount; ++configIndex)
        {
            const CoolingSensorConfig &config = settings.coolingSensors[configIndex];
            int runtimeIndex = -1;
            for (uint8_t j = 0; j < discoveredCount; ++j)
                if (sameRom(runtimeSensors[j].address, config.rom))
                    runtimeIndex = j;
            if (runtimeIndex < 0)
            {
                for (uint8_t i = 0; i < discoveredCount; ++i)
                    if (sameRom(runtimeSensors[i].address, config.rom))
                        runtimeSensors[i].requestedPercent = 100;
                unavailable = true;
                continue;
            }
            RuntimeSensor &runtime = runtimeSensors[runtimeIndex];
            if (!runtime.valid || now - runtime.sampledAt > COOLING_SENSOR_STALE_MS)
            {
                runtime.requestedPercent = 100;
                unavailable = true;
                continue;
            }
            const int16_t temperatureDeciC = static_cast<int16_t>(runtime.filteredTemperatureC * 10.0f);
            if (!runtime.automaticActive && shouldStartAutomaticCooling(temperatureDeciC, config.targetTemperatureC))
                runtime.automaticActive = true;
            else if (runtime.automaticActive && shouldStopAutomaticCooling(temperatureDeciC, config.targetTemperatureC))
                runtime.automaticActive = false;
            runtime.requestedPercent = runtime.automaticActive
                ? calculateAutomaticFanPercent(true, temperatureDeciC, settings.fanMinimumPercent, config.targetTemperatureC)
                : settings.fanMinimumPercent;
            if (runtime.requestedPercent > maximumRequested)
                maximumRequested = runtime.requestedPercent;
        }
        if (unavailable)
        {
            targetPercent = 100;
            failSafeFullSpeed = true;
        }
        else
            targetPercent = maximumRequested;
    }
    if (targetPercent > 0 && targetPercent < settings.fanMinimumPercent)
        targetPercent = settings.fanMinimumPercent;
    constexpr uint16_t maximumDuty = (1U << FAN_PWM_RESOLUTION_BITS) - 1U;
    targetDuty = static_cast<uint16_t>((static_cast<uint32_t>(targetPercent) * maximumDuty + 50U) / 100U);
    const unsigned long now = millis();
    if (targetPercent == 0)
    {
        if (appliedDuty != 0) ledcWrite(FAN_PWM_CHANNEL, 0);
        appliedDuty = appliedPercent = 0;
        fanStartBoostActive = false;
        lastPwmRampAt = now;
        return;
    }
    if (failSafeFullSpeed)
    {
        appliedDuty = maximumDuty;
        appliedPercent = 100;
        fanStartBoostActive = false;
        ledcWrite(FAN_PWM_CHANNEL, appliedDuty);
        lastPwmRampAt = now;
        return;
    }
    if (appliedDuty == 0 && !fanStartBoostActive)
    {
        fanStartBoostActive = true;
        fanStartBoostStartedAt = now;
        appliedDuty = maximumDuty;
        appliedPercent = 100;
        ledcWrite(FAN_PWM_CHANNEL, appliedDuty);
        lastPwmRampAt = now;
        return;
    }
    if (fanStartBoostActive)
    {
        if (now - fanStartBoostStartedAt < COOLING_FAN_START_BOOST_MS) return;
        fanStartBoostActive = false;
        lastPwmRampAt = now;
    }
    if (now - lastPwmRampAt < COOLING_PWM_RAMP_INTERVAL_MS || appliedDuty == targetDuty) return;
    lastPwmRampAt = now;
    if (appliedDuty < targetDuty)
    {
        const uint32_t nextDuty = static_cast<uint32_t>(appliedDuty) + COOLING_PWM_RAMP_DUTY_STEP;
        appliedDuty = static_cast<uint16_t>(nextDuty > targetDuty ? targetDuty : nextDuty);
    }
    else
        appliedDuty = static_cast<uint16_t>(appliedDuty - targetDuty > COOLING_PWM_RAMP_DUTY_STEP
            ? appliedDuty - COOLING_PWM_RAMP_DUTY_STEP : targetDuty);
    ledcWrite(FAN_PWM_CHANNEL, appliedDuty);
    appliedPercent = static_cast<uint8_t>((static_cast<uint32_t>(appliedDuty) * 100U + maximumDuty / 2U) / maximumDuty);
}
