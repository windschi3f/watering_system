#include <Arduino.h>
#include <Wire.h>

#include "Pump.h"
#include "PumpTimer.h"
#include "FloatSwitch.h"
#include "Bmp280Sensor.h"
#include "Am2302Sensor.h"
#include "Ds18b20Sensor.h"
#include "SoilMoistureSensor.h"
#include "OledDisplay.h"
#include "RotaryEncoder.h"

constexpr unsigned long INTERVAL_MS = 10000;

constexpr uint8_t PUMP_PIN = 4;
constexpr unsigned long PUMP_DURATION_MS = 1000;
constexpr uint8_t FLOAT_SWITCH_PIN = 3;

constexpr uint8_t I2C_SDA_PIN = 7;
constexpr uint8_t I2C_SCL_PIN = 6;

constexpr uint8_t BMP_I2C_ADDRESS = 0x76;

constexpr uint8_t OLED_ADDRESS = 0x3C;
constexpr int OLED_WIDTH = 128;
constexpr int OLED_HEIGHT = 64;

constexpr uint8_t AM2302_PIN = 5;
constexpr unsigned long AM2302_READ_INTERVAL_MS = 5000;

constexpr uint8_t DS18B20_PIN = 2;
constexpr unsigned long DS18B20_READ_INTERVAL_MS = 5000;

constexpr uint8_t SOIL_MOISTURE_PIN = 1;
constexpr int SOIL_DRY_RAW = 3600;
constexpr int SOIL_WET_RAW = 1200;

constexpr uint8_t ENCODER_CLK_PIN = 10;
constexpr uint8_t ENCODER_DT_PIN = 20;
constexpr uint8_t ENCODER_BUTTON_PIN = 21;

Pump pump(PUMP_PIN);
PumpTimer pumpTimer(pump);

FloatSwitch floatSwitch(FLOAT_SWITCH_PIN);

Bmp280Sensor bmpSensor(BMP_I2C_ADDRESS);

Am2302Sensor am2302Sensor(
    AM2302_PIN,
    AM2302_READ_INTERVAL_MS
);

Ds18b20Sensor waterTempSensor(
    DS18B20_PIN,
    DS18B20_READ_INTERVAL_MS
);

SoilMoistureSensor soilMoistureSensor(
    SOIL_MOISTURE_PIN,
    SOIL_DRY_RAW,
    SOIL_WET_RAW
);

OledDisplay oledDisplay(
    OLED_ADDRESS,
    OLED_WIDTH,
    OLED_HEIGHT
);

RotaryEncoder rotaryEncoder(
    ENCODER_CLK_PIN,
    ENCODER_DT_PIN,
    ENCODER_BUTTON_PIN
);

unsigned long lastIntervalCheckMs = 0;
uint8_t soilMoisturePercent = 0;
float airTemperatureC = NAN;
float humidityPercent = NAN;
float waterTemperatureC = NAN;
float pressureHpa = NAN;
float bmpTemperatureC = NAN;
int rotaryEncoderPosition = 0;

void setup() {
    Serial.begin(115200);
    delay(3000);

    pump.begin();
    floatSwitch.begin();
    soilMoistureSensor.begin();

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    if (bmpSensor.begin()) {
        Serial.println("BMP280 gefunden");
    } else {
        Serial.println("BMP280 nicht gefunden");
    }

    if (oledDisplay.begin()) {
        Serial.println("OLED gefunden");
    } else {
        Serial.println("OLED nicht gefunden");
    }

    am2302Sensor.begin();

    if (waterTempSensor.begin()) {
        Serial.println("DS18B20 gefunden");
    } else {
        Serial.println("DS18B20 nicht gefunden");
    }

    rotaryEncoder.begin();
}

void loop() {
    pumpTimer.update();

    rotaryEncoder.update();
    const int encoderDelta = rotaryEncoder.getStepDelta();
    if (encoderDelta != 0) {
        Serial.print("Encoder delta: ");
        Serial.println(encoderDelta);

        Serial.print("Encoder position: ");
        rotaryEncoderPosition = rotaryEncoder.getPosition();
        Serial.println(rotaryEncoderPosition);

        oledDisplay.updateScrollOffset(encoderDelta);
    }

    if (rotaryEncoder.wasButtonPressed()) {
        Serial.println("Encoder button pressed");
    }


    const unsigned long now = millis();
    const bool isWaterEmpty = floatSwitch.isClosed();

    if (isWaterEmpty && pumpTimer.isActive()) {
        Serial.println("Wasser leer. Stoppe Pumpe.");
        pumpTimer.stop();
    }

    if (now - lastIntervalCheckMs >= INTERVAL_MS) {
        Serial.println("-------------------------------");

        Serial.print("Wasserstand: ");
        Serial.println(isWaterEmpty ? "leer" : "voll");

        if (!pumpTimer.isActive() && !isWaterEmpty) {
            Serial.println("Pumpe startet fuer 1 Sekunde");
            pumpTimer.startFor(PUMP_DURATION_MS);
        }

        if (bmpSensor.isAvailable()) {
            bmpSensor.update();

            bmpTemperatureC = bmpSensor.getTemperatureC();
            pressureHpa = bmpSensor.getPressureHpa();

            Serial.print("Temperatur BMP280: ");
            Serial.print(bmpTemperatureC);
            Serial.println(" °C");

            Serial.print("Luftdruck BMP280: ");
            Serial.print(pressureHpa);
            Serial.println(" hPa");
        }

        am2302Sensor.update();

        if (am2302Sensor.hasValidReading()) {
            airTemperatureC = am2302Sensor.getTemperatureC();
            humidityPercent = am2302Sensor.getHumidityPercent();

            Serial.print("Temperatur AM2302: ");
            Serial.print(airTemperatureC);
            Serial.println(" °C");

            Serial.print("Luftfeuchtigkeit AM2302: ");
            Serial.print(humidityPercent);
            Serial.println(" %");
        } else {
            Serial.println("Noch keine gueltige AM2302-Messung");
        }

        Serial.print("AM2302 Fehler: ");
        Serial.println(am2302Sensor.getErrorCount());

        waterTempSensor.update();

        if (waterTempSensor.hasValidReading()) {
            waterTemperatureC = waterTempSensor.getTemperatureC();

            Serial.print("Temperatur DS18B20: ");
            Serial.print(waterTemperatureC);
            Serial.println(" °C");
        } else {
            Serial.println("Noch keine gueltige DS18B20-Messung");
        }

        Serial.print("DS18B20 Fehler: ");
        Serial.println(waterTempSensor.getErrorCount());

        soilMoistureSensor.update();

        const int soilRaw = soilMoistureSensor.getRawValue();
        soilMoisturePercent = soilMoistureSensor.getMoisturePercent();

        Serial.print("Bodenfeuchte raw: ");
        Serial.println(soilRaw);

        Serial.print("Bodenfeuchte: ");
        Serial.print(soilMoisturePercent);
        Serial.println(" %");

        lastIntervalCheckMs = now;
    }

    oledDisplay.showStatus(
        isWaterEmpty,
        pumpTimer.isActive(),
        soilMoisturePercent,
        airTemperatureC,
        humidityPercent,
        waterTemperatureC,
        pressureHpa,
        rotaryEncoderPosition
    );
}