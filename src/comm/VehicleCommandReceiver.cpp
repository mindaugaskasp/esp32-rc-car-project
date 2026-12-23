#include "VehicleCommandReceiver.h"
#include "comm/ArmingLogic.h"
#include "comm/ChannelScanner.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/esc/EscDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/servo/ServoDriver.h"
#include <esp_now.h>

VehicleCommandReceiver vehicleCommandReceiver;

static constexpr unsigned long LONGEST_REPORTABLE_HOLD_MS = UINT16_MAX;

static void onVehicleDataReceiveTrampoline(const uint8_t* mac, const uint8_t* incomingData, int len) {
    vehicleCommandReceiver.handleReceive(mac, incomingData, len);
}

void VehicleCommandReceiver::begin() {
    _recovery.begin(getSelectedChannel());
    _mailbox.begin(millis());
    esp_now_register_recv_cb(onVehicleDataReceiveTrampoline);
}

void VehicleCommandReceiver::handleReceive(const uint8_t* mac, const uint8_t* incomingData,
                                           int len) {
    if (_recovery.stashAdvertisement(mac, incomingData, len)) return;

    // Safety: only the paired transmitter may command the vehicle. Dropping any other
    // sender here means stray ESP-NOW traffic can never drive the ESC or servo, and it
    // never refreshes the packet-loss timer — so an absent transmitter leaves the
    // watchdog to hold the ESC at neutral.
    if (memcmp(mac, TRANSMITTER_MAC, MAC_ADDRESS_LENGTH) != 0) return;

    _mailbox.post(incomingData, len);
}

bool VehicleCommandReceiver::isLinkAlive() const {
    const CommandMailbox::Status status = _mailbox.status();
    return status.everReceivedCommand
        && (millis() - status.lastCommandAtMs) <= COMMAND_LOSS_TIMEOUT_MS;
}

bool VehicleCommandReceiver::hasProtocolMismatch() const {
    const CommandMailbox::Status status = _mailbox.status();
    return status.rejectedPacketCount > 0
        && (millis() - status.lastRejectedAtMs) <= PROTOCOL_MISMATCH_HOLD_MS;
}

void VehicleCommandReceiver::signalLinkEstablished() {
    if (_linkTwitchDone) return;
    _linkTwitchDone = true;
    twitchServo();
}

// Failsafe arming (see comm/ArmingLogic.h): the ESC is held at neutral until a
// short run of near-neutral throttle commands has arrived, re-armed from zero after
// every packet-loss timeout. A stray in-range packet can't spin the motor, and a
// link that drops at full throttle can't slam back to it on reconnect — the stick
// must return home first. Steering stays live throughout; only propulsion is gated.
void VehicleCommandReceiver::applyControlOutputs(const VehicleData& command) {
    setServoAngle(command.servoPosition);

    _armingCount = nextArmingCount(_armingCount, command.escSpeed);
    if (isArmed(_armingCount)) {
        updateEscSpeed(command.escSpeed);
    } else {
        setEscNeutral();
    }
}

CarLinkStatus VehicleCommandReceiver::linkStatus(LinkPhyMode reportedLinkMode,
                                                 unsigned long now) const {
    unsigned long heldMs = now - _echoReceivedAtMs;
    if (heldMs > LONGEST_REPORTABLE_HOLD_MS) heldMs = LONGEST_REPORTABLE_HOLD_MS;
    return CarLinkStatus{reportedLinkMode, isArmed(_armingCount), _failsafeTripCount,
                         _mailbox.status().lostCommandCount, _echoTimestampMs,
                         static_cast<uint16_t>(heldMs)};
}

void VehicleCommandReceiver::sendTelemetry(LinkPhyMode reportedLinkMode, unsigned long now) {
    sendCarTelemetry(linkStatus(reportedLinkMode, now));
    _lastTelemetryAtMs = now;
}

void VehicleCommandReceiver::dispatch(const VehicleData& command) {
    setServoCalibration(ServoCalibration{command.servoTrimMicros, command.servoLeftTravelMicros,
                                         command.servoRightTravelMicros,
                                         command.servoDirectionReversed != 0});
    signalLinkEstablished();
    applyControlOutputs(command);
    _echoTimestampMs = command.txTimestampMs;
    _echoReceivedAtMs = millis();

    // Link-mode handshake: the command carries the transmitter's desired PHY. To adopt
    // it, report the new mode FIRST, while both boards are still on the shared PHY, and
    // only then switch — so the transmitter hears "I'm on the new PHY" before either
    // board leaves the current one. See comm/LinkModeLogic.h.
    const LinkPhyMode transmitterDesired = linkModeFromWire(command.linkMode);
    if (!rxShouldAdopt(transmitterDesired, _recovery.appliedMode())) return;

    sendTelemetry(transmitterDesired, _echoReceivedAtMs);
    applyLinkPhyMode(transmitterDesired == LinkPhyMode::LongRange);
    _recovery.setAppliedMode(transmitterDesired);
    debugLogger.logf("[LINKMODE] Adopted %s from transmitter",
                     transmitterDesired == LinkPhyMode::LongRange ? "Long Range" : "Standard");
}

void VehicleCommandReceiver::consumePendingCommand() {
    // Reset before dispatch so the packet that ended the silence is the first frame
    // of the fresh arming sequence, not a continuation of the old one.
    if (_mailbox.takeGapFlag()) {
        _armingCount = 0;
        debugLogger.log("Command gap exceeded watchdog timeout; re-arming required");
    }

    VehicleData command;
    if (_mailbox.take(command)) dispatch(command);
}

void VehicleCommandReceiver::applyPacketLossFailsafe(unsigned long now) {
    const CommandMailbox::Status status = _mailbox.status();
    if (now - status.lastCommandAtMs <= COMMAND_LOSS_TIMEOUT_MS) return;
    if (_failsafeAppliedAfter == status.lastCommandAtMs) return; // this dropout is already handled
    _failsafeAppliedAfter = status.lastCommandAtMs;

    _armingCount = 0; // require re-arming before propulsion resumes
    setEscNeutral();
    // Center the steering too: coasting with the wheels at the last commanded lock
    // would swerve the car for as long as the link stays down.
    setServoAngle(COMMAND_CENTER);
    if (!status.everReceivedCommand) return; // nothing was lost: no transmitter yet
    _failsafeTripCount++;
    debugLogger.log("No ESP-NOW packet received recently; ESC neutral, steering centered");
}

void VehicleCommandReceiver::logProtocolMismatch() {
    const uint32_t rejectedPacketCount = _mailbox.status().rejectedPacketCount;
    if (rejectedPacketCount == _loggedRejectedPacketCount) return;
    if (!DebugLogger::isDue(_mismatchLoggedAtMs, PROTOCOL_MISMATCH_HOLD_MS)) return;
    _loggedRejectedPacketCount = rejectedPacketCount;
    debugLogger.logf("[PROTO] Ignored %lu transmitter packets of the wrong size or version "
                     "(this board speaks v%d) - flash both boards from the same source",
                     static_cast<unsigned long>(rejectedPacketCount), LINK_PROTOCOL_VERSION);
}

void VehicleCommandReceiver::update() {
    consumePendingCommand();

    const unsigned long now = millis();
    if (_lastUpdateAtMs != 0 && now - _lastUpdateAtMs > _longestLoopMs) {
        _longestLoopMs = now - _lastUpdateAtMs;
    }
    _lastUpdateAtMs = now;

    // A new channel means the stream we were judging is gone, so let the resynced
    // link be judged fresh rather than against silence on the old channel.
    if (_recovery.adoptPendingChannel(now)) {
        _mailbox.begin(now);
        return;
    }

    applyPacketLossFailsafe(now);
    _recovery.update(now, now - _mailbox.status().lastCommandAtMs);

    if (isLinkAlive() && now - _lastTelemetryAtMs >= TELEMETRY_INTERVAL_MS) {
        sendTelemetry(_recovery.appliedMode(), now);
    }
    logProtocolMismatch();
    logCarHealthIfDue(linkStatus(_recovery.appliedMode(), now), _longestLoopMs);
}
