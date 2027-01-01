#pragma once

#include "drivers/controls/RuntimeSettingsLogic.h"
#include "drivers/display/ScreenDriver.h"

// Draws the response curve between a screen's header and footer: stick travel to the
// right, output upward, a dotted line for a straight response, and a dot where the stick
// is now. What the curve does stands beside it. Does not clear or queue the frame.
void drawResponseCurve(ScreenDriver& driver, const AxisTuning& tuning, int stickRaw);
