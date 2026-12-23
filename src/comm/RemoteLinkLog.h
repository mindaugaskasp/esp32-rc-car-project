#pragma once

#include <stdint.h>
#include "comm/TelemetryLink.h"
#include "drivers/debug/LoopGapMonitor.h"

// The remote's written record of the link: an event line whenever the car is lost,
// found again or has restarted, and a pair of health lines every
// HEALTH_LOG_INTERVAL_MS — one for this board's side, one for what the car reports.
// Transmitter-only; the car's counterpart is comm/CarTelemetry.
class RemoteLinkLog {
public:
    // Call once per control tick, after telemetryLink.process().
    void update(unsigned long now);

private:
    void logLinkTransitions(unsigned long now);
    void logCarRestart();
    void logProtocolMismatch();
    void logHealthIfDue();
    void logOwnHealth(const TelemetryLink::ReportWindow& reports, uint32_t deliveredIncrease,
                      uint32_t undeliveredIncrease);
    void logCarHealth(const TelemetryLink::ReportWindow& reports);
    void warnOnHeavyLoss(int lossPercent);

    LoopGapMonitor _tickGaps;
    bool _linkUp = false;
    unsigned long _linkChangedAtMs = 0;
    bool _carUptimeKnown = false;
    uint16_t _carUptimeSeconds = 0;
    bool _heavyLossLogged = false;

    unsigned long _healthLoggedAtMs = 0;
    unsigned long _mismatchLoggedAtMs = 0;
    uint32_t _loggedDeliveredCount = 0;
    uint32_t _loggedUndeliveredCount = 0;
    uint32_t _loggedLostReportCount = 0;
};

extern RemoteLinkLog remoteLinkLog;
