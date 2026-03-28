#include "display.h"

namespace {
    constexpr int PIN_DC = 2;
    constexpr int PIN_CS = 10;
    constexpr int PIN_SCK = 6;
    constexpr int PIN_MOSI = 7;
    constexpr int PIN_BACKLIGHT = 3;
}

Display& Display::instance() {
    static Display display;
    return display;
}

void Display::begin() {
    _bus = new Arduino_ESP32SPI(PIN_DC, PIN_CS, PIN_SCK, PIN_MOSI, GFX_NOT_DEFINED);
    _gfx = new Arduino_GC9A01(_bus);

    _gfx->begin();
    _gfx->invertDisplay(1);

    setBacklight(true);
    clearScreen();
}

void Display::setBacklight(bool on) {
    pinMode(PIN_BACKLIGHT, OUTPUT);
    digitalWrite(PIN_BACKLIGHT, on ? HIGH : LOW);
}

void Display::clearScreen(uint16_t color) {
    _gfx->fillScreen(color);
}
