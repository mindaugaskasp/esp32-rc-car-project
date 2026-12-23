#pragma once

#include <Arduino.h>
#include "comm/DataTypes.h"
#include "config/WifiConfig.h"

// Hands packets from the ESP-NOW receive callback to loop(). The callback runs in
// ISR context, so post() only copies into a single pending slot inside a critical
// section — no allocation, no Serial, no blocking — and every decision is made later
// by the code that calls take().
//
// One slot, not a queue: only the newest command matters, and an older one arriving
// behind it would drive the car to a position the driver has already left.
class CommandMailbox {
public:
    struct Packet {
        uint8_t mac[MAC_ADDRESS_LENGTH];
        uint8_t data[sizeof(VehicleData)];
        int len;
    };

    // Starts the silence clock, so link loss is measured from here rather than from
    // the first command that may never arrive.
    void begin(unsigned long now);

    // ISR context.
    void post(const uint8_t* mac, const uint8_t* incomingData, int len);

    bool take(Packet& packet);

    // True once, for a command that landed after watchdog-length silence. Covers the
    // race where the packet arrives before loop() has noticed the dropout, so
    // re-arming is never skipped.
    bool takeGapFlag();

    unsigned long lastCommandAtMs() const;

    // Distinguishes "never heard the transmitter" from "link up": lastCommandAtMs()
    // is seeded in begin() and so cannot tell them apart on its own.
    bool everReceivedCommand() const;

private:
    void noteCommandArrivedLocked(unsigned long receivedAt);

    mutable portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;
    Packet _pending = {};
    volatile bool _pendingAvailable = false;
    unsigned long _lastCommandAt = 0;
    volatile bool _gapPending = false;
    volatile bool _everReceived = false;
};
