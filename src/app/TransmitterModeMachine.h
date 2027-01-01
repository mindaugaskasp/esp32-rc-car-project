#pragma once

#include "drivers/controls/NavigationGestureLogic.h"

// Routes each tick to the active mode and owns the handoffs between them; the
// per-tick behaviour lives in each mode's own class.
//
// Reads the sticks itself rather than taking them as arguments, so the steering
// axis costs an ADC burst only in the modes that steer.
void updateTransmitterMode(NavigationGesture gesture);

// Call once at the end of setup(): the session's screen cleaning, or the home screen.
void enterFirstTransmitterMode();

// True while the car is taking a firmware upload the remote asked for. The remote
// must not transmit then: see FirmwareUpdateMode::isCarUpdateUnderway().
bool isCarFirmwareUpdateUnderway();

// False in a firmware update, in a screen cleaning and in Throttle Test, which turns the
// wheels with the sticks let go. False in Safety Stop too: a bumped stick would wake the
// remote on the dashboard, where the sticks drive the car again.
bool mayRemoteSleep();

// True while the throttle moves the car from the home screen.
bool isCarBeingDriven();
