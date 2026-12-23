#pragma once

#include "drivers/controls/NavigationGestureLogic.h"

// Routes each tick to the active mode and owns the handoffs between them; the
// per-tick behaviour lives in each mode's own class.
//
// Reads the sticks itself rather than taking them as arguments, so the steering
// axis costs an ADC burst only in the modes that steer.
void updateTransmitterMode(NavigationGesture gesture);

// True while the car is taking a firmware upload the remote asked for. The remote
// must not transmit then: see FirmwareUpdateMode::isCarUpdateUnderway().
bool isCarFirmwareUpdateUnderway();
