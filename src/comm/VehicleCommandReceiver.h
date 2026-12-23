#pragma once
#include <Arduino.h>
#include "comm/CarTelemetry.h"
#include "comm/CommandMailbox.h"
#include "comm/DataTypes.h"
#include "comm/FirmwareUpdateRequestLogic.h"
#include "comm/LinkModeLogic.h"
#include "comm/ReceiverLinkRecovery.h"

// Turns arriving commands into servo and ESC output, and holds them at neutral when
// the transmitter goes quiet. The callback-side handoff is CommandMailbox; finding
// the transmitter again once it is lost is ReceiverLinkRecovery; what the car reports
// back is CarTelemetry.
class VehicleCommandReceiver {
public:
    void begin(); // registers the ESP-NOW receive callback
    void update(); // call every loop(): dispatches commands, runs the watchdog, reports

    bool isLinkAlive() const;
    // True while packets of the wrong size or protocol version keep arriving from the
    // transmitter: the two boards were not flashed from the same source.
    bool hasProtocolMismatch() const;

    // True once the remote has held its request for a wireless firmware update.
    bool firmwareUpdateRequested() const { return _firmwareUpdateRequested; }

    // ESP-NOW callback entry point. Public only because the C callback API can't
    // reach a private member — not part of the intended call surface.
    void handleReceive(const uint8_t* mac, const uint8_t* incomingData, int len);

private:
    void dispatch(const VehicleData& command);
    void consumePendingCommand();
    void applyControlOutputs(const VehicleData& command);
    void applyPacketLossFailsafe(unsigned long now);
    CarLinkStatus linkStatus(LinkPhyMode reportedLinkMode, unsigned long now) const;
    void sendTelemetry(LinkPhyMode reportedLinkMode, unsigned long now);
    void logProtocolMismatch();

    CommandMailbox _mailbox;
    ReceiverLinkRecovery _recovery;

    int _armingCount = 0; // failsafe arming counter (see comm/ArmingLogic.h)
    // Which dropout the failsafe has already acted on, identified by the arrival
    // time it followed. Comparing against that fires it once per dropout without a
    // flag the callback would have to clear.
    unsigned long _failsafeAppliedAfter = 0;
    uint16_t _failsafeTripCount = 0;
    FirmwareUpdateRequestRun _updateRequestRun = {};
    bool _firmwareUpdateRequested = false;

    uint32_t _echoTimestampMs = 0;
    unsigned long _echoReceivedAtMs = 0;
    unsigned long _lastTelemetryAtMs = 0;

    uint32_t _loggedRejectedPacketCount = 0;
    unsigned long _mismatchLoggedAtMs = 0;
    unsigned long _lastUpdateAtMs = 0;
    unsigned long _longestLoopMs = 0;
};

extern VehicleCommandReceiver vehicleCommandReceiver;
