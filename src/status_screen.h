#pragma once

#include "display.h"

class StatusScreen {
public:
    explicit StatusScreen(Display& display);

    void showConnecting(const char* ssid);
    void showConnected(const char* ssid, const char* ip);
    void showConnectionFailed(const char* ssid);

    void showOtaStarted();
    void showOtaProgress(unsigned int percent);
    void showOtaComplete();
    void showOtaError(const char* error);

private:
    void drawCentered(const char* text, int y, uint8_t size, uint16_t color);
    void drawHeader();
    void drawProgressBar(unsigned int percent);

    Display& _display;
};
