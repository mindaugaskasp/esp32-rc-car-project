#pragma once
#include "config/CommandProtocolConfig.h"

#include <stddef.h>
#include <stdint.h>
#include "config/ControlConfig.h"
#include "comm/FirmwareVersionLogic.h"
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
    uint32_t txTimestampMicros; // transmitter micros() at send time, echoed back for RTT
};
static_assert(sizeof(VehicleData) == 20, "VehicleData wire size changed");

// Every command is built here. The version, sequence number, send time, link mode and
// servo calibration are left zero: sendVehicleCommand() stamps them with the
// transmitter's current values as the frame goes out.
inline VehicleData buildCommand(int steeringCommand, int throttleCommand) {
    VehicleData command{};
    command.servoPosition = static_cast<uint16_t>(steeringCommand);
    command.escSpeed = static_cast<uint16_t>(throttleCommand);
    return command;
}

// The one definition of a "hold still" command. Every keep-alive / probe / ping must
// build its safe-neutral frame here.
inline VehicleData buildNeutralCommand() {
    return buildCommand(COMMAND_CENTER, COMMAND_CENTER);
}

inline VehicleData buildFirmwareUpdateRequest() {
    VehicleData command = buildNeutralCommand();
    command.request = static_cast<uint8_t>(CommandRequest::EnterFirmwareUpdate);
    return command;
}

struct TelemetryData {
    uint8_t protocolVersion; // LINK_PROTOCOL_VERSION
    uint8_t linkMode; // receiver's APPLIED PHY (LinkPhyMode)
    uint8_t resetReason; // esp_reset_reason() of the car's current boot
    uint8_t isArmed; // 0 while the ESC is held at neutral awaiting a centred throttle
    uint16_t batteryMillivolts;
    uint16_t lowestBatteryMillivolts; // lowest unsmoothed sample since the car's last health line
    uint32_t echoTimestampMicros; // VehicleData.txTimestampMicros of the newest command
    // How long the car held the echoed command before sending this frame; subtracted
    // on the remote so RTT measures the radio, not the telemetry interval.
    uint32_t echoHeldMicros;
    uint16_t failsafeTripCount; // command-loss failsafes since the car booted
    uint16_t lostCommandCount; // sequence-number gaps since the car booted
    int8_t commandRssiDbm; // signal strength of the transmitter at the car; 0 = unknown
    int8_t commandNoiseFloorDbm; // receiver noise floor at the car; 0 = unknown
    uint8_t longestLoopMs; // car's slowest loop() pass since its last health line, capped at 255
    uint8_t wifiChannel; // the channel the car's radio is tuned to
    uint16_t sequenceNumber; // +1 per report; the remote counts the gaps as lost telemetry
    uint16_t uptimeSeconds; // since the car booted, capped at 65535 rather than wrapped
    FirmwareVersion firmwareVersion; // the release the car's firmware was built from
};
static_assert(sizeof(TelemetryData) == 32, "TelemetryData wire size changed");

// The one test both boards apply before trusting a packet from their peer.
inline bool isCurrentProtocolPacket(const uint8_t* packet, int packetLength, size_t expectedLength) {
    return packetLength == static_cast<int>(expectedLength) && packet[0] == LINK_PROTOCOL_VERSION;
}
