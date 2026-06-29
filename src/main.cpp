#include <Arduino.h>
#include "Pump.h"
#include "PumpTimer.h"
#include "FloatSwitch.h"

constexpr uint8_t PUMP_PIN = 4;
constexpr uint8_t FLOAT_SWITCH_PIN = 3;

constexpr unsigned long PUMP_DURATION_MS = 1000;
constexpr unsigned long INTERVAL_MS = 6000;

Pump pump(PUMP_PIN);
PumpTimer pumpTimer(pump);
FloatSwitch floatSwitch(FLOAT_SWITCH_PIN);

unsigned long lastIntervalCheckMs = 0;

void setup() {
    Serial.begin(115200);
    delay(3000);

    Serial.println();
    Serial.println("PumpTimer test started");

    pump.begin();
    floatSwitch.begin();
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

        lastIntervalCheckMs = now;
    }
}