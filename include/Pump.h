#pragma once

#include <Arduino.h>

class Pump {
public:
    explicit Pump(uint8_t pin);

    void begin();

    void on();
    void off();

    bool isRunning() const;

private:
    uint8_t pin;
    bool running = false;
};