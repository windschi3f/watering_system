#include "Pump.h"

Pump::Pump(uint8_t pin)
    : pin(pin) {
}

void Pump::begin() {
    pinMode(pin, OUTPUT);
    off();
}

void Pump::on() {
    digitalWrite(pin, HIGH);
    running = true;
}

void Pump::off() {
    digitalWrite(pin, LOW);
    running = false;
}

bool Pump::isRunning() const {
    return running;
}