#pragma once
#include <stdint.h>
#include "drivers/controls/HeldAxisRepeatLogic.h"

// How the left stick's Y axis walks a list. Pure and header-only (no Arduino
// dependency) so it is unit-tested natively, and shared by every menu so they all
// scroll identically: the mode menu, the calibration menu and the drive-mode screen.
//
// A push past JOY_GESTURE_UP_RAW / JOY_GESTURE_DOWN_RAW moves one row, and holding it
// there keeps moving at the HeldAxisRepeatLogic.h cadence. The left stick is also the
// throttle, so a list ignores it until it has been seen centred: a thumb still on the
// throttle when the menu opens cannot run the cursor away.

enum class MenuCursorStep : uint8_t { None, Previous, Next };

struct MenuCursorState {
    bool seenCentred{false};
    HeldAxisRepeatState held{};
};

// Reports the step due this tick. Up is toward the first row, matching the way the
// list reads on screen.
inline MenuCursorStep detectMenuCursorStep(MenuCursorState& state, int joystickY,
                                           unsigned long nowMs) {
    if (!state.seenCentred) {
        state.seenCentred = getHeldAxisDirection(joystickY) == HELD_AXIS_NONE;
        return MenuCursorStep::None;
    }
    const int direction = detectHeldAxisStep(state.held, joystickY, nowMs);
    if (direction == HELD_AXIS_UP) return MenuCursorStep::Previous;
    if (direction == HELD_AXIS_DOWN) return MenuCursorStep::Next;
    return MenuCursorStep::None;
}

// Wraps at both ends, so the last row is one step above the first.
inline int8_t applyMenuCursorStep(int8_t cursor, MenuCursorStep step, int8_t itemCount) {
    if (step == MenuCursorStep::None || itemCount <= 1) return cursor;
    const int8_t offset = step == MenuCursorStep::Next ? 1 : static_cast<int8_t>(itemCount - 1);
    return static_cast<int8_t>((cursor + offset) % itemCount);
}

// First row to draw when a list is longer than the screen. Keeps the cursor on the
// middle row where it can be, so the rows either side of it stay in view.
inline int8_t computeFirstVisibleMenuRow(int8_t cursor, int8_t itemCount, int8_t visibleRowCount) {
    const int8_t lastPossibleFirstRow = static_cast<int8_t>(itemCount - visibleRowCount);
    if (lastPossibleFirstRow <= 0) return 0;
    const int8_t centred = static_cast<int8_t>(cursor - visibleRowCount / 2);
    if (centred < 0) return 0;
    return centred > lastPossibleFirstRow ? lastPossibleFirstRow : centred;
}
