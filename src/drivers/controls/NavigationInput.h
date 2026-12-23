#pragma once

#include "drivers/controls/NavigationGestureLogic.h"

// The remote's only button: the steering-stick click on STEERING_SW_PIN. Call
// initNavigationInput() from setup(), updateNavigationInput() once per loop tick,
// then read that tick's gesture with currentNavigationGesture(). Sampling once per
// tick is what lets every mode share one gesture stream without stealing edges
// from one another.
void initNavigationInput();
void updateNavigationInput();
NavigationGesture currentNavigationGesture();
