#pragma once
#include <Arduino.h>
#include "comm/CarTelemetry.h"
#include "comm/CommandMailbox.h"
#include "comm/DataTypes.h"
#include "comm/FirmwareUpdateRequestLogic.h"
#include "comm/LinkModeLogic.h"
#include "comm/ReceiverLinkRecovery.h"
#include "drivers/debug/LoopGapMonitor.h"

// Turns arriving commands into servo and ESC output, and holds them at neutral when
// the transmitter goes quiet. The callback-side handoff is CommandMailbox; finding
// the transmitter again once it is lost is ReceiverLinkRecovery; what the car reports
// back is CarTelemetry.
class VehicleCommandReceiver {
public:
    // Each registers the ESP-NOW receive callback. The first follows a channel
    // advertisement heard on the discovery channel; the second goes straight back to
    // the channel in use before an unplanned reset; the third looks for the
    // transmitter on both the channel last served and the discovery channel.
    void beginAfterAdvertisement(uint8_t advertisedChannel);
    void beginOnRetainedChannel(uint8_t retainedChannel);
    void beginSearchingFromLastChannel(uint8_t lastChannel);

    // Sleeps until a packet arrives, for at most one scheduler tick, so loop() handles
    // a command the moment it lands without spinning a core in between.
    void waitForPacketOrTick();
    void update(); // call every loop(): dispatches commands, runs the watchdog, reports

    bool isLinkAlive() const;
    // True while packets of the wrong size or protocol version keep arriving from the
    // transmitter: the two boards were not flashed from the same source.
    bool hasProtocolMismatch() const;

    // True once the remote has held its request for a wireless firmware update.
    bool isFirmwareUpdateRequested() const { return _firmwareUpdateRequested; }

    // ESP-NOW callback entry point. Public only because the C callback API can't
    // reach a private member — not part of the intended call surface.
    void handleReceive(const uint8_t* mac, const uint8_t* incomingData, int len);

private:
    void listenForCommands(unsigned long now);
    void dispatch(const VehicleData& command);
    void consumePendingCommand();
    void applyControlOutputs(const VehicleData& command);
    void applyPacketLossFailsafe(const CommandMailbox::Status& status, unsigned long sinceLastCommandMs);
    CarLinkStatus buildLinkStatus(LinkPhyMode reportedLinkMode) const;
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

    uint32_t _echoTimestampMicros = 0;
    uint32_t _echoReceivedAtMicros = 0;
    unsigned long _lastTelemetryAtMs = 0;

    uint32_t _loggedRejectedPacketCount = 0;
    unsigned long _mismatchLoggedAtMs = 0;
    LoopGapMonitor _loopGaps;
    TaskHandle_t _loopTask = nullptr;
};

extern VehicleCommandReceiver vehicleCommandReceiver;
