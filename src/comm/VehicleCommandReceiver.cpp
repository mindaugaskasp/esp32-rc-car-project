#include "VehicleCommandReceiver.h"
#include "comm/ArmingLogic.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/esc/EscDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/servo/ServoDriver.h"
#include <esp_now.h>

VehicleCommandReceiver vehicleCommandReceiver;

static void onVehicleDataReceiveTrampoline(const uint8_t* mac, const uint8_t* incomingData, int len) {
    vehicleCommandReceiver.handleReceive(mac, incomingData, len);
}

void VehicleCommandReceiver::listenForCommands(unsigned long now) {
    _mailbox.begin(now);
    _loopTask = xTaskGetCurrentTaskHandle();
    esp_now_register_recv_cb(onVehicleDataReceiveTrampoline);
}

void VehicleCommandReceiver::beginAfterAdvertisement(uint8_t advertisedChannel) {
    const unsigned long now = millis();
    _recovery.beginAfterAdvertisement(advertisedChannel, now);
    listenForCommands(now);
}

void VehicleCommandReceiver::beginOnRetainedChannel(uint8_t retainedChannel) {
    const unsigned long now = millis();
    _recovery.beginOnRetainedChannel(retainedChannel, now);
    listenForCommands(now);
}

void VehicleCommandReceiver::beginSearchingFromLastChannel(uint8_t lastChannel) {
    const unsigned long now = millis();
    _recovery.beginSearchingFromLastChannel(lastChannel, now);
    listenForCommands(now);
}

// A bounded wait, not a delay: the receive callback ends it the moment a packet
// arrives, and with nothing arriving loop() still runs once per scheduler tick (1 ms)
// for the failsafe and the channel schedule.
void VehicleCommandReceiver::waitForPacketOrTick() {
    ulTaskNotifyTake(pdTRUE, 1);
}

void VehicleCommandReceiver::handleReceive(const uint8_t* mac, const uint8_t* incomingData,
                                           int len) {
    const bool isAdvertisement = _recovery.stashAdvertisement(mac, incomingData, len);

    // Safety: only the paired transmitter may command the vehicle. Dropping any other
    // sender here means stray ESP-NOW traffic can never drive the ESC or servo, and it
    // never refreshes the packet-loss timer — so an absent transmitter leaves the
    // watchdog to hold the ESC at neutral.
    const bool isFromTransmitter = memcmp(mac, TRANSMITTER_MAC, MAC_ADDRESS_LENGTH) == 0;
    if (!isAdvertisement && isFromTransmitter) _mailbox.post(incomingData, len);

    // Woken only once the packet is stored, so the loop never wakes to an empty mailbox.
    if (_loopTask) xTaskNotifyGive(_loopTask);
}

bool VehicleCommandReceiver::isLinkAlive() const {
    const CommandMailbox::Status status = _mailbox.getStatus();
    return status.everReceivedCommand
        && (millis() - status.lastCommandAtMs) <= COMMAND_LOSS_TIMEOUT_MS;
}

bool VehicleCommandReceiver::hasProtocolMismatch() const {
    const CommandMailbox::Status status = _mailbox.getStatus();
    return status.rejectedPacketCount > 0
        && (millis() - status.lastRejectedAtMs) <= PROTOCOL_MISMATCH_HOLD_MS;
}

// Failsafe arming (see comm/ArmingLogic.h): the ESC is held at neutral until a
// short run of near-neutral throttle commands has arrived, re-armed from zero after
// every packet-loss timeout. A stray in-range packet can't spin the motor, and a
// link that drops at full throttle can't slam back to it on reconnect — the stick
// must return home first. Steering stays live throughout; only propulsion is gated.
void VehicleCommandReceiver::applyControlOutputs(const VehicleData& command) {
    setSteeringCommand(command.servoPosition);

    _armingCount = getNextArmingCount(_armingCount, command.escSpeed);
    if (isArmed(_armingCount)) {
        setThrottleCommand(command.escSpeed);
    } else {
        setEscNeutral();
    }
}

CarLinkStatus VehicleCommandReceiver::buildLinkStatus(LinkPhyMode reportedLinkMode) const {
    return CarLinkStatus{reportedLinkMode, isArmed(_armingCount), _failsafeTripCount,
                         _mailbox.getStatus().lostCommandCount, _echoTimestampMicros,
                         static_cast<uint32_t>(micros()) - _echoReceivedAtMicros, _loopGaps.getLongestGapMs()};
}

void VehicleCommandReceiver::sendTelemetry(LinkPhyMode reportedLinkMode, unsigned long now) {
    sendCarTelemetry(buildLinkStatus(reportedLinkMode));
    _lastTelemetryAtMs = now;
}

void VehicleCommandReceiver::dispatch(const VehicleData& command) {
    setServoCalibration(ServoCalibration{command.servoTrimMicros, command.servoLeftTravelMicros,
                                         command.servoRightTravelMicros,
                                         command.servoDirectionReversed != 0});
    applyControlOutputs(command);
    _echoTimestampMicros = command.txTimestampMicros;
    _echoReceivedAtMicros = micros();
    const unsigned long now = millis();
    if (isFirmwareUpdateRequestHeld(_updateRequestRun, command, now)) {
        _firmwareUpdateRequested = true;
    }

    // Link-mode handshake: the command carries the transmitter's desired PHY. To adopt
    // it, report the new mode FIRST, while both boards are still on the shared PHY, and
    // only then switch — so the transmitter hears "I'm on the new PHY" before either
    // board leaves the current one. See comm/LinkModeLogic.h.
    const LinkPhyMode transmitterDesired = decodeLinkMode(command.linkMode);
    if (!shouldReceiverAdopt(transmitterDesired, _recovery.getAppliedMode())) return;

    sendTelemetry(transmitterDesired, now);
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

    VehicleData command{};
    if (_mailbox.take(command)) dispatch(command);
}

void VehicleCommandReceiver::applyPacketLossFailsafe(const CommandMailbox::Status& status,
                                                     unsigned long sinceLastCommandMs) {
    if (sinceLastCommandMs <= COMMAND_LOSS_TIMEOUT_MS) return;
    if (_failsafeAppliedAfter == status.lastCommandAtMs) return; // this dropout is already handled
    _failsafeAppliedAfter = status.lastCommandAtMs;

    _armingCount = 0; // require re-arming before propulsion resumes
    setEscNeutral();
    // Center the steering too: coasting with the wheels at the last commanded lock
    // would swerve the car for as long as the link stays down.
    setSteeringCommand(COMMAND_CENTER);
    if (!status.everReceivedCommand) return; // nothing was lost: no transmitter yet
    _failsafeTripCount++;
    debugLogger.log("No ESP-NOW packet received recently; ESC neutral, steering centered");
}

void VehicleCommandReceiver::logProtocolMismatch() {
    const uint32_t rejectedPacketCount = _mailbox.getStatus().rejectedPacketCount;
    if (rejectedPacketCount == _loggedRejectedPacketCount) return;
    if (!DebugLogger::isDue(_mismatchLoggedAtMs, PROTOCOL_MISMATCH_HOLD_MS)) return;
    _loggedRejectedPacketCount = rejectedPacketCount;
    debugLogger.logf("[PROTO] Ignored %lu transmitter packets of the wrong size or version "
                     "(this board speaks v%d) - flash both boards from the same source",
                     static_cast<unsigned long>(rejectedPacketCount), LINK_PROTOCOL_VERSION);
}

void VehicleCommandReceiver::update() {
    consumePendingCommand();

    // The clock is read AFTER the snapshot. A command the callback stamps one
    // millisecond later than an earlier reading would make the subtraction wrap, and
    // weeks of apparent silence would trip the failsafe in the middle of a drive.
    const CommandMailbox::Status status = _mailbox.getStatus();
    const unsigned long now = millis();
    const unsigned long sinceLastCommandMs = now - status.lastCommandAtMs;
    _loopGaps.notePass(now);

    applyPacketLossFailsafe(status, sinceLastCommandMs);
    _recovery.update(now, sinceLastCommandMs, status.everReceivedCommand);

    if (isLinkAlive() && now - _lastTelemetryAtMs >= TELEMETRY_INTERVAL_MS) {
        sendTelemetry(_recovery.getAppliedMode(), now);
    }
    logProtocolMismatch();
    if (logCarHealthIfDue(buildLinkStatus(_recovery.getAppliedMode()))) _loopGaps.startWindow();
}
