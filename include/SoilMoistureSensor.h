#pragma once

#include <Arduino.h>

class SoilMoistureSensor {
public:
    explicit SoilMoistureSensor(uint8_t pin, int soilDryRaw, int soilWetRaw);

    void begin();

    void update();

    int getRawValue() const;

    uint8_t getMoisturePercent() const;

    void setSoilDryRaw(int soilDryRaw);

    void setSoilWetRaw(int soilWetRaw);

private:
    uint8_t pin;

    int soilDryRaw;
    int soilWetRaw;

    int rawValue = 0;
    uint8_t moisturePercent = 0;
};