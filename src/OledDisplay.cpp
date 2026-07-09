#include "OledDisplay.h"

#include <Wire.h>

OledDisplay::OledDisplay(uint8_t address, int width, int height)
    : address(address),
      width(width),
      height(height),
      display(width, height, &Wire, -1) {
}

bool OledDisplay::begin() {
    available = display.begin(SSD1306_SWITCHCAPVCC, address);

    scrollY = 0;

    if (!available) {
        return false;
    }

    display.clearDisplay();
    display.display();

    return true;
}

bool OledDisplay::isAvailable() const {
    return available;
}

void OledDisplay::showStatus(
    bool waterEmpty,
    const char* wateringStatusText,
    int soilMoisturePercent,
    float am2302TemperatureC,
    float bmpTemperatureC,
    float humidityPercent,
    float waterTemperatureC,
    float pressureHpa,
    int rotaryEncoderPosition
) {
    if (!available) {
        return;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false);

    // Fester Header
    display.setCursor(0, 0);
    display.print("Wasser: ");
    display.println(waterEmpty ? "LEER" : "OK");
    
    display.setCursor(0, 8);
    display.print("Status: ");
    display.println(wateringStatusText);

    // Scrollbarer Bereich
    int scrollableLineCount = 0;

    if (setNextScrollableCursor(scrollableLineCount)) {
        display.print("Boden: ");
        display.print(soilMoisturePercent);
        display.println(" %");
    }

    if (setNextScrollableCursor(scrollableLineCount)) {
        display.print("Luft: ");
        printFloatOrDash(am2302TemperatureC, 1);
        display.print("C, ");
        printFloatOrDash(bmpTemperatureC, 1);
        display.println("C");
    }

    if (setNextScrollableCursor(scrollableLineCount)) {
        display.print("Feuchte: ");
        printFloatOrDash(humidityPercent, 0);
        display.println(" %");
    }

    if (setNextScrollableCursor(scrollableLineCount)) {
        display.print("WasserT: ");
        printFloatOrDash(waterTemperatureC, 1);
        display.println("C");
    }

    if (setNextScrollableCursor(scrollableLineCount)) {
        display.print("Druck: ");
        printFloatOrDash(pressureHpa, 0);
        display.println(" hPa");
    }

    if (setNextScrollableCursor(scrollableLineCount)) {
        display.print("Encoder: ");
        display.println(rotaryEncoderPosition);
    }

    if (setNextScrollableCursor(scrollableLineCount)) {
        display.print("ScrollY: ");
        display.println(scrollY);
    }

    currentScrollableLineCount = scrollableLineCount;
    clampScrollY();

    display.display();
}

void OledDisplay::printFloatOrDash(float value, uint8_t decimals) {
    if (isnan(value)) {
        display.print("-");
        return;
    }

    display.print(value, decimals);
}

void OledDisplay::updateScrollOffset(int scrollOffset) {
    scrollY += scrollOffset * LINE_HEIGHT;
    clampScrollY();
}

void OledDisplay::showBootPlant(uint8_t progress, const char* message, const char* resetReason) {
    if (!available) {
        return;
    }

    progress = constrain(progress, 0, 100);

    if (progress <= 5) {
        bootLog = "";
    }

    appendBootMessage(message);

    constexpr int HEADER_MESSAGE_Y = 0;
    constexpr int HEADER_RESET_Y = 8;

    constexpr int LOG_X = 0;
    constexpr int LOG_START_Y = 16;

    constexpr int BASE_Y = 54;
    constexpr int MAX_PLANT_HEIGHT = 32;
    constexpr int STEM_X = 88;

    const int plantHeight = map(progress, 0, 100, 0, MAX_PLANT_HEIGHT);
    const int stemTopY = BASE_Y - plantHeight;

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false);

    // Gelber Bereich: aktueller Status
    display.setCursor(0, HEADER_MESSAGE_Y);
    display.print(message);

    display.setCursor(0, HEADER_RESET_Y);
    display.print("R:");
    display.print(resetReason);

    // Blauer Bereich: gesammelte Boot-Messages
    display.setCursor(LOG_X, LOG_START_Y);
    display.print(bootLog);

    // Pflanze rechts im blauen Bereich
    display.drawLine(STEM_X - 30, BASE_Y, STEM_X + 30, BASE_Y, SSD1306_WHITE);

    if (plantHeight > 0) {
        display.drawLine(STEM_X, BASE_Y, STEM_X, stemTopY, SSD1306_WHITE);
    }

    if (progress >= 35) {
        const int leafY = BASE_Y - plantHeight / 2;
        display.drawLine(STEM_X, leafY, STEM_X - 10, leafY - 6, SSD1306_WHITE);
        display.drawLine(STEM_X - 10, leafY - 6, STEM_X - 4, leafY - 7, SSD1306_WHITE);
    }

    if (progress >= 65) {
        const int leafY = BASE_Y - (plantHeight * 2 / 3);
        display.drawLine(STEM_X, leafY, STEM_X + 10, leafY - 6, SSD1306_WHITE);
        display.drawLine(STEM_X + 10, leafY - 6, STEM_X + 4, leafY - 7, SSD1306_WHITE);
    }

    if (progress >= 100) {
        display.fillCircle(STEM_X, stemTopY, 3, SSD1306_WHITE);
        display.drawCircle(STEM_X, stemTopY, 6, SSD1306_WHITE);
    }

    display.display();
    delay(100);
}

bool OledDisplay::setNextScrollableCursor(int& line) {
    const int y = OledDisplay::SCROLL_START_Y + line * OledDisplay::LINE_HEIGHT - scrollY;

    line++;

    if (y < OledDisplay::SCROLL_START_Y) {
        return false;
    }

    if (y > height - OledDisplay::TEXT_HEIGHT) {
        return false;
    }

    display.setCursor(0, y);
    return true;
}

void OledDisplay::clampScrollY() {
    const int scrollAreaHeight = height - OledDisplay::YELLOW_AREA_HEIGHT;

    const int contentHeight = currentScrollableLineCount == 0
        ? 0
        : (currentScrollableLineCount - 1) * OledDisplay::LINE_HEIGHT + OledDisplay::TEXT_HEIGHT;

    const int maxScrollY = max(0, contentHeight - scrollAreaHeight);

    if (scrollY < 0) {
        scrollY = 0;
    } else if (scrollY > maxScrollY) {
        scrollY = maxScrollY;
    }
}

void OledDisplay::appendBootMessage(const char* message) {
    if (message == nullptr || message[0] == '\0') {
        return;
    }

    if (bootLog.length() > 0) {
        bootLog += '\n';
    }

    bootLog += message;
}