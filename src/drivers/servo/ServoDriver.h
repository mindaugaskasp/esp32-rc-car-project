#pragma once
#include "drivers/servo/ServoLogic.h"

void initServo();
void setServoAngle(int command);

// Kept between frames so the packet-loss failsafe and the link twitch use the last
// calibration the remote sent, not the compiled defaults.
void setServoCalibration(const ServoCalibration& calibration);

// One-shot physical "link established" indicator: wiggles the steering a few
// times, then settles back to center. Blocking — call only at connection time.
void twitchServo();
