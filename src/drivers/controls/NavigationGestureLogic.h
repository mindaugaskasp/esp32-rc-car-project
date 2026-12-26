#pragma once

#include <stdint.h>
#include "config/NavigationConfig.h"

// The gestures the remote's single navigation button reports:
//   Tap       — the screen's primary action (select / advance / toggle)
//   DoubleTap — the screen's secondary action, where it has one
//   LongPress — back / exit / cancel, uniformly on every screen
// and the two the right stick's X axis adds on screens where it is not steering
// (drivers/controls/StickSwipeLogic.h):
//   SwipeRight — open the row under the cursor
//   SwipeLeft  — back, the same as LongPress
// Exactly one gesture is reported on the tick it completes, so a held button or stick
// never re-fires and callers need no edge state of their own.
//
// On-screen hints name the gesture's control so the two sticks stay distinguishable:
// "R" prefixes every right-stick gesture (Rtap / R2x / Rhold for its click, R> / R<
// for its swipes), while the left stick's menu navigation stays "Y:move" after the
// axis it moves. Keep new hint strings to this shape, and to 32 characters — the
// tiny footer font is 4px wide across a 128px panel.
enum class NavigationGesture : uint8_t { None, Tap, DoubleTap, LongPress, SwipeRight, SwipeLeft };

inline bool isBackGesture(NavigationGesture gesture) {
    return gesture == NavigationGesture::LongPress || gesture == NavigationGesture::SwipeLeft;
}

struct NavigationGestureState {
    bool wasPressed{false};
    bool longPressReported{false};
    unsigned long pressedAtMs{0};
    bool tapAwaitingSecond{false};
    unsigned long tapReleasedAtMs{0};
    bool secondPressPending{false};
};

// A tap is withheld for NAV_DOUBLE_TAP_WINDOW_MS, or it would fire ahead of every
// double tap. The window ends at the second PRESS, not its release, so hold length
// does not decide whether it counts. A completed long press suppresses the tap its
// own release would produce.
inline NavigationGesture updateNavigationGesture(NavigationGestureState& state, bool pressed,
                                                 unsigned long nowMs) {
    const bool justPressed = pressed && !state.wasPressed;
    const bool justReleased = !pressed && state.wasPressed;
    state.wasPressed = pressed;

    if (justPressed) {
        state.pressedAtMs = nowMs;
        state.longPressReported = false;
        state.secondPressPending = state.tapAwaitingSecond
                && nowMs - state.tapReleasedAtMs <= NAV_DOUBLE_TAP_WINDOW_MS;
        if (state.secondPressPending) state.tapAwaitingSecond = false;
    }
    if (pressed && !state.longPressReported && nowMs - state.pressedAtMs >= NAV_LONG_PRESS_MS) {
        state.longPressReported = true;
        state.secondPressPending = false;
        state.tapAwaitingSecond = false;
        return NavigationGesture::LongPress;
    }
    if (justReleased && !state.longPressReported) {
        if (state.secondPressPending) {
            state.secondPressPending = false;
            return NavigationGesture::DoubleTap;
        }
        state.tapAwaitingSecond = true;
        state.tapReleasedAtMs = nowMs;
        return NavigationGesture::None;
    }
    if (state.tapAwaitingSecond && nowMs - state.tapReleasedAtMs > NAV_DOUBLE_TAP_WINDOW_MS) {
        state.tapAwaitingSecond = false;
        return NavigationGesture::Tap;
    }
    return NavigationGesture::None;
}
