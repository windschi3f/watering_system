#pragma once

#include <Arduino.h>

class RotaryEncoder {
public:
    RotaryEncoder(uint8_t clkPin, uint8_t dtPin, uint8_t buttonPin);

    void begin();

    void update();

    int getStepDelta();

    long getPosition() const;

    bool isButtonPressed() const;

    bool wasButtonPressed();

private:
    uint8_t clkPin;
    uint8_t dtPin;
    uint8_t buttonPin;

    uint8_t lastState = 0;

    int transitionAccumulator = 0;
    int stepDelta = 0;

    long position = 0;

    bool lastButtonState = HIGH;
    bool currentButtonState = HIGH;
    bool buttonPressedEvent = false;

    unsigned long lastButtonChangeMs = 0;

    static constexpr unsigned long BUTTON_DEBOUNCE_MS = 50;
    static constexpr int TRANSITIONS_PER_STEP = 2;

    uint8_t readEncoderState() const;
};