#pragma once

#include <Arduino.h>

enum class WateringDecision {
    WaitingForDailyCheck,
    PumpRunning,
    WaterEmpty,
    SoilWetEnough,
    StartPump
};

class WateringController {
public:
    WateringController(
        unsigned long checkIntervalMs,
        uint8_t soilMoistureThresholdPercent
    );

    WateringDecision evaluate(
        bool waterEmpty,
        bool pumpRunning,
        uint8_t soilMoisturePercent,
        unsigned long now
    );

    static const char* toText(WateringDecision decision);

private:
    unsigned long checkIntervalMs;
    uint8_t soilMoistureThresholdPercent;

    unsigned long lastCheckMs = 0;
    bool firstCheckPending = true;

    bool isCheckDue(unsigned long now) const;
};