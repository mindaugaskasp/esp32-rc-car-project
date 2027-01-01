#pragma once

#include <stdint.h>

// Ring-buffer arithmetic for the retained session log. Pure and header-only so the
// wrap-around and the oldest-first ordering are unit-tested — a mistake here shows
// up as silently reordered evidence, which is worse than no log at all.

// Retained in RTC memory, which is small and shared, so the budget is deliberate:
// 40 lines x 96 chars is under 4KB and holds several seconds of the busiest logging
// this firmware does.
static constexpr uint16_t SESSION_LOG_LINE_COUNT = 40;
static constexpr uint16_t SESSION_LOG_LINE_LENGTH = 96;
// Room for a whole health line (comm/CarTelemetry.cpp, comm/RemoteLinkLog.cpp).
static constexpr uint16_t SESSION_LOG_STATUS_LINE_LENGTH = 200;

// A status line is repeated on a timer, so only the newest of each kind is kept.
enum class StatusLineSlot : uint8_t { OwnHealth, PeerHealth };
static constexpr uint8_t SESSION_LOG_STATUS_SLOT_COUNT = 2;

struct SessionLogIndex {
    uint16_t nextSlot;   // where the next line is written
    uint16_t lineCount;  // lines held, saturating at SESSION_LOG_LINE_COUNT
};

inline SessionLogIndex buildIndexAfterAppend(const SessionLogIndex& index) {
    const uint16_t nextSlot = static_cast<uint16_t>((index.nextSlot + 1) % SESSION_LOG_LINE_COUNT);
    const uint16_t lineCount = index.lineCount < SESSION_LOG_LINE_COUNT
        ? static_cast<uint16_t>(index.lineCount + 1) : SESSION_LOG_LINE_COUNT;
    return SessionLogIndex{nextSlot, lineCount};
}

// Slot holding the n-th oldest retained line. Once the ring has wrapped the oldest
// line sits just after the write cursor, not at slot zero.
inline uint16_t getSessionLogSlotForAge(const SessionLogIndex& index, uint16_t ageFromOldest) {
    if (index.lineCount < SESSION_LOG_LINE_COUNT) return ageFromOldest;
    return static_cast<uint16_t>((index.nextSlot + ageFromOldest) % SESSION_LOG_LINE_COUNT);
}

inline bool isValidSessionLogIndex(const SessionLogIndex& index) {
    return index.nextSlot < SESSION_LOG_LINE_COUNT && index.lineCount <= SESSION_LOG_LINE_COUNT;
}
