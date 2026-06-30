#include "Ds18b20Sensor.h"

Ds18b20Sensor::Ds18b20Sensor(uint8_t pin, unsigned long intervalMs)
    : oneWire(pin), sensors(&oneWire), readIntervalMs(intervalMs) {
}

bool Ds18b20Sensor::begin() {
    sensors.begin();

    available = sensors.getDeviceCount() > 0;

    return available;
}

void Ds18b20Sensor::update() {
    const unsigned long now = millis();

    const bool firstRead = lastReadAttemptMs == 0;

    if (!firstRead && now - lastReadAttemptMs < readIntervalMs) {
        return;
    }

    lastReadAttemptMs = now;

    if (!available) {
        available = sensors.getDeviceCount() > 0;

        if (!available) {
            errorCount++;
            return;
        }
    }

    sensors.requestTemperatures();

    const float newTemperatureC = sensors.getTempCByIndex(0);

    if (newTemperatureC == DEVICE_DISCONNECTED_C) {
        errorCount++;
        return;
    }

    temperatureC = newTemperatureC;
    validReading = true;
    lastSuccessfulReadMs = now;
}

bool Ds18b20Sensor::isAvailable() const {
    return available;
}

bool Ds18b20Sensor::hasValidReading() const {
    return validReading;
}

float Ds18b20Sensor::getTemperatureC() const {
    return temperatureC;
}

unsigned long Ds18b20Sensor::getLastSuccessfulReadMs() const {
    return lastSuccessfulReadMs;
}

unsigned int Ds18b20Sensor::getErrorCount() const {
    return errorCount;
}