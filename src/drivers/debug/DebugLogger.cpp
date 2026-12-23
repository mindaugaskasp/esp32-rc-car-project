#include "DebugLogger.h"
#include "config/DebugConfig.h"
#include "drivers/debug/SessionLog.h"
#include <stdarg.h>

DebugLogger debugLogger;

static constexpr size_t LOG_LINE_BUFFER_BYTES = 192;
static constexpr size_t TIMESTAMP_PREFIX_BYTES = 16;

// An event is worth finding after the next reset; a stream sample is not. Stream
// lines (stick readings, ESC output) arrive tens of times a second and would push
// every event out of the 40-line retained ring within a second (see SessionLog.h).
enum class LogLine : uint8_t { Event, Status, StreamSample };

static void logSerial(const char* message, LogLine kind = LogLine::Event) {
    unsigned long timestamp = millis();
    char timestamped[LOG_LINE_BUFFER_BYTES + TIMESTAMP_PREFIX_BYTES];
    snprintf(timestamped, sizeof(timestamped), "[%lu] %s", timestamp, message);
    Serial.println(timestamped);
    if (kind == LogLine::Event) appendSessionLog(timestamped);
    if (kind == LogLine::Status) retainLatestStatusLine(timestamped);
}

void DebugLogger::log(const char* message) {
    logSerial(message);
}

void DebugLogger::logf(const char* format, ...) {
    char buffer[LOG_LINE_BUFFER_BYTES];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    log(buffer);
}

void DebugLogger::logStatusf(const char* format, ...) {
    char buffer[LOG_LINE_BUFFER_BYTES];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    logSerial(buffer, LogLine::Status);
}

bool DebugLogger::isDue(unsigned long& lastLoggedAtMs, unsigned long minimumIntervalMs) {
    const unsigned long now = millis();
    if (lastLoggedAtMs != 0 && now - lastLoggedAtMs < minimumIntervalMs) return false;
    lastLoggedAtMs = now;
    return true;
}

void DebugLogger::logJoystick(int joystickX, int joystickY) {
    if (!DEBUG_JOYSTICK_TO_SERIAL) {
        return;
    }
#if DEBUG_LOG_MIN_INTERVAL_MS > 0
    static unsigned long lastLogTime = 0;
    unsigned long now = millis();
    if (now - lastLogTime < DEBUG_LOG_MIN_INTERVAL_MS) {
        return;
    }
    lastLogTime = now;
#endif
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "[JOY]: X=%d Y=%d", joystickX, joystickY);
    logSerial(buffer, LogLine::StreamSample);
}

void DebugLogger::logEsc(int speed) {
    if (!DEBUG_ESC_TO_SERIAL) {
        return;
    }
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "[ESC]: %d", speed);
    logSerial(buffer, LogLine::StreamSample);
}

void DebugLogger::logRemoteBatteryVoltage(float volts) {
    if (!DEBUG_BATTERY_TO_SERIAL) {
        return;
    }
    static unsigned long lastLogTime = 0;
    unsigned long now = millis();
    if (lastLogTime != 0 && now - lastLogTime < DEBUG_BATTERY_LOG_INTERVAL_MS) {
        return;
    }
    lastLogTime = now;
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "[BATT]: remote=%.2fV", volts);
    logSerial(buffer, LogLine::StreamSample);
}

void DebugLogger::logRawSticks(int joystickX, int joystickY) {
    if (!DEBUG_RAW_STICKS_EVERY_TICK) {
        return;
    }
    char buffer[48];
    snprintf(buffer, sizeof(buffer), "[RAW] X=%d Y=%d", joystickX, joystickY);
    logSerial(buffer, LogLine::StreamSample);
}
