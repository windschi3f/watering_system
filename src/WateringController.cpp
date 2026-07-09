#include "WateringController.h"

WateringController::WateringController(
    unsigned long checkIntervalMs,
    uint8_t soilMoistureThresholdPercent
)
    : checkIntervalMs(checkIntervalMs),
      soilMoistureThresholdPercent(soilMoistureThresholdPercent) {
}

WateringDecision WateringController::evaluate(
    bool waterEmpty,
    bool pumpRunning,
    uint8_t soilMoisturePercent,
    unsigned long now
) {
    if (pumpRunning) {
        return WateringDecision::PumpRunning;
    }

    if (!isCheckDue(now)) {
        return WateringDecision::WaitingForDailyCheck;
    }

    lastCheckMs = now;
    firstCheckPending = false;

    if (waterEmpty) {
        return WateringDecision::WaterEmpty;
    }

    if (soilMoisturePercent >= soilMoistureThresholdPercent) {
        return WateringDecision::SoilWetEnough;
    }

    return WateringDecision::StartPump;
}

bool WateringController::isCheckDue(unsigned long now) const {
    if (firstCheckPending) {
        return true;
    }

    return now - lastCheckMs >= checkIntervalMs;
}

const char* WateringController::toText(WateringDecision decision) {
    switch (decision) {
        case WateringDecision::WaitingForDailyCheck:
            return "Waiting";
        case WateringDecision::PumpRunning:
            return "Pump running";
        case WateringDecision::WaterEmpty:
            return "Water empty";
        case WateringDecision::SoilWetEnough:
            return "Soil wet";
        case WateringDecision::StartPump:
            return "Start pump";
        default:
            return "Unknown";
    }
}