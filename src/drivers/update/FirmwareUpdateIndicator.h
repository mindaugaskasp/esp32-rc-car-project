#pragma once
#include "drivers/update/FirmwareUpdateDriver.h"

// The status LED during a wireless update, the same on both boards and the car's only
// feedback: blue blink while the access point waits, cyan blink once a computer has
// joined, fast cyan blink while firmware arrives, red blink after a failed upload.
// Call on every pass of the update loop and from the upload progress handler — an
// upload blocks the loop, so the handler is what keeps the LED blinking.
void indicateFirmwareUpdateState(FirmwareUpdateState state);
