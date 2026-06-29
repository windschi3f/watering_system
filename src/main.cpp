#include <Arduino.h>
#include "Pump.h"
#include "PumpTimer.h"

constexpr uint8_t PUMP_PIN = 4;

constexpr unsigned long PUMP_DURATION_MS = 1000;
constexpr unsigned long PUMP_INTERVAL_MS = 6000;

Pump pump(PUMP_PIN);
PumpTimer pumpTimer(pump);

unsigned long lastPumpStartMs = 0;

void setup() {
    Serial.begin(115200);
    delay(3000);

    Serial.println();
    Serial.println("PumpTimer test started");

    pump.begin();
}

void loop() {
    pumpTimer.update();

    const unsigned long now = millis();

    if (!pumpTimer.isActive() && now - lastPumpStartMs >= PUMP_INTERVAL_MS) {
        Serial.println("Pumpe startet fuer 1 Sekunde");

        pumpTimer.startFor(PUMP_DURATION_MS);
        lastPumpStartMs = now;
    }
}