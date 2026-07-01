#include <Arduino.h>
#include <Wire.h>

#include "Pump.h"
#include "PumpTimer.h"
#include "FloatSwitch.h"
#include "Bmp280Sensor.h"
#include "Am2302Sensor.h"
#include "Ds18b20Sensor.h"
#include <SoilMoistureSensor.h>

constexpr unsigned long INTERVAL_MS = 10000;

constexpr uint8_t PUMP_PIN = 4;
constexpr unsigned long PUMP_DURATION_MS = 1000;
constexpr uint8_t FLOAT_SWITCH_PIN = 3;

constexpr uint8_t I2C_SDA_PIN = 7;
constexpr uint8_t I2C_SCL_PIN = 6;
constexpr uint8_t BMP_I2C_ADDRESS = 0x76;

constexpr uint8_t AM2302_PIN = 5;
constexpr unsigned long AM2302_READ_INTERVAL_MS = 5000;

constexpr uint8_t DS18B20_PIN = 2;
constexpr unsigned long DS18B20_READ_INTERVAL_MS = 5000;

constexpr uint8_t SOIL_MOISTURE_PIN = 1;
constexpr int SOIL_DRY_RAW = 3600;
constexpr int SOIL_WET_RAW = 1200;

SoilMoistureSensor soilMoistureSensor(
    SOIL_MOISTURE_PIN,
    SOIL_DRY_RAW,
    SOIL_WET_RAW
);

Pump pump(PUMP_PIN);
PumpTimer pumpTimer(pump);
FloatSwitch floatSwitch(FLOAT_SWITCH_PIN);
Bmp280Sensor bmpSensor(BMP_I2C_ADDRESS);
Am2302Sensor am2302Sensor(AM2302_PIN, AM2302_READ_INTERVAL_MS);
Ds18b20Sensor waterTempSensor(DS18B20_PIN, DS18B20_READ_INTERVAL_MS);

unsigned long lastIntervalCheckMs = 0;

void setup() {
    Serial.begin(115200);
    delay(3000);

    pump.begin();
    floatSwitch.begin();

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    if (bmpSensor.begin()) {
        Serial.println("BMP280 gefunden");
    } else {
        Serial.println("BMP280 nicht gefunden");
    }

    am2302Sensor.begin();

    if (waterTempSensor.begin()) {
        Serial.println("DS18B20 gefunden");
    } else {
        Serial.println("DS18B20 nicht gefunden");
    }

    soilMoistureSensor.begin();
}

void loop() {
    pumpTimer.update();

    const unsigned long now = millis();
    const bool isWaterEmpty = floatSwitch.isClosed();

    if (now - lastIntervalCheckMs >= INTERVAL_MS) {
        Serial.print("-------------------------------\n");
        Serial.print("Wasserstand: ");
        Serial.println(isWaterEmpty ? "leer" : "voll");

        if (!pumpTimer.isActive() && !isWaterEmpty) {
            Serial.println("Pumpe startet fuer 1 Sekunde");

            pumpTimer.startFor(PUMP_DURATION_MS);
        }

        if (bmpSensor.isAvailable()) {
            bmpSensor.update();
            
            Serial.print("Temperatur BMP280: ");
            Serial.print(bmpSensor.getTemperatureC());
            Serial.println(" °C");

            Serial.print("Luftdruck BMP280: ");
            Serial.print(bmpSensor.getPressureHpa());
            Serial.println(" hPa");
        }

        am2302Sensor.update();

        if (am2302Sensor.hasValidReading()) {
            Serial.print("Temperatur AM2302: ");
            Serial.print(am2302Sensor.getTemperatureC());
            Serial.println(" °C");

            Serial.print("Luftfeuchtigkeit AM2302: ");
            Serial.print(am2302Sensor.getHumidityPercent());
            Serial.println(" %");
        } else {
            Serial.println("Noch keine gueltige AM2302-Messung");
        }

        Serial.print("AM2302 Fehler: ");
        Serial.println(am2302Sensor.getErrorCount());

        waterTempSensor.update();
        if (waterTempSensor.hasValidReading()) {
            Serial.print("Temperatur DS18B20: ");
            Serial.print(waterTempSensor.getTemperatureC());
            Serial.println(" °C");
        } else {
            Serial.println("Noch keine gueltige DS18B20-Messung");
        }

        Serial.print("DS18B20 Fehler: ");
        Serial.println(waterTempSensor.getErrorCount());

        soilMoistureSensor.update();
        Serial.print("Bodenfeuchte raw: ");
        Serial.println(soilMoistureSensor.getRawValue());
        Serial.print("Bodenfeuchte: ");
        Serial.print(soilMoistureSensor.getMoisturePercent());
        Serial.println(" %");

        lastIntervalCheckMs = now;
    }
}