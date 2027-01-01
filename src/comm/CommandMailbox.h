#pragma once

#include <Arduino.h>
#include "comm/DataTypes.h"

// Hands commands from the ESP-NOW receive callback to loop(). The callback runs in
// the WiFi task, so post() only copies into a single pending slot inside a critical
// section — no allocation, no Serial, no blocking — and every decision is made later
// by the code that calls take().
//
// One slot, not a queue: only the newest command matters, and an older one arriving
// behind it would drive the car to a position the driver has already left.
class CommandMailbox {
public:
    struct Status {
        unsigned long lastCommandAtMs;
        bool everReceivedCommand;
        uint16_t lostCommandCount; // sequence-number gaps, counted on arrival
        uint32_t rejectedPacketCount; // wrong size or protocol version
        unsigned long lastRejectedAtMs;
    };

    // Starts the silence clock, so link loss is measured from here rather than from
    // the first command that may never arrive.
    void begin(unsigned long now);

    // WiFi-task context. Only a current-protocol command is accepted and counts as
    // proof of a live link; anything else is counted as rejected and dropped, or a
    // stream of undispatched packets would hold the ESC at its last speed forever.
    void post(const uint8_t* incomingData, int len);

    bool take(VehicleData& command);

    // True once, for a command that landed after watchdog-length silence. Covers the
    // race where the packet arrives before loop() has noticed the dropout, so
    // re-arming is never skipped.
    bool takeGapFlag();

    Status getStatus() const;

private:
    void noteCommandArrivedLocked(const VehicleData& command, unsigned long receivedAt);

    mutable portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;
    VehicleData _pending = {};
    bool _pendingAvailable = false;
    bool _gapPending = false;
    uint16_t _lastSequenceNumber = 0;
    Status _status = {};
};
