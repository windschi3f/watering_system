#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class OledDisplay {
public:
    explicit OledDisplay(uint8_t address, int width, int height);

    bool begin();

    bool isAvailable() const;

    void showStatus(
        bool waterEmpty,
        bool pumpRunning,
        int soilMoisturePercent,
        float airTemperatureC,
        float humidityPercent,
        float waterTemperatureC,
        float pressureHpa
    );

private:
    uint8_t address;
    int width;
    int height;

    Adafruit_SSD1306 display;

    bool available = false;

    void printFloatOrDash(float value, uint8_t decimals);
};