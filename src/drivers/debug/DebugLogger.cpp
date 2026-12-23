#include "DebugLogger.h"
#include "comm/FirmwareVersion.h"
#include "config/DebugConfig.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/debug/SessionLog.h"
#include <stdarg.h>

DebugLogger debugLogger;

static constexpr size_t LOG_LINE_BUFFER_BYTES = 192;
static constexpr size_t TIMESTAMP_PREFIX_BYTES = 16;

enum class LogLine : uint8_t { Event, OwnHealthStatus, PeerHealthStatus, StreamSample };

static LogLine statusLineKind(StatusLineSlot slot) {
    return slot == StatusLineSlot::PeerHealth ? LogLine::PeerHealthStatus : LogLine::OwnHealthStatus;
}

static void logSerial(LogLine kind, const char* format, va_list arguments) {
    char message[LOG_LINE_BUFFER_BYTES];
    vsnprintf(message, sizeof(message), format, arguments);
    char timestamped[LOG_LINE_BUFFER_BYTES + TIMESTAMP_PREFIX_BYTES];
    snprintf(timestamped, sizeof(timestamped), "[%lu] %s", millis(), message);
    Serial.println(timestamped);
    if (kind == LogLine::Event) appendSessionLog(timestamped);
    if (kind == LogLine::OwnHealthStatus) retainLatestStatusLine(StatusLineSlot::OwnHealth, timestamped);
    if (kind == LogLine::PeerHealthStatus) retainLatestStatusLine(StatusLineSlot::PeerHealth, timestamped);
}

void DebugLogger::log(const char* message) {
    logf("%s", message);
}

void DebugLogger::logf(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    logSerial(LogLine::Event, format, arguments);
    va_end(arguments);
}

void DebugLogger::logStatusf(StatusLineSlot slot, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    logSerial(statusLineKind(slot), format, arguments);
    va_end(arguments);
}

void DebugLogger::logSamplef(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    logSerial(LogLine::StreamSample, format, arguments);
    va_end(arguments);
}

void DebugLogger::logBoot(const char* boardName) {
    char versionText[FIRMWARE_VERSION_TEXT_SIZE];
    formatFirmwareVersion(builtFirmwareVersion(), versionText, sizeof(versionText));
    logf("[BOOT] %s %s starting after %s", boardName, versionText, resetReasonName(currentResetReason()));
}

bool DebugLogger::isDue(unsigned long& lastLoggedAtMs, unsigned long minimumIntervalMs) {
    const unsigned long now = millis();
    if (lastLoggedAtMs != 0 && now - lastLoggedAtMs < minimumIntervalMs) return false;
    lastLoggedAtMs = now;
    return true;
}

void DebugLogger::logJoystick(int joystickX, int joystickY) {
    if (!DEBUG_JOYSTICK_TO_SERIAL) return;
    static unsigned long lastLoggedAtMs = 0;
    if (!isDue(lastLoggedAtMs, DEBUG_LOG_MIN_INTERVAL_MS)) return;
    logSamplef("[JOY]: X=%d Y=%d", joystickX, joystickY);
}

void DebugLogger::logEsc(int speed) {
    if (!DEBUG_ESC_TO_SERIAL) return;
    logSamplef("[ESC]: %d", speed);
}

void DebugLogger::logRemoteBatteryVoltage(float volts) {
    if (!DEBUG_BATTERY_TO_SERIAL) return;
    static unsigned long lastLoggedAtMs = 0;
    if (!isDue(lastLoggedAtMs, DEBUG_BATTERY_LOG_INTERVAL_MS)) return;
    logSamplef("[BATT]: remote=%.2fV", volts);
}

void DebugLogger::logRawSticks(int joystickX, int joystickY) {
    if (!DEBUG_RAW_STICKS_EVERY_TICK) return;
    logSamplef("[RAW] X=%d Y=%d", joystickX, joystickY);
}
