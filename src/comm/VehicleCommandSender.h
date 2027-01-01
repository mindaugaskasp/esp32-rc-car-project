#pragma once

#include "comm/DataTypes.h"
#include "comm/LinkModeLogic.h"
#include "drivers/servo/ServoLogic.h"

// The one way a command leaves the remote. Stamps the protocol version, sequence
// number, send time, desired link mode and servo calibration onto it, so every mode
// that builds a command gets them without knowing they exist. Transmitter-only.
void sendVehicleCommand(VehicleData command);

// Lets the main loop fill silence with a keep-alive, so the car can tell an idle
// stick from a lost link. A command the radio refused to queue does not count.
unsigned long getMillisSinceLastVehicleCommand();

void setOutgoingLinkMode(LinkPhyMode mode);
void setOutgoingServoCalibration(const ServoCalibration& calibration);
