#include <unity.h>
#include "drivers/controls/HeldAxisRepeatLogic.h"

static const int UP = JOY_GESTURE_UP_RAW + 1;
static const int DOWN = JOY_GESTURE_DOWN_RAW - 1;
static const int REST = ADC_MIDPOINT_RAW;

void setUp() {}
void tearDown() {}

void test_push_steps_once_held_past_minimum() {
    HeldAxisRepeatState state{};
    TEST_ASSERT_EQUAL(HELD_AXIS_NONE, detectHeldAxisStep(state, UP, 0));
    TEST_ASSERT_EQUAL(HELD_AXIS_NONE, detectHeldAxisStep(state, UP, NAV_GESTURE_MIN_HOLD_MS - 1));
    TEST_ASSERT_EQUAL(HELD_AXIS_UP, detectHeldAxisStep(state, UP, NAV_GESTURE_MIN_HOLD_MS));
}

void test_single_sample_glitch_never_steps() {
    HeldAxisRepeatState state{};
    TEST_ASSERT_EQUAL(HELD_AXIS_NONE, detectHeldAxisStep(state, UP, 0));
    TEST_ASSERT_EQUAL(HELD_AXIS_NONE, detectHeldAxisStep(state, REST, 20));
    TEST_ASSERT_EQUAL(HELD_AXIS_NONE, detectHeldAxisStep(state, REST, 1000));
}

void test_rest_never_steps() {
    HeldAxisRepeatState state{};
    for (unsigned long now = 0; now < 2000; now += 20) {
        TEST_ASSERT_EQUAL(HELD_AXIS_NONE, detectHeldAxisStep(state, REST, now));
    }
}

void test_hold_waits_for_delay_then_repeats_at_interval() {
    HeldAxisRepeatState state{};
    detectHeldAxisStep(state, UP, 0);
    detectHeldAxisStep(state, UP, NAV_GESTURE_MIN_HOLD_MS);
    const unsigned long firstRepeat = NAV_GESTURE_MIN_HOLD_MS + NAV_HOLD_REPEAT_DELAY_MS;
    TEST_ASSERT_EQUAL(HELD_AXIS_NONE, detectHeldAxisStep(state, UP, firstRepeat - 1));
    TEST_ASSERT_EQUAL(HELD_AXIS_UP, detectHeldAxisStep(state, UP, firstRepeat));
    const unsigned long secondRepeat = firstRepeat + NAV_HOLD_REPEAT_INTERVAL_MS;
    TEST_ASSERT_EQUAL(HELD_AXIS_NONE, detectHeldAxisStep(state, UP, secondRepeat - 1));
    TEST_ASSERT_EQUAL(HELD_AXIS_UP, detectHeldAxisStep(state, UP, secondRepeat));
}

void test_release_and_push_again_starts_over() {
    HeldAxisRepeatState state{};
    detectHeldAxisStep(state, UP, 0);
    detectHeldAxisStep(state, UP, NAV_GESTURE_MIN_HOLD_MS);
    detectHeldAxisStep(state, REST, 100);
    detectHeldAxisStep(state, UP, 120);
    TEST_ASSERT_EQUAL(HELD_AXIS_UP, detectHeldAxisStep(state, UP, 120 + NAV_GESTURE_MIN_HOLD_MS));
}

void test_swinging_straight_to_down_steps_down() {
    HeldAxisRepeatState state{};
    detectHeldAxisStep(state, UP, 0);
    detectHeldAxisStep(state, DOWN, 20);
    TEST_ASSERT_EQUAL(HELD_AXIS_DOWN, detectHeldAxisStep(state, DOWN, 20 + NAV_GESTURE_MIN_HOLD_MS));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_push_steps_once_held_past_minimum);
    RUN_TEST(test_single_sample_glitch_never_steps);
    RUN_TEST(test_rest_never_steps);
    RUN_TEST(test_hold_waits_for_delay_then_repeats_at_interval);
    RUN_TEST(test_release_and_push_again_starts_over);
    RUN_TEST(test_swinging_straight_to_down_steps_down);
    return UNITY_END();
}
