#include "Bmp280Sensor.h"

Bmp280Sensor::Bmp280Sensor(uint8_t i2cAddress)
    : i2cAddress(i2cAddress) {
}

bool Bmp280Sensor::begin() {
    available = bmp.begin(i2cAddress);
    return available;
}

void Bmp280Sensor::update() {
    if (available) {
        temperatureC = bmp.readTemperature();
        pressureHpa = bmp.readPressure() / 100.0F;
    }
}

bool Bmp280Sensor::isAvailable() const {
    return available;
}

float Bmp280Sensor::getTemperatureC() const {
    return temperatureC;
}

float Bmp280Sensor::getPressureHpa() const {
    return pressureHpa;
}