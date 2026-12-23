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
    void sendFrameNow() override;
    void font(ScreenFont fontChoice) override;
    void text(int x, int y, const char* content) override;
    void scrollText(int y, const char* content) override;
    int textW(const char* content) override;
    void hline(int x, int y, int w) override;
    void vline(int x, int y, int h) override;
    void box(int x, int y, int w, int h) override;
    void frame(int x, int y, int w, int h) override;

private:
    void sendBand(uint8_t tileRow);

    U8G2& display;
    static constexpr int NO_BAND_PENDING = -1;
    bool frameQueued = false;
    bool busStalled = false;
    int nextBandTileRow = NO_BAND_PENDING;
    unsigned long lastFrameSentAtMs = 0;
};
