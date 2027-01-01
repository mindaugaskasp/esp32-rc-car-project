#pragma once

#include "drivers/display/ScreenDriver.h"

class U8G2;

// Shared implementation of every drawing primitive on top of a U8G2 display
// object. Protocol subclasses (SH1106, SSD1306) only construct the matching
// U8G2 instance and hand it to this base.
class U8g2ScreenDriver : public ScreenDriver {
public:
    explicit U8g2ScreenDriver(U8G2& display);
    // Override the panel's I2C address (7-bit) before init() — modules ship at
    // 0x3C or 0x3D. No effect once init() has run.
    void setI2CAddress(uint8_t sevenBitAddress);
    void init() override;
    void clear() override;
    void queueFrame() override;
    void sendQueuedFrameIfDue() override;
    bool isReadyForFrame() const override;
    void sendFrameNow() override;
    void setInverted(bool isInverted) override;
    void turnOff() override;
    void setFont(ScreenFont fontChoice) override;
    void drawText(int x, int y, const char* content) override;
    void drawScrollingText(int y, const char* content) override;
    int getTextWidth(const char* content) override;
    void drawHorizontalLine(int x, int y, int w) override;
    void drawVerticalLine(int x, int y, int h) override;
    void drawLine(int startX, int startY, int endX, int endY) override;
    void drawBox(int x, int y, int w, int h) override;
    void drawFrame(int x, int y, int w, int h) override;

private:
    void sendBand(uint8_t tileRow);

    U8G2& _display;
    static constexpr int NO_BAND_PENDING = -1;
    bool _isFrameQueued = false;
    bool _isBusStalled = false;
    bool _isInverted = false;
    int _nextBandTileRow = NO_BAND_PENDING;
    unsigned long _lastFrameStartedAtMs = 0;
};
