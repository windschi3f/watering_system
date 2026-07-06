#include "OledDisplay.h"

OledDisplay::OledDisplay(uint8_t address, int width, int height)
    : address(address), width(width), height(height), display(width, height, &Wire, -1) {
}

bool OledDisplay::begin() {
    available = display.begin(SSD1306_SWITCHCAPVCC, address);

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
    float pressureHpa
) {
    if (!available) {
        return;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.print("Wasser: ");
    display.println(waterEmpty ? "LEER" : "OK");

    display.setCursor(0, 8);
    display.print("Pumpe: ");
    display.println(pumpRunning ? "AN" : "AUS");

    display.setCursor(0, 20);
    display.print("Boden: ");
    display.print(soilMoisturePercent);
    display.println(" %");

    display.setCursor(0, 30);
    display.print("Luft: ");
    printFloatOrDash(airTemperatureC, 1);
    display.print("C ");
    printFloatOrDash(humidityPercent, 0);
    display.println("%");

    display.setCursor(0, 40);
    display.print("WasserT: ");
    printFloatOrDash(waterTemperatureC, 1);
    display.println("C");

    display.setCursor(0, 50);
    display.print("Druck: ");
    printFloatOrDash(pressureHpa, 0);
    display.println(" hPa");

    display.display();
}

void OledDisplay::printFloatOrDash(float value, uint8_t decimals) {
    if (isnan(value)) {
        display.print("-");
        return;
    }

    display.print(value, decimals);
}