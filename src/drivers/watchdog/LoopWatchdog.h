#pragma once

// Reboots the board if loop() stops running. The PWM outputs keep their last pulse on
// their own, so without this a hung loop leaves the ESC at whatever throttle it last
// had; after the reboot setup() holds both actuators at neutral before anything else.

void initLoopWatchdog(); // call at the end of setup(), once nothing blocks indefinitely
void feedLoopWatchdog(); // call once per loop()
