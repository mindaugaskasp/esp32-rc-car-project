#pragma once

#include <stdint.h>

// Font sizes available on all display implementations.
enum class ScreenFont : uint8_t { Tiny, Small, Medium, Large };
// U8g2 mapping (shared by all OLED protocol drivers):
//   Tiny   -> u8g2_font_4x6_tf
//   Small  -> u8g2_font_5x7_tf
//   Medium -> u8g2_font_6x10_tf
//   Large  -> u8g2_font_8x13_tf

// Pure primitive drawing surface. No layout logic lives here —
// each screen/view object is responsible for its own rendering.
class ScreenDriver {
public:
    virtual ~ScreenDriver() = default;

    // Hardware init (called once from Screen::begin).
    virtual void init() = 0;

    // Buffer control. A full frame takes longer to send than one control tick, so a
    // screen drawn from loop() only queues its frame; the loop calls
    // sendQueuedFrameIfDue() after each tick's command has gone out, and each call
    // sends one band of the frame.
    virtual void clear() = 0;
    virtual void queueFrame() = 0;
    virtual void sendQueuedFrameIfDue() = 0;
    // True when a frame queued now goes out on this tick, in one piece. A screen that
    // changes all the time draws only then: drawing into a frame that is half sent would
    // show two moments at once.
    virtual bool isReadyForFrame() const = 0;
    // For code that blocks (setup, countdowns) and so never reaches the loop's send.
    virtual void sendFrameNow() = 0;
    // Light and dark pixels change places, also for frames sent later.
    virtual void setInverted(bool isInverted) = 0;
    // Dark until init() runs again.
    virtual void turnOff() = 0;

    // Text — set font before calling getTextWidth() for accurate measurement.
    virtual void setFont(ScreenFont fontChoice) = 0;
    virtual void drawText(int x, int y, const char* content) = 0;
    virtual void drawScrollingText(int y, const char* content) = 0; // marquee if too wide
    virtual int getTextWidth(const char* content) = 0;

    // Graphics primitives.
    virtual void drawHorizontalLine(int x, int y, int w) = 0;
    virtual void drawVerticalLine(int x, int y, int h) = 0;
    virtual void drawLine(int startX, int startY, int endX, int endY) = 0;
    virtual void drawBox(int x, int y, int w, int h) = 0;
    virtual void drawFrame(int x, int y, int w, int h) = 0;

    static constexpr int W = 128;
    static constexpr int H = 64;
};

ScreenDriver* getScreenDriver();
