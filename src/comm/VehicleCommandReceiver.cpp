#include "VehicleCommandReceiver.h"
#include "comm/TelemetryEcho.h"
#include "comm/ArmingLogic.h"
#include "drivers/radio/EspNowDriver.h"
#include "comm/ChannelScanner.h"
#include "config/DebugConfig.h"
#include "config/WifiConfig.h"
#include "drivers/servo/ServoDriver.h"
#include "drivers/esc/EscDriver.h"
#include "drivers/hall/HallSensorDriver.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/debug/DebugLogger.h"
#include <esp_now.h>

VehicleCommandReceiver vehicleCommandReceiver;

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

    _mailbox.post(mac, incomingData, len);
}

bool VehicleCommandReceiver::isLinkAlive() const {
    return _mailbox.everReceivedCommand()
        && (millis() - _mailbox.lastCommandAtMs()) <= PACKET_LOSS_TIMEOUT_MS;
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
void VehicleCommandReceiver::applyControlOutputs(const VehicleData& data) {
    setServoAngle(data.servoPosition);

    _armingCount = nextArmingCount(_armingCount, data.escSpeed);
    if (isArmed(_armingCount)) {
        updateEscSpeed(data.escSpeed);
    } else {
        setEscNeutral();
    }
}


void VehicleCommandReceiver::dispatch(const uint8_t* mac, const VehicleData& data) {
    setServoCalibration(ServoCalibration{data.servoTrimMicros, data.servoLeftTravelMicros,
                                         data.servoRightTravelMicros,
                                         data.servoDirectionReversed != 0});
    signalLinkEstablished();
    applyControlOutputs(data);

    // Link-mode handshake: the command carries the transmitter's desired PHY. Adopt
    // it if it differs, but ack the new mode in this telemetry frame and send that
    // frame FIRST, while both boards are still on the shared PHY — only then switch.
    // That guarantees the transmitter hears "I'm on the new PHY" before either board
    // leaves the current one. See comm/LinkModeLogic.h.
    const LinkPhyMode transmitterDesired = linkModeFromWire(data.linkMode);
    const bool adoptLinkMode = rxShouldAdopt(transmitterDesired, _recovery.appliedMode());
    const LinkPhyMode nextLinkMode = adoptLinkMode ? transmitterDesired : _recovery.appliedMode();

    sendTelemetryEcho(mac, data, nextLinkMode);

    if (adoptLinkMode) {
        applyLinkPhyMode(nextLinkMode == LinkPhyMode::LongRange);
        _recovery.setAppliedMode(nextLinkMode);
        debugLogger.logf("[LINKMODE] Adopted %s from transmitter",
                         nextLinkMode == LinkPhyMode::LongRange ? "Long Range" : "Standard");
    }
}

static void tracePacket(const CommandMailbox::Packet& packet) {
    char peerMac[MAC_STRING_BUFFER_SIZE];
    formatMac(peerMac, packet.mac);
    debugLogger.logf("Packet received from: %s, len=%d", peerMac, packet.len);
    debugLogger.logf("Packet type: %s",
                     packet.len == sizeof(VehicleData) ? "VehicleData" : "Unknown");
}

void VehicleCommandReceiver::consumePendingPacket() {
    // Reset before dispatch so the packet that ended the silence is the first frame
    // of the fresh arming sequence, not a continuation of the old one.
    if (_mailbox.takeGapFlag()) {
        _armingCount = 0;
        debugLogger.log("Command gap exceeded watchdog timeout; re-arming required");
    }

    CommandMailbox::Packet packet;
    if (!_mailbox.take(packet)) return;
    if (DEBUG_PACKET_TRACE) tracePacket(packet);

    if (packet.len != static_cast<int>(sizeof(VehicleData))) return;
    VehicleData data;
    memcpy(&data, packet.data, sizeof(data));
    dispatch(packet.mac, data);
}

void VehicleCommandReceiver::applyPacketLossFailsafe(unsigned long now) {
    const unsigned long lastCommandAt = _mailbox.lastCommandAtMs();
    if (now - lastCommandAt <= PACKET_LOSS_TIMEOUT_MS) return;
    if (_failsafeAppliedAfter == lastCommandAt) return; // this dropout is already handled
    _failsafeAppliedAfter = lastCommandAt;

    _armingCount = 0; // require re-arming before propulsion resumes
    setEscNeutral();
    // Center the steering too: coasting with the wheels at the last commanded lock
    // would swerve the car for as long as the link stays down.
    setServoAngle(COMMAND_CENTER);
    debugLogger.log("No ESP-NOW packet received recently; ESC neutral, steering centered");
}

void VehicleCommandReceiver::update() {
    consumePendingPacket();

    const unsigned long now = millis();
    // A new channel means the stream we were judging is gone, so let the resynced
    // link be judged fresh rather than against silence on the old channel.
    if (_recovery.adoptPendingChannel(now)) {
        _mailbox.begin(now);
        return;
    }

    applyPacketLossFailsafe(now);
    _recovery.update(now, now - _mailbox.lastCommandAtMs());
}
