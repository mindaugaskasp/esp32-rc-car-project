#pragma once
#include "config/CommandProtocolConfig.h"

#include <stddef.h>
#include <stdint.h>
#include "config/ControlConfig.h"
#include "comm/LinkModeLogic.h"

// protocolVersion is the first byte of both structs so a receiver can check it
// before trusting any other field.

// A one-off instruction riding on an otherwise ordinary command.
enum class CommandRequest : uint8_t { None = 0, EnterFirmwareUpdate = 1 };

struct VehicleData {
    uint8_t protocolVersion; // LINK_PROTOCOL_VERSION
    uint8_t linkMode; // transmitter's DESIRED PHY (LinkPhyMode)
    uint8_t servoDirectionReversed; // 0 or 1
    uint8_t request; // CommandRequest
    uint16_t sequenceNumber; // +1 per frame; the car counts the gaps as lost commands
    // Both axes carry a transmitter-conditioned command on the fixed wire scale
    // (config/CommandProtocolConfig.h): deadzone removed, expo/rate curve applied. The
    // receiver applies only a linear command -> PWM endpoint map.
    uint16_t servoPosition; // steering command
    uint16_t escSpeed; // throttle command
    // The remote's stored servo calibration (drivers/servo/ServoLogic.h).
    int16_t servoTrimMicros;
    int16_t servoLeftTravelMicros;
    int16_t servoRightTravelMicros;
    uint32_t txTimestampMs; // transmitter millis() at send time, echoed back for RTT
};
static_assert(sizeof(VehicleData) == 20, "VehicleData wire size changed");

// Every command is built here. The version, sequence number, link mode and servo
// calibration are left zero: sendData() stamps them with the transmitter's current
// values before the frame goes out.
inline VehicleData makeCommand(int steeringCommand, int throttleCommand, uint32_t txTimestampMs) {
    VehicleData command{};
    command.servoPosition = static_cast<uint16_t>(steeringCommand);
    command.escSpeed = static_cast<uint16_t>(throttleCommand);
    command.txTimestampMs = txTimestampMs;
    return command;
}

// The one definition of a "hold still" command. Every keep-alive / probe / ping must
// build its safe-neutral frame here.
inline VehicleData makeNeutralCommand(uint32_t txTimestampMs) {
    return makeCommand(COMMAND_CENTER, COMMAND_CENTER, txTimestampMs);
}

inline VehicleData makeFirmwareUpdateRequest(uint32_t txTimestampMs) {
    VehicleData command = makeNeutralCommand(txTimestampMs);
    command.request = static_cast<uint8_t>(CommandRequest::EnterFirmwareUpdate);
    return command;
}

struct TelemetryData {
    uint8_t protocolVersion; // LINK_PROTOCOL_VERSION
    uint8_t linkMode; // receiver's APPLIED PHY (LinkPhyMode)
    uint8_t resetReason; // esp_reset_reason() of the car's current boot
    uint8_t isArmed; // 0 while the ESC is held at neutral awaiting a centred throttle
    uint16_t batteryMillivolts;
    // How long the car held the echoed command before sending this frame; subtracted
    // on the remote so RTT measures the radio, not the telemetry interval.
    uint16_t echoHeldMs;
    uint32_t echoTimestampMs; // VehicleData.txTimestampMs of the newest command
    uint16_t failsafeTripCount; // command-loss failsafes since the car booted
    uint16_t lostCommandCount; // sequence-number gaps since the car booted
    int8_t commandRssiDbm; // signal strength of the transmitter at the car; 0 = unknown
    uint8_t longestLoopMs; // car's slowest loop() pass since its last health line, capped at 255
    uint16_t sequenceNumber; // +1 per report; the remote counts the gaps as lost telemetry
};
static_assert(sizeof(TelemetryData) == 20, "TelemetryData wire size changed");

// The one test both boards apply before trusting a packet from their peer.
inline bool isCurrentProtocolPacket(const uint8_t* packet, int packetLength, size_t expectedLength) {
    return packetLength == static_cast<int>(expectedLength) && packet[0] == LINK_PROTOCOL_VERSION;
}
