#pragma once
#include "config/ControlConfig.h"
#include "config/NavigationConfig.h"

// How a calibration value is stepped with the left stick's Y axis: one step once the
// stick has stayed past JOY_GESTURE_UP_RAW / JOY_GESTURE_DOWN_RAW for
// NAV_GESTURE_MIN_HOLD_MS, then a repeat every NAV_HOLD_REPEAT_INTERVAL_MS after
// NAV_HOLD_REPEAT_DELAY_MS while it stays there. Unlike MenuCursorLogic.h, holding
// keeps going, so a value can be swept without returning the stick to neutral.

static constexpr int HELD_AXIS_UP = 1;
static constexpr int HELD_AXIS_DOWN = -1;
static constexpr int HELD_AXIS_NONE = 0;

struct HeldAxisRepeatState {
    int heldDirection{HELD_AXIS_NONE};
    unsigned long heldSinceMs{0};
    unsigned long stepsTaken{0};
};

// How long the stick must have been held for the next step to be due.
inline unsigned long heldAxisStepDueAfterMs(unsigned long stepsTaken) {
    if (stepsTaken == 0) return NAV_GESTURE_MIN_HOLD_MS;
    return NAV_GESTURE_MIN_HOLD_MS + NAV_HOLD_REPEAT_DELAY_MS
        + (stepsTaken - 1) * NAV_HOLD_REPEAT_INTERVAL_MS;
}

inline int heldAxisDirection(int joystickY) {
    if (joystickY > JOY_GESTURE_UP_RAW) return HELD_AXIS_UP;
    if (joystickY < JOY_GESTURE_DOWN_RAW) return HELD_AXIS_DOWN;
    return HELD_AXIS_NONE;
}

// Returns HELD_AXIS_UP / HELD_AXIS_DOWN on a tick that should step, else HELD_AXIS_NONE.
inline int detectHeldAxisStep(HeldAxisRepeatState& state, int joystickY, unsigned long nowMs) {
    const int direction = heldAxisDirection(joystickY);
    if (direction != state.heldDirection) {
        state.heldDirection = direction;
        state.heldSinceMs = nowMs;
        state.stepsTaken = 0;
        return HELD_AXIS_NONE;
    }
    if (direction == HELD_AXIS_NONE) return HELD_AXIS_NONE;
    if (nowMs - state.heldSinceMs < heldAxisStepDueAfterMs(state.stepsTaken)) return HELD_AXIS_NONE;
    state.stepsTaken++;
    return direction;
}
