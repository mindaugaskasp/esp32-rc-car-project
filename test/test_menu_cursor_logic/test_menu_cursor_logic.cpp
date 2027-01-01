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

static MenuCursorState stateWithStickSeenCentred() {
    MenuCursorState state{};
    detectMenuCursorStep(state, STICK_CENTERED, 0);
    return state;
}

static MenuCursorStep stepAfterHolding(MenuCursorState& state, int stick, unsigned long fromMs,
                                       unsigned long heldMs) {
    detectMenuCursorStep(state, stick, fromMs);
    return detectMenuCursorStep(state, stick, fromMs + heldMs);
}

void test_centered_stick_never_steps() {
    MenuCursorState state{};
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 0) == MenuCursorStep::None);
    TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_CENTERED, 500) == MenuCursorStep::None);
}

void test_a_push_up_steps_to_the_previous_row() {
    MenuCursorState state = stateWithStickSeenCentred();
    TEST_ASSERT_TRUE(stepAfterHolding(state, STICK_UP, 10, NAV_GESTURE_MIN_HOLD_MS) == MenuCursorStep::Previous);
}

void test_a_push_down_steps_to_the_next_row() {
    MenuCursorState state = stateWithStickSeenCentred();
    TEST_ASSERT_TRUE(stepAfterHolding(state, STICK_DOWN, 10, NAV_GESTURE_MIN_HOLD_MS) == MenuCursorStep::Next);
}

void test_a_held_stick_keeps_stepping() {
    MenuCursorState state = stateWithStickSeenCentred();
    int stepCount = 0;
    const unsigned long heldMs = NAV_GESTURE_MIN_HOLD_MS + NAV_HOLD_REPEAT_DELAY_MS + 2 * NAV_HOLD_REPEAT_INTERVAL_MS;
    for (unsigned long nowMs = 10; nowMs <= 10 + heldMs; nowMs++) {
        if (detectMenuCursorStep(state, STICK_DOWN, nowMs) == MenuCursorStep::Next) stepCount++;
    }
    TEST_ASSERT_EQUAL(4, stepCount);
}

void test_two_pushes_produce_two_steps() {
    MenuCursorState state = stateWithStickSeenCentred();
    TEST_ASSERT_TRUE(stepAfterHolding(state, STICK_DOWN, 10, NAV_GESTURE_MIN_HOLD_MS) == MenuCursorStep::Next);
    detectMenuCursorStep(state, STICK_CENTERED, 100);
    TEST_ASSERT_TRUE(stepAfterHolding(state, STICK_DOWN, 120, NAV_GESTURE_MIN_HOLD_MS) == MenuCursorStep::Next);
}

// The left stick is the throttle: one still deflected when a list opens must not move it.
void test_a_stick_deflected_when_the_list_opens_is_ignored_until_centred() {
    MenuCursorState state{};
    for (unsigned long nowMs = 0; nowMs <= 2000; nowMs += 20) {
        TEST_ASSERT_TRUE(detectMenuCursorStep(state, STICK_DOWN, nowMs) == MenuCursorStep::None);
    }
    detectMenuCursorStep(state, STICK_CENTERED, 2020);
    TEST_ASSERT_TRUE(stepAfterHolding(state, STICK_DOWN, 2040, NAV_GESTURE_MIN_HOLD_MS) == MenuCursorStep::Next);
}

void test_single_sample_glitch_is_not_a_step() {
    MenuCursorState state = stateWithStickSeenCentred();
    TEST_ASSERT_TRUE(stepAfterHolding(state, STICK_UP, 10, NAV_GESTURE_MIN_HOLD_MS - 1) == MenuCursorStep::None);
}

void test_half_push_is_not_a_step() {
    MenuCursorState state = stateWithStickSeenCentred();
    TEST_ASSERT_TRUE(stepAfterHolding(state, JOY_GESTURE_UP_RAW, 10, 500) == MenuCursorStep::None);
}

// --- Cursor movement ---

void test_step_moves_the_cursor_one_row() {
    TEST_ASSERT_EQUAL_INT8(1, applyMenuCursorStep(0, MenuCursorStep::Next, ITEM_COUNT));
    TEST_ASSERT_EQUAL_INT8(0, applyMenuCursorStep(1, MenuCursorStep::Previous, ITEM_COUNT));
}

void test_no_step_leaves_the_cursor_alone() {
    TEST_ASSERT_EQUAL_INT8(1, applyMenuCursorStep(1, MenuCursorStep::None, ITEM_COUNT));
}

void test_cursor_wraps_at_both_ends() {
    TEST_ASSERT_EQUAL_INT8(ITEM_COUNT - 1, applyMenuCursorStep(0, MenuCursorStep::Previous, ITEM_COUNT));
    TEST_ASSERT_EQUAL_INT8(0, applyMenuCursorStep(static_cast<int8_t>(ITEM_COUNT - 1), MenuCursorStep::Next, ITEM_COUNT));
}

void test_single_row_list_never_moves() {
    TEST_ASSERT_EQUAL_INT8(0, applyMenuCursorStep(0, MenuCursorStep::Next, 1));
}

void test_a_list_that_fits_is_drawn_from_its_first_row() {
    TEST_ASSERT_EQUAL_INT8(0, computeFirstVisibleMenuRow(2, 3, 3));
    TEST_ASSERT_EQUAL_INT8(0, computeFirstVisibleMenuRow(1, 2, 3));
}

void test_a_long_list_keeps_the_cursor_on_the_middle_row() {
    TEST_ASSERT_EQUAL_INT8(1, computeFirstVisibleMenuRow(2, 5, 3));
}

void test_a_long_list_stops_scrolling_at_both_ends() {
    TEST_ASSERT_EQUAL_INT8(0, computeFirstVisibleMenuRow(0, 5, 3));
    TEST_ASSERT_EQUAL_INT8(2, computeFirstVisibleMenuRow(3, 5, 3));
    TEST_ASSERT_EQUAL_INT8(2, computeFirstVisibleMenuRow(4, 5, 3));
}

int main(int argc, char** argv) {
    UNITY_BEGIN();
    RUN_TEST(test_centered_stick_never_steps);
    RUN_TEST(test_a_push_up_steps_to_the_previous_row);
    RUN_TEST(test_a_push_down_steps_to_the_next_row);
    RUN_TEST(test_a_held_stick_keeps_stepping);
    RUN_TEST(test_two_pushes_produce_two_steps);
    RUN_TEST(test_a_stick_deflected_when_the_list_opens_is_ignored_until_centred);
    RUN_TEST(test_single_sample_glitch_is_not_a_step);
    RUN_TEST(test_half_push_is_not_a_step);
    RUN_TEST(test_step_moves_the_cursor_one_row);
    RUN_TEST(test_no_step_leaves_the_cursor_alone);
    RUN_TEST(test_cursor_wraps_at_both_ends);
    RUN_TEST(test_single_row_list_never_moves);
    RUN_TEST(test_a_list_that_fits_is_drawn_from_its_first_row);
    RUN_TEST(test_a_long_list_keeps_the_cursor_on_the_middle_row);
    RUN_TEST(test_a_long_list_stops_scrolling_at_both_ends);
    return UNITY_END();
}
