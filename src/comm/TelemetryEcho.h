#pragma once

#include "comm/DataTypes.h"
#include "comm/LinkModeLogic.h"

// The receiver's outbound half: one telemetry frame echoed back for every command
// it accepts. Carries the car's battery and speed, the transmitter's own timestamp
// (which is how the remote measures round-trip time), and the PHY the car is on.
//
// Sent BEFORE the car adopts a newly requested PHY, so the transmitter always hears
// "I am on the new mode" while both boards still share the old one — see
// comm/LinkModeLogic.h.
void sendTelemetryEcho(const uint8_t* mac, const VehicleData& command, LinkPhyMode ackLinkMode);
