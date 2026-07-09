#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class OledDisplay {
public:
    explicit OledDisplay(uint8_t address, int width, int height);

    bool begin();

    bool isAvailable() const;

    void showStatus(
        bool waterEmpty,
        const char* wateringStatusText,
        int soilMoisturePercent,
        float am2302TemperatureC,
        float bmpTemperatureC,
        float humidityPercent,
        float waterTemperatureC,
        float pressureHpa,
        int rotaryEncoderPosition
    );  

    void updateScrollOffset(int scrollOffset);

    void showBootPlant(uint8_t progress, const char* message, const char* resetReason);

private:
    static constexpr int TEXT_HEIGHT = 8;
    static constexpr int LINE_HEIGHT = 10;
    static constexpr int YELLOW_AREA_HEIGHT = 16;
    static constexpr int SCROLL_START_Y = YELLOW_AREA_HEIGHT;

    uint8_t address;
    int width;
    int height;
    int scrollY = 0;
    int currentScrollableLineCount = 0;
    String bootLog;

    Adafruit_SSD1306 display;

    bool available = false;

    void printFloatOrDash(float value, uint8_t decimals);

    bool setNextScrollableCursor(int& line);
    void clampScrollY();

    void appendBootMessage(const char* message);
};