#pragma once

#include <Arduino.h>

class FloatSwitch {
public:
    explicit FloatSwitch(uint8_t pin);

    void begin();

    bool isClosed() const;

private:
    uint8_t pin;
};