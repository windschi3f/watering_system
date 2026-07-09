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
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("Bewasserung");

    display.setCursor(0, 16);
    display.println("OLED OK");

    display.display();

    return true;
}

bool OledDisplay::isAvailable() const {
    return available;
}

void OledDisplay::showStatus(
    bool waterEmpty,
    bool pumpRunning,
    int soilMoisturePercent,
    float airTemperatureC,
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

    // Fester Header
    display.setCursor(0, 0);
    display.print("Wasser: ");
    display.println(waterEmpty ? "LEER" : "OK");

    display.setCursor(0, 8);
    display.print("Pumpe: ");
    display.println(pumpRunning ? "AN" : "AUS");

    // Scrollbarer Bereich
    int line = 0;

    if (setNextScrollableCursor(line)) {
        display.print("Boden: ");
        display.print(soilMoisturePercent);
        display.println(" %");
    }

    if (setNextScrollableCursor(line)) {
        display.print("Luft: ");
        printFloatOrDash(airTemperatureC, 1);
        display.print("C ");
        printFloatOrDash(humidityPercent, 0);
        display.println("%");
    }

    if (setNextScrollableCursor(line)) {
        display.print("WasserT: ");
        printFloatOrDash(waterTemperatureC, 1);
        display.println("C");
    }

    if (setNextScrollableCursor(line)) {
        display.print("Druck: ");
        printFloatOrDash(pressureHpa, 0);
        display.println(" hPa");
    }

    if (setNextScrollableCursor(line)) {
        display.print("Encoder: ");
        display.println(rotaryEncoderPosition);
    }

    if (setNextScrollableCursor(line)) {
        display.print("ScrollY: ");
        display.println(scrollY);
    }

    currentScrollableLineCount = line;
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

bool OledDisplay::setNextScrollableCursor(int& line) {
    const int y = SCROLL_START_Y + line * LINE_HEIGHT - scrollY;

    line++;

    if (y < SCROLL_START_Y) {
        return false;
    }

    if (y > height - LINE_HEIGHT) {
        return false;
    }

    display.setCursor(0, y);
    return true;
}

void OledDisplay::clampScrollY() {
    const int scrollAreaHeight = height - HEADER_HEIGHT;
    const int contentHeight = currentScrollableLineCount * LINE_HEIGHT;
    const int maxScrollY = max(0, contentHeight - scrollAreaHeight);

    if (scrollY < 0) {
        scrollY = 0;
    } else if (scrollY > maxScrollY) {
        scrollY = maxScrollY;
    }
}