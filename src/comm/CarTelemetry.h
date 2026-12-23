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
    uint32_t echoTimestampMicros; // txTimestampMicros of the newest command
    uint32_t echoHeldMicros; // how long ago that command arrived
    unsigned long longestLoopMs; // slowest loop() pass since the last health line
};

void sendCarTelemetry(const CarLinkStatus& status);

// One summary line every HEALTH_LOG_INTERVAL_MS; safe to call every loop(). Returns
// true on the calls that logged, so the caller can start a new loop-time window.
bool logCarHealthIfDue(const CarLinkStatus& status);
