#pragma once

#include <Arduino_GFX_Library.h>

constexpr int SCREEN_WIDTH = 240;
constexpr int SCREEN_HEIGHT = 240;

class Display {
public:
    static Display& instance();

    void begin();
    void setBacklight(bool on);
    void clearScreen(uint16_t color = RGB565_BLACK);

    Arduino_GC9A01* gfx() { return _gfx; }

private:
    Display() = default;
    Display(const Display&) = delete;
    Display& operator=(const Display&) = delete;

    Arduino_ESP32SPI* _bus = nullptr;
    Arduino_GC9A01* _gfx = nullptr;
};
