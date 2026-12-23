#pragma once

void initEsc();

// What the driver is asking for. The pulse follows it through the shaping in
// drivers/esc/ThrottleShapingLogic.h, one step per updateEsc().
void setThrottleCommand(int command);

// Call every loop() pass: advances the ramp and the automatic reverse sequence.
void updateEsc();

// Neutral at once, with no ramp, and the shaping reset.
void setEscNeutral();
