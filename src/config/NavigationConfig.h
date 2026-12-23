#pragma once

// Timing for the remote's single navigation button (the steering-stick click).
// One button carries three gestures — see drivers/controls/NavigationGestureLogic.h.
// Kept as #define (not constexpr) for native-test / Arduino parity — see CLAUDE.md.

// Hold at least this long for back / exit / cancel. A full second is deliberate:
// backing out is destructive in a wizard, and the stick button sits under the
// driving thumb, so a brush against it must not leave the mode. The gesture fires
// while the button is still held, so the screen reacts under the finger rather
// than on release.
#define NAV_LONG_PRESS_MS 1000

// A second release within this window of the first makes a double tap. A single
// tap is therefore only reported once this window expires: short enough that
// select/advance still feels immediate, long enough for a comfortable double click.
#define NAV_DOUBLE_TAP_WINDOW_MS 280

// A menu cursor step is a deflection of the left stick's Y axis released within
// this window (see drivers/controls/MenuCursorLogic.h). Holding the stick past it
// scrolls nothing, so resting a thumb on the stick cannot run a menu away.
#define NAV_MENU_TAP_MAX_MS 700

// A Y deflection must stay past its threshold this long before it counts, so a
// single noisy ADC sample (one LOOP_INTERVAL_MS tick) never steps a menu or a value.
#define NAV_GESTURE_MIN_HOLD_MS 40

// Calibration values step once when the left stick's Y axis is pushed, then repeat
// while it is held (see drivers/controls/HeldAxisRepeatLogic.h). The delay keeps a
// quick push to a single step; the interval sets how fast a held stick sweeps.
#define NAV_HOLD_REPEAT_DELAY_MS 400
#define NAV_HOLD_REPEAT_INTERVAL_MS 120
