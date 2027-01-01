#include "U8g2ScreenDriver.h"
#include "config/ScreenDriverConfig.h"
#include "drivers/debug/DebugLogger.h"
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// Applies SCREEN_FONT_SCALE_OFFSET to the requested tier, clamped to the
// available range, so a single config value shifts the whole UI's text size.
static ScreenFont getScaledFontTier(ScreenFont requested) {
    constexpr int lowestTier = static_cast<int>(ScreenFont::Tiny);
    constexpr int highestTier = static_cast<int>(ScreenFont::Large);
    int tier = static_cast<int>(requested) + SCREEN_FONT_SCALE_OFFSET;
    if (tier < lowestTier) tier = lowestTier;
    if (tier > highestTier) tier = highestTier;
    return static_cast<ScreenFont>(tier);
}

static const uint8_t* getU8g2Font(ScreenFont fontChoice) {
    switch (getScaledFontTier(fontChoice)) {
        case ScreenFont::Tiny: return u8g2_font_4x6_tf;
        case ScreenFont::Small: return u8g2_font_5x7_tf;
        case ScreenFont::Medium: return u8g2_font_6x10_tf;
        case ScreenFont::Large: return u8g2_font_8x13_tf;
    }
    return u8g2_font_5x7_tf;
}

U8g2ScreenDriver::U8g2ScreenDriver(U8G2& display) : _display(display) {}

void U8g2ScreenDriver::setI2CAddress(uint8_t sevenBitAddress) {
    _display.setI2CAddress(static_cast<uint8_t>(sevenBitAddress * 2));  // U8g2 wants the 8-bit form
}

void U8g2ScreenDriver::init() {
    _display.begin();
    _display.setContrast(SCREEN_CONTRAST);
    Wire.setTimeOut(SCREEN_I2C_TIMEOUT_MS);
}

void U8g2ScreenDriver::clear() {
    _display.clearBuffer();
}

void U8g2ScreenDriver::queueFrame() {
    _isFrameQueued = true;
}

bool U8g2ScreenDriver::isReadyForFrame() const {
    return _nextBandTileRow == NO_BAND_PENDING && millis() - _lastFrameStartedAtMs >= SCREEN_MIN_FRAME_INTERVAL_MS;
}

// A whole frame takes longer to transfer than one control tick, so a queued frame
// goes out one band per call. If a mode redraws meanwhile, the remaining bands carry
// the newer picture and that redraw's own queued frame follows, so the mix lasts a
// few ticks at most.
void U8g2ScreenDriver::sendQueuedFrameIfDue() {
    if (_isBusStalled) return;
    if (_nextBandTileRow == NO_BAND_PENDING) {
        if (!_isFrameQueued || !isReadyForFrame()) return;
        _isFrameQueued = false;
        _nextBandTileRow = 0;
        _lastFrameStartedAtMs = millis();
    }
    sendBand(static_cast<uint8_t>(_nextBandTileRow));
    _nextBandTileRow += SCREEN_BAND_TILE_ROWS;
    if (_nextBandTileRow < _display.getBufferTileHeight()) return;
    _nextBandTileRow = NO_BAND_PENDING;
}

void U8g2ScreenDriver::sendBand(uint8_t tileRow) {
    const unsigned long bandStartedAtMs = millis();
    _display.updateDisplayArea(0, tileRow, _display.getBufferTileWidth(), SCREEN_BAND_TILE_ROWS);
    if (millis() - bandStartedAtMs < SCREEN_BAND_STALL_MS) return;
    _isBusStalled = true;
    debugLogger.log("[SCREEN] panel bus stalled - _display off until restart");
}

void U8g2ScreenDriver::sendFrameNow() {
    _isFrameQueued = false;
    _lastFrameStartedAtMs = millis();
    _nextBandTileRow = NO_BAND_PENDING;
    for (uint8_t tileRow = 0; tileRow < _display.getBufferTileHeight() && !_isBusStalled; tileRow += SCREEN_BAND_TILE_ROWS) {
        sendBand(tileRow);
    }
}

// The same commands on all three controllers.
static constexpr uint8_t COMMAND_NORMAL_DISPLAY = 0xA6;
static constexpr uint8_t COMMAND_INVERTED_DISPLAY = 0xA7;

void U8g2ScreenDriver::setInverted(bool isInverted) {
    if (_isBusStalled || isInverted == _isInverted) return;
    _isInverted = isInverted;
    _display.setContrast(isInverted ? SCREEN_INVERTED_CONTRAST : SCREEN_CONTRAST);
    _display.sendF("c", isInverted ? COMMAND_INVERTED_DISPLAY : COMMAND_NORMAL_DISPLAY);
}

void U8g2ScreenDriver::turnOff() {
    if (!_isBusStalled) _display.setPowerSave(1);
}

void U8g2ScreenDriver::setFont(ScreenFont fontChoice) {
    _display.setFont(getU8g2Font(fontChoice));
}

void U8g2ScreenDriver::drawText(int x, int y, const char* content) {
    if (content) _display.drawStr(x, y, content);
}

// Draws text normally if it fits within the _display width; otherwise scrolls
// it left (marquee): 1 s pause at start, then 1 px per 50 ms.
void U8g2ScreenDriver::drawScrollingText(int y, const char* content) {
    if (!content || !*content) return;
    const int w = static_cast<int>(_display.getStrWidth(content));
    if (w <= W - 1) {
        _display.drawStr(0, y, content);
        return;
    }
    const unsigned long stepMs = 50UL;
    const int pauseSteps = 20; // 1 s pause before scrolling
    const int gapPixels = 20; // silent gap between loops
    const int scrollSteps = w - (W - 1) + gapPixels;
    const int totalSteps = pauseSteps + scrollSteps;
    const int phase = static_cast<int>((millis() / stepMs) % static_cast<unsigned long>(totalSteps));
    const int x = (phase < pauseSteps) ? 0 : -(phase - pauseSteps);
    _display.drawStr(x, y, content);
}

int U8g2ScreenDriver::getTextWidth(const char* content) {
    return content ? static_cast<int>(_display.getStrWidth(content)) : 0;
}

void U8g2ScreenDriver::drawHorizontalLine(int x, int y, int w) {
    _display.drawHLine(x, y, w);
}

void U8g2ScreenDriver::drawVerticalLine(int x, int y, int h) {
    _display.drawVLine(x, y, h);
}

void U8g2ScreenDriver::drawLine(int startX, int startY, int endX, int endY) {
    _display.drawLine(startX, startY, endX, endY);
}

void U8g2ScreenDriver::drawBox(int x, int y, int w, int h) {
    _display.drawBox(x, y, w, h);
}

void U8g2ScreenDriver::drawFrame(int x, int y, int w, int h) {
    _display.drawFrame(x, y, w, h);
}
