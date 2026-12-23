#pragma once
#include <stdint.h>
#include "config/ControlConfig.h"

// How the left stick's Y axis walks a list. Pure and header-only (no Arduino
// dependency) so it is unit-tested natively, and shared by every menu so they all
// scroll identically: the mode menu, the calibration menu and the drive-mode screen.
//
// A step is a deflection past JOY_GESTURE_UP_RAW / JOY_GESTURE_DOWN_RAW that is
// released again within NAV_MENU_TAP_MAX_MS. Holding the stick therefore moves the
// cursor exactly once, never repeating, so a thumb resting on the stick cannot run
// a menu away while the driver reads it. A deflection shorter than
// NAV_GESTURE_MIN_HOLD_MS is noise, not a tap.

enum class MenuCursorStep : uint8_t { None, Previous, Next };

struct MenuCursorState {
    bool wasUp{false};
    bool wasDown{false};
    unsigned long upStartMs{0};
    unsigned long downStartMs{0};
};

inline bool isMenuTapDuration(unsigned long heldMs) {
    return heldMs >= NAV_GESTURE_MIN_HOLD_MS && heldMs < NAV_MENU_TAP_MAX_MS;
}

// Reports the step this tick completed, advancing the edge tracking in `state`.
// Up is toward the first row, matching the way the list reads on screen.
inline MenuCursorStep detectMenuCursorStep(MenuCursorState& state, int joystickY,
                                           unsigned long nowMs) {
    const bool isUp = joystickY > JOY_GESTURE_UP_RAW;
    const bool isDown = joystickY < JOY_GESTURE_DOWN_RAW;

    if (isUp && !state.wasUp) state.upStartMs = nowMs;
    if (isDown && !state.wasDown) state.downStartMs = nowMs;

    const bool tappedUp = !isUp && state.wasUp && isMenuTapDuration(nowMs - state.upStartMs);
    const bool tappedDown = !isDown && state.wasDown && isMenuTapDuration(nowMs - state.downStartMs);

    state.wasUp = isUp;
    state.wasDown = isDown;

    if (tappedUp) return MenuCursorStep::Previous;
    if (tappedDown) return MenuCursorStep::Next;
    return MenuCursorStep::None;
}

// Clamped at both ends — a list never wraps, so the driver can run the stick to a
// stop and know where the cursor landed.
inline int8_t applyMenuCursorStep(int8_t cursor, MenuCursorStep step, int8_t itemCount) {
    if (step == MenuCursorStep::Previous && cursor > 0) return static_cast<int8_t>(cursor - 1);
    if (step == MenuCursorStep::Next && cursor < itemCount - 1) {
        return static_cast<int8_t>(cursor + 1);
    }
    return cursor;
}

// First row to draw when a list is longer than the screen. Keeps the cursor on the
// middle row where it can be, so the rows either side of it stay in view.
inline int8_t firstVisibleMenuRow(int8_t cursor, int8_t itemCount, int8_t visibleRowCount) {
    const int8_t lastPossibleFirstRow = static_cast<int8_t>(itemCount - visibleRowCount);
    if (lastPossibleFirstRow <= 0) return 0;
    const int8_t centred = static_cast<int8_t>(cursor - visibleRowCount / 2);
    if (centred < 0) return 0;
    return centred > lastPossibleFirstRow ? lastPossibleFirstRow : centred;
}
