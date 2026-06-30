#include <Arduino.h>
#include <Wire.h>

#include "Pump.h"
#include "PumpTimer.h"
#include "FloatSwitch.h"
#include <Bmp280Sensor.h>

constexpr unsigned long INTERVAL_MS = 5000;

constexpr uint8_t PUMP_PIN = 4;
constexpr unsigned long PUMP_DURATION_MS = 1000;
constexpr uint8_t FLOAT_SWITCH_PIN = 3;

constexpr uint8_t I2C_SDA_PIN = 7;
constexpr uint8_t I2C_SCL_PIN = 6;
constexpr uint8_t BMP_I2C_ADDRESS = 0x76;

Pump pump(PUMP_PIN);
PumpTimer pumpTimer(pump);
FloatSwitch floatSwitch(FLOAT_SWITCH_PIN);
Bmp280Sensor bmpSensor(BMP_I2C_ADDRESS);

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
}

void loop() {
    pumpTimer.update();

    const unsigned long now = millis();
    const bool isWaterEmpty = floatSwitch.isClosed();

    if (now - lastIntervalCheckMs >= INTERVAL_MS) {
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

        lastIntervalCheckMs = now;
    }
}