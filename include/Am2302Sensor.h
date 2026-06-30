#pragma once

#include <Arduino.h>
#include <DHT.h>

class Am2302Sensor {
public:
    Am2302Sensor(uint8_t pin, unsigned long readIntervalMs);

    void begin();

    void update();

    bool hasValidReading() const;

    float getTemperatureC() const;

    float getHumidityPercent() const;

    unsigned long getLastSuccessfulReadMs() const;

    unsigned int getErrorCount() const;

private:
    DHT dht;

    unsigned long readIntervalMs;
    unsigned long lastReadAttemptMs = 0;
    unsigned long lastSuccessfulReadMs = 0;

    float temperatureC = NAN;
    float humidityPercent = NAN;

    bool validReading = false;
    unsigned int errorCount = 0;
};