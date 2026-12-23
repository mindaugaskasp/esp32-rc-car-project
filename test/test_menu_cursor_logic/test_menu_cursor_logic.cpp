#include <unity.h>
#include "drivers/controls/MenuCursorLogic.h"

// Stick positions are taken from the gesture thresholds in config, so retuning
// them cannot silently invalidate the suite.
static const int STICK_UP = ADC_MAX_RAW;
static const int STICK_DOWN = 0;
static const int STICK_CENTERED = ADC_MIDPOINT_RAW;
static const int8_t ITEM_COUNT = 3;

void setUp() {}
void tearDown() {}

// --- Step detection ---

void test_centered_stick_never_steps() {
    MenuCursorState state{};
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 0) == MenuCursorStep::None);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 500) == MenuCursorStep::None);
}

void test_up_tap_steps_to_the_previous_row_on_release() {
    MenuCursorState state{};
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_UP, 10) == MenuCursorStep::None);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 100) == MenuCursorStep::Previous);
}

void test_down_tap_steps_to_the_next_row_on_release() {
    MenuCursorState state{};
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_DOWN, 10) == MenuCursorStep::None);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 100) == MenuCursorStep::Next);
}

void test_held_stick_does_not_repeat() {
    MenuCursorState state{};
    detectMenuCursorStep(state, STICK_DOWN, 0);
    for (unsigned long nowMs = 20; nowMs <= 2000; nowMs += 20) {
        TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_DOWN, nowMs) == MenuCursorStep::None);
    }
}

// Releasing a stick that was held past the window is a deliberate rest, not a tap.
void test_release_after_the_window_is_not_a_step() {
    MenuCursorState state{};
    detectMenuCursorStep(state, STICK_UP, 0);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, NAV_MENU_TAP_MAX_MS)
                     == MenuCursorStep::None);
}

void test_two_taps_produce_two_steps() {
    MenuCursorState state{};
    detectMenuCursorStep(state, STICK_DOWN, 0);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 50) == MenuCursorStep::Next);
    detectMenuCursorStep(state, STICK_DOWN, 100);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 150) == MenuCursorStep::Next);
}

void test_a_reset_state_ignores_a_stick_already_deflected() {
    MenuCursorState state{};
    detectMenuCursorStep(state, STICK_DOWN, 0);
    state = MenuCursorState{};
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 10) == MenuCursorStep::None);
}

// --- Cursor movement ---

void test_step_moves_the_cursor_one_row() {
    TEST_ASSERT_EQUAL_INT8(1, applyMenuCursorStep(0, MenuCursorStep::Next, ITEM_COUNT));
    TEST_ASSERT_EQUAL_INT8(0, applyMenuCursorStep(1, MenuCursorStep::Previous, ITEM_COUNT));
}

void test_no_step_leaves_the_cursor_alone() {
    TEST_ASSERT_EQUAL_INT8(1, applyMenuCursorStep(1, MenuCursorStep::None, ITEM_COUNT));
}

void test_cursor_clamps_at_both_ends_without_wrapping() {
    TEST_ASSERT_EQUAL_INT8(0, applyMenuCursorStep(0, MenuCursorStep::Previous, ITEM_COUNT));
    TEST_ASSERT_EQUAL_INT8(static_cast<int8_t>(ITEM_COUNT - 1),
                           applyMenuCursorStep(static_cast<int8_t>(ITEM_COUNT - 1),
                                               MenuCursorStep::Next, ITEM_COUNT));
}

void test_single_row_list_never_moves() {
    TEST_ASSERT_EQUAL_INT8(0, applyMenuCursorStep(0, MenuCursorStep::Next, 1));
}

void test_single_sample_glitch_is_not_a_step() {
    MenuCursorState state{};
    detectMenuCursorStep(state, STICK_UP, 0);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, NAV_GESTURE_MIN_HOLD_MS - 1)
                     == MenuCursorStep::None);
}

void test_half_push_is_not_a_step() {
    MenuCursorState state{};
    detectMenuCursorStep(state, JOY_GESTURE_UP_RAW, 0);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 100) == MenuCursorStep::None);
}

void test_a_list_that_fits_is_drawn_from_its_first_row() {
    TEST_ASSERT_EQUAL_INT8(0, firstVisibleMenuRow(2, 3, 3));
    TEST_ASSERT_EQUAL_INT8(0, firstVisibleMenuRow(1, 2, 3));
}

void test_a_long_list_keeps_the_cursor_on_the_middle_row() {
    TEST_ASSERT_EQUAL_INT8(1, firstVisibleMenuRow(2, 5, 3));
}

void test_a_long_list_stops_scrolling_at_both_ends() {
    TEST_ASSERT_EQUAL_INT8(0, firstVisibleMenuRow(0, 5, 3));
    TEST_ASSERT_EQUAL_INT8(2, firstVisibleMenuRow(3, 5, 3));
    TEST_ASSERT_EQUAL_INT8(2, firstVisibleMenuRow(4, 5, 3));
}

int main(int argc, char** argv) {
    UNITY_BEGIN();
    RUN_TEST(test_centered_stick_never_steps);
    RUN_TEST(test_up_tap_steps_to_the_previous_row_on_release);
    RUN_TEST(test_down_tap_steps_to_the_next_row_on_release);
    RUN_TEST(test_held_stick_does_not_repeat);
    RUN_TEST(test_release_after_the_window_is_not_a_step);
    RUN_TEST(test_two_taps_produce_two_steps);
    RUN_TEST(test_a_reset_state_ignores_a_stick_already_deflected);
    RUN_TEST(test_step_moves_the_cursor_one_row);
    RUN_TEST(test_no_step_leaves_the_cursor_alone);
    RUN_TEST(test_cursor_clamps_at_both_ends_without_wrapping);
    RUN_TEST(test_single_row_list_never_moves);
    RUN_TEST(test_single_sample_glitch_is_not_a_step);
    RUN_TEST(test_half_push_is_not_a_step);
    RUN_TEST(test_a_list_that_fits_is_drawn_from_its_first_row);
    RUN_TEST(test_a_long_list_keeps_the_cursor_on_the_middle_row);
    RUN_TEST(test_a_long_list_stops_scrolling_at_both_ends);
    return UNITY_END();
}
