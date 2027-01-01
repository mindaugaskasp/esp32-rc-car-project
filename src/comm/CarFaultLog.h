#pragma once

#include "comm/CarFaultLogic.h"

// Puts the faults of the car and the link, as the remote hears them, into the fault log.
// Transmitter-only.
class CarFaultLog {
public:
    // Call once per control tick, after telemetryLink.process().
    void update(unsigned long now);

private:
    void logReportFault(unsigned long now);
    void logLossFaultIfDue(unsigned long now);
    void logMismatchOnce();

    CarFaultMonitor _monitor;
    unsigned long _windowStartedAtMs = 0;
    uint32_t _countedDelivered = 0;
    uint32_t _countedUndelivered = 0;
    bool _isMismatchLogged = false;
};

extern CarFaultLog carFaultLog;
