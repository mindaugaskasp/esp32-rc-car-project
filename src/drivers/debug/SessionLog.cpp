#include "SessionLog.h"
#include <Arduino.h>

// Marks the retained block as ours rather than uninitialised RAM. RTC_NOINIT memory
// is deliberately not zeroed at boot, so a magic word is the only way to tell a
// previous session's log from whatever the SRAM powered up holding.
static constexpr uint32_t SESSION_LOG_MAGIC = 0x5243LU << 16 | 0x4C48LU;

RTC_NOINIT_ATTR static uint32_t retainedMagic;
RTC_NOINIT_ATTR static SessionLogIndex retainedIndex;
RTC_NOINIT_ATTR static char retainedLines[SESSION_LOG_LINE_COUNT][SESSION_LOG_LINE_LENGTH];
RTC_NOINIT_ATTR static char retainedStatusLines[SESSION_LOG_STATUS_SLOT_COUNT][SESSION_LOG_STATUS_LINE_LENGTH];

static void clearSessionLog() {
    retainedIndex = SessionLogIndex{0, 0};
    for (uint8_t slot = 0; slot < SESSION_LOG_STATUS_SLOT_COUNT; slot++) retainedStatusLines[slot][0] = '\0';
    retainedMagic = SESSION_LOG_MAGIC;
}

void initSessionLog() {
    if (retainedMagic == SESSION_LOG_MAGIC && isValidSessionLogIndex(retainedIndex)) return;
    clearSessionLog();
}

void appendSessionLog(const char* line) {
    if (!line) return;
    strncpy(retainedLines[retainedIndex.nextSlot], line, SESSION_LOG_LINE_LENGTH - 1);
    retainedLines[retainedIndex.nextSlot][SESSION_LOG_LINE_LENGTH - 1] = '\0';
    retainedIndex = afterSessionLogAppend(retainedIndex);
}

void retainLatestStatusLine(StatusLineSlot slot, const char* line) {
    if (!line) return;
    char* retained = retainedStatusLines[static_cast<uint8_t>(slot)];
    strncpy(retained, line, SESSION_LOG_STATUS_LINE_LENGTH - 1);
    retained[SESSION_LOG_STATUS_LINE_LENGTH - 1] = '\0';
}

static void dumpRetainedStatusLines() {
    for (uint8_t slot = 0; slot < SESSION_LOG_STATUS_SLOT_COUNT; slot++) {
        retainedStatusLines[slot][SESSION_LOG_STATUS_LINE_LENGTH - 1] = '\0';
        if (retainedStatusLines[slot][0] == '\0') continue;
        Serial.printf("[SESSIONLOG] Last status: %s\n", retainedStatusLines[slot]);
    }
}

void dumpRetainedSessionLog() {
    dumpRetainedStatusLines();
    if (retainedIndex.lineCount == 0) {
        Serial.println("[SESSIONLOG] No retained lines.");
        return;
    }

    Serial.printf("[SESSIONLOG] ---- %u retained lines, oldest first ----\n",
                  static_cast<unsigned>(retainedIndex.lineCount));
    for (uint16_t age = 0; age < retainedIndex.lineCount; age++) {
        Serial.println(retainedLines[sessionLogSlotForAge(retainedIndex, age)]);
    }
    Serial.println("[SESSIONLOG] ---- end of retained log ----");
}
