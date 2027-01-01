#pragma once

#include <Arduino.h>
#include "drivers/debug/SessionLogLogic.h"

class DebugLogger {
public:
    // An event: printed and kept in the retained session log.
    void log(const char* message);
    void logf(const char* format, ...);
    // For a line repeated on a timer (a health summary): printed, and only the newest
    // one of its slot is kept across a reset, apart from the event log.
    void logStatusf(StatusLineSlot slot, const char* format, ...);
    // For a line that arrives in a stream (a stick reading, a button edge): printed
    // only, because a few seconds of it would push every event out of the retained log.
    void logSamplef(const char* format, ...);
    // Opens the boot's record with the reason for the reset that started it.
    void logBoot(const char* boardName, const char* versionText);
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
