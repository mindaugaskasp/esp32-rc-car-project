#pragma once

bool initEsc();

// What the driver is asking for. The pulse follows it through the shaping in
// drivers/esc/ThrottleShapingLogic.h, one step per updateEsc().
void setThrottleCommand(int command);

// Call every loop() pass: advances the standstill estimate, the automatic reverse
// sequence, the start kick and the ramp.
void updateEsc();

// Neutral at once, with no ramp. The shaping keeps what it knows about the car's
// momentum and the ESC's reverse state, neither of which a failsafe resets.
void setEscNeutral();
