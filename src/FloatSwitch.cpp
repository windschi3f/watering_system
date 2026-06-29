#include "FloatSwitch.h"

FloatSwitch::FloatSwitch(uint8_t pin)
    : pin(pin) {
}

void FloatSwitch::begin() {
    pinMode(pin, INPUT_PULLUP);
}

bool FloatSwitch::isClosed() const {
    return digitalRead(pin) == LOW;
}