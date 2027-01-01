#pragma once
#include "drivers/controls/HeldAxisRepeatLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"

// Swipes of the right stick's X axis, for screens where it is not steering the car.
// A push past the HeldAxisRepeatLogic.h thresholds reports one swipe, however long it
// is held. The stick is ignored until it has been seen centred, so a thumb still
// steering when a screen opens cannot swipe it.

struct StickSwipeState {
    bool seenCentred{false};
    HeldAxisRepeatState held{};
};

// The button's gesture wins on a tick that has both.
inline NavigationGesture detectGestureWithStickSwipes(StickSwipeState& state, NavigationGesture buttonGesture,
                                                      int joystickX, unsigned long nowMs) {
    if (!state.seenCentred) {
        state.seenCentred = getHeldAxisDirection(joystickX) == HELD_AXIS_NONE;
        return buttonGesture;
    }
    const int direction = detectHeldAxisStep(state.held, joystickX, nowMs);
    const bool pushJustRecognised = direction != HELD_AXIS_NONE && state.held.stepsTaken == 1;
    if (!pushJustRecognised || buttonGesture != NavigationGesture::None) return buttonGesture;
    const bool pushedTowardAdcMax = direction == HELD_AXIS_UP;
    return pushedTowardAdcMax ? NavigationGesture::SwipeRight : NavigationGesture::SwipeLeft;
}
