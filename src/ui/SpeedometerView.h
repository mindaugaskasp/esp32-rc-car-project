#pragma once

#include "drivers/display/ScreenDriver.h"

// Draws the speedometer between the home screen's battery row and its footer: the dial on
// the left, the percentage and the drive mode's name on the right. Does not clear or queue
// the frame.
void drawSpeedometer(ScreenDriver& driver, int percent, const char* driveModeName);
