#pragma once

#include <stdint.h>
#include "comm/LinkModeLogic.h"

// The receiver's outbound half: a periodic report of how the car and its side of the
// link are doing. It is sent on a timer (TELEMETRY_INTERVAL_MS), not once per command,
// so replies do not compete with commands for the channel.

struct CarLinkStatus {
    LinkPhyMode reportedLinkMode;
    bool isArmed;
    uint16_t failsafeTripCount;
    uint16_t lostCommandCount;
    uint32_t echoTimestampMs; // txTimestampMs of the newest command
    uint16_t echoHeldMs; // how long ago that command arrived
};

void sendCarTelemetry(const CarLinkStatus& status);

// One summary line every HEALTH_LOG_INTERVAL_MS; safe to call every loop().
void logCarHealthIfDue(const CarLinkStatus& status, unsigned long longestLoopMs);
