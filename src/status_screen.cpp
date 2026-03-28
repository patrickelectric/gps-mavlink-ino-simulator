#include "status_screen.h"

StatusScreen::StatusScreen(Display& display) : _display(display) {}

void StatusScreen::drawCentered(const char* text, int y, uint8_t size, uint16_t color) {
    auto* gfx = _display.gfx();
    gfx->setTextSize(size);
    gfx->setTextColor(color);

    int16_t x1, y1;
    uint16_t w, h;
    gfx->getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
    gfx->setCursor((SCREEN_WIDTH - w) / 2, y);
    gfx->print(text);
}

void StatusScreen::drawHeader() {
    drawCentered("GPS MAVLink", 30, 2, RGB565_CYAN);
    drawCentered("Simulator", 55, 2, RGB565_CYAN);
}

void StatusScreen::showConnecting(const char* ssid) {
    _display.clearScreen();
    drawHeader();

    drawCentered("Connecting to", 100, 1, RGB565_WHITE);
    drawCentered(ssid, 120, 1, RGB565_YELLOW);
    drawCentered("...", 145, 2, RGB565_WHITE);
}

void StatusScreen::showConnected(const char* ssid, const char* ip) {
    _display.clearScreen();
    drawHeader();

    drawCentered("Connected to", 95, 1, RGB565_WHITE);
    drawCentered(ssid, 115, 1, RGB565_GREEN);

    drawCentered("Open browser at", 145, 1, RGB565_WHITE);
    drawCentered(ip, 170, 2, RGB565_GREEN);
}

void StatusScreen::showConnectionFailed(const char* ssid) {
    _display.clearScreen();
    drawHeader();

    drawCentered("Failed to connect", 100, 1, RGB565_RED);
    drawCentered(ssid, 120, 1, RGB565_YELLOW);
    drawCentered("Check credentials", 150, 1, RGB565_WHITE);
    drawCentered("and restart", 170, 1, RGB565_WHITE);
}

void StatusScreen::drawProgressBar(unsigned int percent) {
    auto* gfx = _display.gfx();
    constexpr int BAR_X = 30;
    constexpr int BAR_Y = 150;
    constexpr int BAR_W = SCREEN_WIDTH - 2 * BAR_X;
    constexpr int BAR_H = 20;
    constexpr int BAR_R = 6;

    // Background
    gfx->fillRoundRect(BAR_X, BAR_Y, BAR_W, BAR_H, BAR_R, RGB565_DARKGREY);

    // Fill
    int fill_w = (BAR_W - 4) * percent / 100;
    if (fill_w > 0) {
        gfx->fillRoundRect(BAR_X + 2, BAR_Y + 2, fill_w, BAR_H - 4, BAR_R - 2, RGB565_GREEN);
    }

    // Percentage text
    char buf[8];
    snprintf(buf, sizeof(buf), "%u%%", percent);
    // Clear the area below the bar for the text
    gfx->fillRect(0, BAR_Y + BAR_H + 5, SCREEN_WIDTH, 25, RGB565_BLACK);
    drawCentered(buf, BAR_Y + BAR_H + 8, 2, RGB565_WHITE);
}

void StatusScreen::showOtaStarted() {
    _display.clearScreen();
    drawCentered("OTA Update", 40, 2, RGB565_ORANGE);
    drawCentered("Starting...", 100, 2, RGB565_WHITE);
    drawProgressBar(0);
}

void StatusScreen::showOtaProgress(unsigned int percent) {
    static unsigned int last_drawn = 0;
    if (percent == 0) {
        last_drawn = 0;
    }
    if (percent == last_drawn && percent != 0) return;
    last_drawn = percent;

    auto* gfx = _display.gfx();
    gfx->fillRect(0, 85, SCREEN_WIDTH, 30, RGB565_BLACK);
    drawCentered("Flashing...", 90, 2, RGB565_WHITE);
    drawProgressBar(percent);
}

void StatusScreen::showOtaComplete() {
    _display.clearScreen();
    drawCentered("OTA Update", 40, 2, RGB565_ORANGE);
    drawCentered("Complete!", 100, 2, RGB565_GREEN);
    drawCentered("Rebooting...", 150, 2, RGB565_WHITE);
}

void StatusScreen::showOtaError(const char* error) {
    _display.clearScreen();
    drawCentered("OTA Update", 40, 2, RGB565_ORANGE);
    drawCentered("Error!", 100, 2, RGB565_RED);
    drawCentered(error, 140, 1, RGB565_YELLOW);
    drawCentered("Resuming...", 170, 1, RGB565_WHITE);
}
