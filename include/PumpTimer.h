#pragma once

#include <Arduino.h>
#include "Pump.h"

class PumpTimer {
public:
    explicit PumpTimer(Pump& pump);

    void startFor(unsigned long durationMs);
    void stop();
    void update();

    bool isActive() const;

private:
    Pump& pump;

    bool active = false;
    unsigned long startedAtMs = 0;
    unsigned long durationMs = 0;
};