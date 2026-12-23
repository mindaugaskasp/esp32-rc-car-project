#pragma once
#include <Arduino.h>
#include "comm/DataTypes.h"

// Owns the transmitter's inbound TelemetryData stream: callback-safe receipt, the
// protocol-version check, and the RTT accumulators shared by the Dashboard's
// link-quality indicator and WiFi Ping mode.
class TelemetryLink {
public:
    // Registers the ESP-NOW receive callback. Call once after initEspNow().
    void begin();

    // Takes the pending report, if any. Called once per tick by the main loop, so
    // every mode reads the same cache. Returns true when one arrived since the last call.
    bool process();
    // True during a tick whose process() call took a new report.
    bool hasFreshReport() const { return _freshReport; }
    // Reports the car sent that never arrived, counted from gaps in their sequence.
    uint32_t getLostReportCount() const;

    TelemetryData getLatest() const { return _latest; }
    int getLatencyMs() const { return _latestLatencyMs; }
    uint32_t getReceivedCount() const { return _receivedCount; }

    // The receiver's applied PHY (LinkPhyMode) from the most recent telemetry. Read
    // straight from the callback-updated field so the link-mode negotiator sees every
    // report, whether or not process() has taken it yet.
    uint8_t getRemoteLinkModeRaw() const;

    // True while packets of the wrong size or protocol version keep arriving from the
    // car: the two boards were not flashed from the same source.
    bool hasProtocolMismatch() const;

    // One summary line every HEALTH_LOG_INTERVAL_MS, plus a rate-limited warning
    // while the protocol mismatches; safe to call every tick.
    void logHealthIfDue();

    struct RttDrainResult {
        uint32_t sampleCount;
        long sumMs;
        int minMs;
        int maxMs;
        int lastRtt;
    };
    // Snapshots and resets the RTT accumulators. Safe to call from any mode —
    // whichever mode last drained them gets exactly the samples since then,
    // so multiple replies arriving between two loop() ticks are never lost
    // the way a single "latest RTT" read would lose them.
    RttDrainResult drainRttStats();

    // ESP-NOW callback entry point. Public only because the C callback API
    // can't reach a private member — not part of the intended call surface.
    void handleReceive(const uint8_t* mac, const uint8_t* incomingData, int len);

private:
    static constexpr int RTT_ACCUM_MIN_RESET = 1000000;
    static constexpr int RTT_ACCUM_MAX_RESET = -1;

    void noteReportArrivedLocked(const TelemetryData& report, int roundTripMs);

    mutable portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;
    TelemetryData _pending = {};
    volatile bool _pendingAvailable = false;
    volatile uint32_t _receivedCount = 0;
    volatile uint8_t _remoteLinkModeRaw = 0; // receiver's applied PHY from the last report

    volatile uint32_t _rttSampleCount = 0;
    volatile long _rttSumMs = 0;
    volatile int _rttMinMs = RTT_ACCUM_MIN_RESET;
    volatile int _rttMaxMs = RTT_ACCUM_MAX_RESET;
    volatile int _latestLatencyMs = -1;

    uint32_t _lostReportCount = 0;
    uint16_t _lastSequenceNumber = 0;
    bool _freshReport = false;

    uint32_t _rejectedPacketCount = 0;
    unsigned long _lastRejectedAtMs = 0;

    TelemetryData _latest = {};
    unsigned long _healthLoggedAtMs = 0;
    unsigned long _mismatchLoggedAtMs = 0;
};

extern TelemetryLink telemetryLink;
