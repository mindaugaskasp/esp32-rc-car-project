#pragma once

#include "config/DriveModeConfig.h"
#include "config/NavigationConfig.h"
#include "drivers/controls/StickRestLogic.h"

// Decides when a click of the left stick switches the drive mode. That stick is the
// throttle, so a press while driving must do nothing.

struct DriveModeClickState {
    bool wasPressed{false};
    bool isSpent{false}; // this press has switched the mode, or may not any more
    unsigned long pressedAtMs{0};
};

// A click pushes the stick off center a little, so near is wider than its deadzone.
inline bool isThrottleNearRest(int throttleRaw, int centerRaw) {
    return isAxisAtRest(throttleRaw, AxisRest{centerRaw, DRIVE_MODE_CLICK_THROTTLE_BAND_RAW});
}

// True once per press, and only for one that stayed near the throttle's rest point.
inline bool isDriveModeClick(DriveModeClickState& state, bool isPressed, bool isThrottleNearRest,
                             unsigned long nowMs) {
    if (!isPressed) {
        state = DriveModeClickState{};
        return false;
    }
    if (!state.wasPressed) state.pressedAtMs = nowMs;
    state.wasPressed = true;
    if (!isThrottleNearRest) state.isSpent = true;
    if (state.isSpent || nowMs - state.pressedAtMs < NAV_GESTURE_MIN_HOLD_MS) return false;
    state.isSpent = true;
    return true;
}
