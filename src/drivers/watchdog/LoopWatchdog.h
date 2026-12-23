#pragma once

// Reboots the board if loop() stops running. On the car the PWM outputs keep their
// last pulse on their own, so without this a hung loop leaves the ESC at whatever
// throttle it last had; after the reboot setup() holds both actuators at neutral
// before anything else. On the remote it ends a freeze that would otherwise need a
// hand on the reset button.

void initLoopWatchdog(); // call at the end of setup(), once nothing blocks indefinitely
void feedLoopWatchdog(); // call once per loop(), and inside any deliberate blocking wait
