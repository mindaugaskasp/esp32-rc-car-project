#pragma once

void initDriveModeButton();
bool isDriveModeButtonPressed(); // the left stick's click

// The remote's two stick axes as raw ADC readings, in the orientation JOY_INVERT_X and
// JOY_INVERT_Y give them. Each call costs an ADC burst.
int readSteeringStick();
int readThrottleStick();
