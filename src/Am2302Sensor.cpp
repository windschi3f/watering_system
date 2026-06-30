#include "Am2302Sensor.h"

Am2302Sensor::Am2302Sensor(uint8_t pin, unsigned long intervalMs)
    : dht(pin, DHT22), readIntervalMs(intervalMs) {
}

void Am2302Sensor::begin() {
    dht.begin();
}

void Am2302Sensor::update() {
    const unsigned long now = millis();

    const bool firstRead = lastReadAttemptMs == 0;

    if (!firstRead && now - lastReadAttemptMs < readIntervalMs) {
        return;
    }

    lastReadAttemptMs = now;

    const float newHumidity = dht.readHumidity();
    const float newTemperature = dht.readTemperature();

    if (isnan(newHumidity) || isnan(newTemperature)) {
        errorCount++;
        return;
    }

    humidityPercent = newHumidity;
    temperatureC = newTemperature;
    validReading = true;
    lastSuccessfulReadMs = now;
}

bool Am2302Sensor::hasValidReading() const {
    return validReading;
}

float Am2302Sensor::getTemperatureC() const {
    return temperatureC;
}

float Am2302Sensor::getHumidityPercent() const {
    return humidityPercent;
}

unsigned long Am2302Sensor::getLastSuccessfulReadMs() const {
    return lastSuccessfulReadMs;
}

unsigned int Am2302Sensor::getErrorCount() const {
    return errorCount;
}