#pragma once

#include <Arduino.h>

class DebugLogger {
public:
    void log(const char* message);
    void logf(const char* format, ...);
    void logJoystick(int joystickX, int joystickY);
    void logEsc(int speed);
    void logHallRpm(int rpm);
    // Rate-limited to DEBUG_BATTERY_LOG_INTERVAL_MS; safe to call every loop tick.
    void logRemoteBatteryVoltage(float volts);
    // Unfiltered, one line per call; gated by DEBUG_RAW_STICKS_EVERY_TICK.
    void logRawSticks(int joystickX, int joystickY);
};

extern DebugLogger debugLogger;
