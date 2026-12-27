#include <unity.h>
#include "ui/calibration/ThrottleTestLogic.h"

static const ThrottleLimit FULL_POWER =
    throttleLimitForDriveMode(DriveMode::FullPower, RESPONSE_FULL_SCALE, DRIVE_MODE_REFERENCE_PINION_TEETH);
static const ThrottleLimit SLOW =
    throttleLimitForDriveMode(DriveMode::Slow, RESPONSE_FULL_SCALE, DRIVE_MODE_REFERENCE_PINION_TEETH);

void setUp() {}
void tearDown() {}

void test_stick_up_steps_forward_and_down_steps_back() {
    TEST_ASSERT_EQUAL(THROTTLE_TEST_STEP_PERCENT, stepThrottleTestPercent(0, HELD_AXIS_UP));
    TEST_ASSERT_EQUAL(-THROTTLE_TEST_STEP_PERCENT, stepThrottleTestPercent(0, HELD_AXIS_DOWN));
    TEST_ASSERT_EQUAL(0, stepThrottleTestPercent(0, HELD_AXIS_NONE));
}

void test_level_clamps_at_both_ends() {
    TEST_ASSERT_EQUAL(THROTTLE_TEST_MAX_PERCENT,
                      stepThrottleTestPercent(THROTTLE_TEST_MAX_PERCENT, HELD_AXIS_UP));
    TEST_ASSERT_EQUAL(-THROTTLE_TEST_MAX_PERCENT,
                      stepThrottleTestPercent(-THROTTLE_TEST_MAX_PERCENT, HELD_AXIS_DOWN));
}

void test_zero_level_is_neutral_even_with_a_floor() {
    TEST_ASSERT_EQUAL(COMMAND_CENTER, computeThrottleTestCommand(0, 0, SLOW));
}

void test_full_level_in_full_power_reaches_wire_ends() {
    TEST_ASSERT_EQUAL(COMMAND_MAX, computeThrottleTestCommand(THROTTLE_TEST_MAX_PERCENT, 0, FULL_POWER));
    TEST_ASSERT_EQUAL(COMMAND_MIN, computeThrottleTestCommand(-THROTTLE_TEST_MAX_PERCENT, 0, FULL_POWER));
}

void test_slow_mode_caps_full_level() {
    const int capped = computeThrottleTestCommand(THROTTLE_TEST_MAX_PERCENT, 0, SLOW);
    TEST_ASSERT_LESS_THAN(COMMAND_MAX, capped);
    TEST_ASSERT_GREATER_THAN(COMMAND_CENTER, capped);
}

void test_levels_rise_monotonically() {
    int previous = COMMAND_CENTER;
    for (int level = THROTTLE_TEST_STEP_PERCENT; level <= THROTTLE_TEST_MAX_PERCENT;
         level += THROTTLE_TEST_STEP_PERCENT) {
        const int command = computeThrottleTestCommand(level, 0, FULL_POWER);
        TEST_ASSERT_GREATER_THAN(previous, command);
        previous = command;
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_stick_up_steps_forward_and_down_steps_back);
    RUN_TEST(test_level_clamps_at_both_ends);
    RUN_TEST(test_zero_level_is_neutral_even_with_a_floor);
    RUN_TEST(test_full_level_in_full_power_reaches_wire_ends);
    RUN_TEST(test_slow_mode_caps_full_level);
    RUN_TEST(test_levels_rise_monotonically);
    return UNITY_END();
}
