#pragma once

#include <stdint.h>
#include "config/UsageConfig.h"

// What the remote remembers of its use: how long it was on and how warm its chip was,
// in each session, and how long it has driven the car in all.

static constexpr uint32_t USAGE_SECONDS_PER_MINUTE = 60;
static constexpr unsigned long USAGE_MILLIS_PER_MINUTE = 60000;
static constexpr unsigned long USAGE_MILLIS_PER_SECOND = 1000;

struct Session {
    uint16_t minutes;
    uint8_t medianChipCelsius; // 0 = not measured
    uint8_t isScreenCleaned; // 1 once the screen has cleaned itself in it
};

// Raise with every change to the record below: one stored by another firmware is dropped.
static constexpr uint32_t USAGE_LAYOUT_VERSION = 1;

// Stored as it is. Newest first: sessions[0] is the running one.
struct Usage {
    Session sessions[USAGE_KEPT_COUNT]{};
    uint32_t drivenSeconds = 0;
    uint32_t layoutVersion = USAGE_LAYOUT_VERSION;
};
static_assert(sizeof(Usage) == USAGE_KEPT_COUNT * 4 + 8, "the stored record's size changed");

inline bool isSessionKept(const Usage& usage) {
    return usage.sessions[0].minutes > 0;
}

// The switch was turned on: the running session moves down and the oldest drops
// out. One that lasted less than a minute is forgotten, or every fumble with the switch
// would push out a real one.
inline Usage buildUsageAfterSwitchOn(const Usage& usage) {
    Usage next = usage;
    next.sessions[0] = Session{};
    if (!isSessionKept(usage)) return next;
    for (int index = 1; index < USAGE_KEPT_COUNT; index++) next.sessions[index] = usage.sessions[index - 1];
    return next;
}

// A restart does not end the running session, so it counts on from what was saved.
inline uint16_t computeRunningMinutes(uint16_t minutesAtBoot, unsigned long uptimeMs) {
    const unsigned long minutes = minutesAtBoot + uptimeMs / USAGE_MILLIS_PER_MINUTE;
    return minutes > UINT16_MAX ? UINT16_MAX : static_cast<uint16_t>(minutes);
}
