#pragma once

#include <Arduino.h>
#include <DallasTemperature.h>
#include <OneWire.h>

#include "app_settings.h"

enum class CoolingSensorStatus : uint8_t
{
    Initializing,
    Ready,
    Missing,
    InvalidFamily,
    InvalidCrc,
    ReadError
};

struct CoolingSensorReading
{
    uint8_t rom[8] = {};
    float temperatureC = 0.0f;
    uint8_t requestedPercent = 0;
    CoolingSensorStatus status = CoolingSensorStatus::Missing;
    bool valid = false;
};

class CoolingController
{
public:
    CoolingController();

    bool begin();
    void update();
    void applySettings();

    bool isPwmReady() const { return pwmReady; }
    bool isInitialized() const { return initialized; }
    bool isSensorValid() const;
    CoolingSensorStatus sensorStatus() const;
    bool isSensorCrcValid() const { return false; }
    String sensorId() const;
    float temperatureC() const;
    uint8_t outputPercent() const { return appliedPercent; }
    uint8_t activePwmPin() const { return activePin; }
    uint8_t configuredSensorCount() const;
    uint8_t discoveredSensorCount() const { return discoveredCount; }
    bool isSensorScanPending() const { return scanRequested; }
    bool sensorReading(uint8_t index, CoolingSensorReading &reading) const;
    bool discoveredSensor(uint8_t index, CoolingSensorReading &reading) const;
    bool isConfigured(const uint8_t rom[8]) const;
    bool isDiscovered(const uint8_t rom[8]) const;
    void requestSensorScan() { scanRequested = true; }
    bool addSensor(const uint8_t rom[8], const char *name, uint8_t targetTemperatureC);
    bool updateSensor(const uint8_t rom[8], const char *name, uint8_t targetTemperatureC);
    bool removeSensor(const uint8_t rom[8]);

private:
    void finishTemperatureConversion();
    void scanSensors();

    OneWire oneWire;
    DallasTemperature sensors;

    bool pwmReady = false;
    bool initialized = false;
    bool conversionPending = false;
    uint8_t appliedPercent = 0;
    uint8_t activePin = 0;
    uint16_t appliedDuty = 0;
    uint16_t targetDuty = 0;
    bool fanStartBoostActive = false;
    unsigned long fanStartBoostStartedAt = 0;
    unsigned long conversionRequestedAt = 0;
    unsigned long lastSensorScanAt = 0;
    unsigned long lastPwmRampAt = 0;
    struct RuntimeSensor
    {
        DeviceAddress address = {};
        float temperatureC = 0.0f;
        float filteredTemperatureC = 0.0f;
        unsigned long sampledAt = 0;
        uint8_t requestedPercent = 0;
        bool discovered = false;
        bool valid = false;
        bool filterInitialized = false;
        bool automaticActive = false;
    } runtimeSensors[MAX_COOLING_SENSORS];
    uint8_t discoveredCount = 0;
    bool initialSensorCheckPending = true;
    bool scanRequested = false;
};
