#pragma once

#include <Arduino.h>
#include <Adafruit_BMP280.h>

class Bmp280Sensor {
public:
    explicit Bmp280Sensor(uint8_t i2cAddress);

    bool begin();

    void update();

    bool isAvailable() const;

    float getTemperatureC() const;

    float getPressureHpa() const;

private:
    Adafruit_BMP280 bmp;
    uint8_t i2cAddress;

    bool available = false;

    float temperatureC = NAN;
    float pressureHpa = NAN;
};