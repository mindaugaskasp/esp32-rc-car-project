#pragma once
#include "drivers/servo/ServoLogic.h"

void initServo();
void setSteeringCommand(int command);

// Kept between frames so the packet-loss failsafe centres on the last calibration
// the remote sent, not the compiled defaults.
void setServoCalibration(const ServoCalibration& calibration);
