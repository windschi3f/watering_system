#include "SoilMoistureSensor.h"

SoilMoistureSensor::SoilMoistureSensor(uint8_t pin, int soilDryRaw, int soilWetRaw)
    : pin(pin), soilDryRaw(soilDryRaw), soilWetRaw(soilWetRaw) {
}

void SoilMoistureSensor::begin() {
    pinMode(pin, INPUT);
}

void SoilMoistureSensor::update() {
    rawValue = analogRead(pin);

    int mappedPercent = map(rawValue, soilDryRaw, soilWetRaw, 0, 100);
    mappedPercent = constrain(mappedPercent, 0, 100);

    moisturePercent = static_cast<uint8_t>(mappedPercent);
}

int SoilMoistureSensor::getRawValue() const {
    return rawValue;
}

uint8_t SoilMoistureSensor::getMoisturePercent() const {
    return moisturePercent;
}

void SoilMoistureSensor::setSoilDryRaw(int soilDryRaw) {
    this->soilDryRaw = soilDryRaw;
}

void SoilMoistureSensor::setSoilWetRaw(int soilWetRaw) {
    this->soilWetRaw = soilWetRaw;
}