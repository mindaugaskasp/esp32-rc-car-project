#include "SessionLog.h"
#include "SessionLogLogic.h"
#include <Arduino.h>
#include <esp_system.h>

// Marks the retained block as ours rather than uninitialised RAM. RTC_NOINIT memory
// is deliberately not zeroed at boot, so a magic word is the only way to tell a
// previous session's log from whatever the SRAM powered up holding.
static constexpr uint32_t SESSION_LOG_MAGIC = 0x5243LU << 16 | 0x4C47LU;

RTC_NOINIT_ATTR static uint32_t retainedMagic;
RTC_NOINIT_ATTR static SessionLogIndex retainedIndex;
RTC_NOINIT_ATTR static char retainedLines[SESSION_LOG_LINE_COUNT][SESSION_LOG_LINE_LENGTH];

RTC_NOINIT_ATTR static char retainedStatusLine[SESSION_LOG_STATUS_LINE_LENGTH];

static bool retainedFromPreviousSession = false;

static void clearSessionLog() {
    retainedIndex = SessionLogIndex{0, 0};
    retainedStatusLine[0] = '\0';
    retainedMagic = SESSION_LOG_MAGIC;
}

void initSessionLog() {
    retainedFromPreviousSession =
        retainedMagic == SESSION_LOG_MAGIC && isValidSessionLogIndex(retainedIndex);
    if (!retainedFromPreviousSession) clearSessionLog();
}

void appendSessionLog(const char* line) {
    if (!line) return;
    strncpy(retainedLines[retainedIndex.nextSlot], line, SESSION_LOG_LINE_LENGTH - 1);
    retainedLines[retainedIndex.nextSlot][SESSION_LOG_LINE_LENGTH - 1] = '\0';
    retainedIndex = afterSessionLogAppend(retainedIndex);
}

void retainLatestStatusLine(const char* line) {
    if (!line) return;
    strncpy(retainedStatusLine, line, SESSION_LOG_STATUS_LINE_LENGTH - 1);
    retainedStatusLine[SESSION_LOG_STATUS_LINE_LENGTH - 1] = '\0';
}

static const char* resetReasonName() {
    switch (esp_reset_reason()) {
        case ESP_RST_POWERON: return "power-on (RTC memory cleared)";
        case ESP_RST_EXT: return "external reset";
        case ESP_RST_SW: return "software restart";
        case ESP_RST_PANIC: return "PANIC / exception";
        case ESP_RST_INT_WDT: return "interrupt watchdog";
        case ESP_RST_TASK_WDT: return "task watchdog";
        case ESP_RST_WDT: return "other watchdog";
        case ESP_RST_BROWNOUT: return "BROWNOUT";
        case ESP_RST_DEEPSLEEP: return "deep sleep wake";
        default: return "unknown";
    }
}

void dumpRetainedSessionLog() {
    Serial.printf("[SESSIONLOG] Reset reason: %s\n", resetReasonName());
    if (retainedFromPreviousSession && retainedStatusLine[0] != '\0') {
        retainedStatusLine[SESSION_LOG_STATUS_LINE_LENGTH - 1] = '\0';
        Serial.printf("[SESSIONLOG] Last status: %s\n", retainedStatusLine);
    }
    if (!retainedFromPreviousSession || retainedIndex.lineCount == 0) {
        Serial.println("[SESSIONLOG] No retained lines from a previous session.");
        clearSessionLog();
        return;
    }

    Serial.printf("[SESSIONLOG] ---- %u retained lines, oldest first ----\n",
                  static_cast<unsigned>(retainedIndex.lineCount));
    for (uint16_t age = 0; age < retainedIndex.lineCount; age++) {
        Serial.println(retainedLines[sessionLogSlotForAge(retainedIndex, age)]);
    }
    Serial.println("[SESSIONLOG] ---- end of retained log ----");
    clearSessionLog();
}
