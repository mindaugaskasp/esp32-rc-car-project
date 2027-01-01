#pragma once

#include <stdint.h>

// The faults the remote keeps, newest first. Pure and header-only, so the bookkeeping is
// unit-tested.

enum class Fault : uint8_t { None, RemoteRestarted, CarRestarted, CarLostPower, CarSignalGap, LinkLost, BadChannel, NotCompatible };

static constexpr int FAULT_KEPT_COUNT = 12;

struct FaultRecord {
    Fault fault;
    uint8_t detail; // reset reason, seconds or percent, depending on the fault
    uint8_t times; // how often in the same session
    uint16_t session;
    uint16_t minutesAfterStart; // of the last time
};

// Raise with every change to the two records or to the numbers of Fault: a history stored
// by another firmware is dropped.
static constexpr uint8_t FAULT_LAYOUT_VERSION = 1;

// Stored as it is.
struct FaultHistory {
    uint16_t session;
    uint8_t count;
    uint8_t layoutVersion;
    FaultRecord records[FAULT_KEPT_COUNT];
};
static_assert(sizeof(FaultHistory) == 4 + FAULT_KEPT_COUNT * 8, "the stored history's size changed");

inline uint8_t computeCappedDetail(unsigned long value) {
    return value > UINT8_MAX ? UINT8_MAX : static_cast<uint8_t>(value);
}

static constexpr int FAULT_NOT_FOUND = -1;

inline int findFaultOfThisSession(const FaultHistory& history, Fault fault) {
    for (int index = 0; index < history.count; index++) {
        if (history.records[index].fault == fault && history.records[index].session == history.session) return index;
    }
    return FAULT_NOT_FOUND;
}

// The same fault again in the same session only counts up and moves to the front, so a bad
// minute cannot push everything else out.
inline void addFault(FaultHistory& history, Fault fault, uint8_t detail, uint16_t minutesAfterStart) {
    const int known = findFaultOfThisSession(history, fault);
    const uint8_t timesBefore = known == FAULT_NOT_FOUND ? 0 : history.records[known].times;
    int freed = known;
    if (known == FAULT_NOT_FOUND) {
        if (history.count < FAULT_KEPT_COUNT) history.count++;
        freed = history.count - 1;
    }
    for (int index = freed; index > 0; index--) history.records[index] = history.records[index - 1];
    history.records[0] = FaultRecord{fault, detail, computeCappedDetail(timesBefore + 1UL), history.session, minutesAfterStart};
}

inline uint16_t getSessionsAgo(const FaultHistory& history, const FaultRecord& record) {
    return static_cast<uint16_t>(history.session - record.session);
}
