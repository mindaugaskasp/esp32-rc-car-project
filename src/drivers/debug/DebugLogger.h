#pragma once

#include <Arduino.h>

class DebugLogger {
public:
    void log(const char* message);
    void logf(const char* format, ...);
    // For a line repeated on a timer (a health summary): printed, and only the newest
    // one is kept across a reset, apart from the event log.
    void logStatusf(const char* format, ...);
    // Rate limit for a line that can repeat: true at most once per interval, keeping
    // the caller's own timestamp. Guard the log call with it.
    static bool isDue(unsigned long& lastLoggedAtMs, unsigned long minimumIntervalMs);
    void logJoystick(int joystickX, int joystickY);
    void logEsc(int speed);
    // Rate-limited to DEBUG_BATTERY_LOG_INTERVAL_MS; safe to call every loop tick.
    void logRemoteBatteryVoltage(float volts);
    // Unfiltered, one line per call; gated by DEBUG_RAW_STICKS_EVERY_TICK.
    void logRawSticks(int joystickX, int joystickY);
};

extern DebugLogger debugLogger;
