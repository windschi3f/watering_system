#pragma once

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

class Ds18b20Sensor {
public:
    Ds18b20Sensor(uint8_t pin, unsigned long readIntervalMs);

    bool begin();

    void update();

    bool isAvailable() const;

    bool hasValidReading() const;

    float getTemperatureC() const;

    unsigned int getErrorCount() const;

    unsigned long getLastSuccessfulReadMs() const;

private:
    OneWire oneWire;
    DallasTemperature sensors;

    unsigned long readIntervalMs;
    unsigned long lastReadAttemptMs = 0;
    unsigned long lastSuccessfulReadMs = 0;

    bool available = false;
    bool validReading = false;

    float temperatureC = NAN;

    unsigned int errorCount = 0;
};