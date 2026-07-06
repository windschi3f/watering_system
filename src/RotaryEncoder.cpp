#include "RotaryEncoder.h"

RotaryEncoder::RotaryEncoder(uint8_t clkPin, uint8_t dtPin, uint8_t buttonPin)
    : clkPin(clkPin), dtPin(dtPin), buttonPin(buttonPin) {
}

void RotaryEncoder::begin() {
    pinMode(clkPin, INPUT_PULLUP);
    pinMode(dtPin, INPUT_PULLUP);
    pinMode(buttonPin, INPUT_PULLUP);

    lastState = readEncoderState();

    lastButtonState = digitalRead(buttonPin);
    currentButtonState = lastButtonState;
}

void RotaryEncoder::update() {
    const uint8_t currentState = readEncoderState();

    if (currentState != lastState) {
        /*
        * Example:
        *
        * lastState    = 0b01
        * currentState = 0b11
        *
        * lastState << 2:
        * 0b01 << 2 = 0b0100
        *
        * transition:
        * 0b0100 | 0b0011 = 0b0111
        *
        * The transition value contains both states:
        * upper two bits = previous state
        * lower two bits = current state
        *
        * So 0b0111 means:
        * 0b01 -> 0b11 
        *
        * This transition can be used to determine the rotation direction.
        * 
        *     00
        *  ↗      ↘
        * 10       01
        *  ↖      ↙
        *     11
        */
        const uint8_t transition = (lastState << 2) | currentState;

        switch (transition) {
            case 0b0001:
            case 0b0111:
            case 0b1110:
            case 0b1000:
                transitionAccumulator++;
                break;

            case 0b0010:
            case 0b1011:
            case 0b1101:
            case 0b0100:
                transitionAccumulator--;
                break;

            default:
                break;
        }

        lastState = currentState;

        if (transitionAccumulator >= TRANSITIONS_PER_STEP) {
            transitionAccumulator = 0;
            position++;
            stepDelta++;
        } else if (transitionAccumulator <= -TRANSITIONS_PER_STEP) {
            transitionAccumulator = 0;
            position--;
            stepDelta--;
        }
    }

    const bool rawButtonState = digitalRead(buttonPin);
    const unsigned long now = millis();

    if (rawButtonState != lastButtonState) {
        lastButtonChangeMs = now;
        lastButtonState = rawButtonState;
    }

    if (now - lastButtonChangeMs >= BUTTON_DEBOUNCE_MS) {
        if (rawButtonState != currentButtonState) {
            currentButtonState = rawButtonState;

            if (currentButtonState == LOW) {
                buttonPressedEvent = true;
            }
        }
    }
}

// Returns the number of steps since the last call and resets the counter. (0, 1, 2, -2, ...)
int RotaryEncoder::getStepDelta() {
    const int delta = stepDelta;
    stepDelta = 0;
    return delta;
}

long RotaryEncoder::getPosition() const {
    return position;
}

// Returns true if the button is currently pressed (LOW), false otherwise.
bool RotaryEncoder::isButtonPressed() const {
    return currentButtonState == LOW;
}

// Returns true if the button was pressed since the last call, false otherwise.
bool RotaryEncoder::wasButtonPressed() {
    const bool event = buttonPressedEvent;
    buttonPressedEvent = false;
    return event;
}

uint8_t RotaryEncoder::readEncoderState() const {
    const uint8_t clkState = digitalRead(clkPin);
    const uint8_t dtState = digitalRead(dtPin);

    return (clkState << 1) | dtState;
}