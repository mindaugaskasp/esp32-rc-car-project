#pragma once

#include "drivers/controls/NavigationGestureLogic.h"

// The navigation button: the steering-stick click on STEERING_SW_PIN. Call
// initNavigationInput() from setup(), updateNavigationInput() once per loop tick,
// then read that tick's gesture with getCurrentNavigationGesture(). Sampling once per
// tick is what lets every mode share one gesture stream without stealing edges
// from one another.
void initNavigationInput();
void updateNavigationInput();
NavigationGesture getCurrentNavigationGesture();

// Forgets a click whose tap has not been reported yet, for a screen that was left with it.
// Call only while the button is released.
void dropPendingGesture();

// The button as it is right now, for code that runs outside the loop's ticks.
bool isNavigationButtonPressed();
