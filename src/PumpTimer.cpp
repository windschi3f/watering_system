#include "PumpTimer.h"

PumpTimer::PumpTimer(Pump& pump)
    : pump(pump) {
}

void PumpTimer::startFor(unsigned long durationMs) {
    this->durationMs = durationMs;
    this->startedAtMs = millis();
    this->active = true;

    pump.on();
}

void PumpTimer::stop() {
    pump.off();

    active = false;
    startedAtMs = 0;
    durationMs = 0;
}

void PumpTimer::update() {
    if (!active) {
        return;
    }

    const unsigned long now = millis();

    if (now - startedAtMs >= durationMs) {
        stop();
    }
}

bool PumpTimer::isActive() const {
    return active;
}