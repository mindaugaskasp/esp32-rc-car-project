#include <unity.h>
#include "drivers/servo/ServoLogic.h"

// Assertions reference config symbols, so they hold whatever the tuned values are.

static const int LEFT_TRAVEL = SERVO_DEFAULT_TRAVEL_MICROS;
static const int RIGHT_TRAVEL = SERVO_DEFAULT_TRAVEL_MICROS * 2;
static const ServoCalibration NO_TRIM{0, LEFT_TRAVEL, RIGHT_TRAVEL, false};
static const int LEFT_STOP = SERVO_NEUTRAL_MICROS - LEFT_TRAVEL;
static const int RIGHT_STOP = SERVO_NEUTRAL_MICROS + RIGHT_TRAVEL;

static ServoCalibration trimmedBy(int trimMicros) {
    return ServoCalibration{trimMicros, LEFT_TRAVEL, RIGHT_TRAVEL, false};
}

void setUp() {}
void tearDown() {}

void test_center_command_returns_neutral_without_trim() {
    TEST_ASSERT_EQUAL(SERVO_NEUTRAL_MICROS, computeServoMicros(COMMAND_CENTER, NO_TRIM));
}

void test_just_right_of_center_exceeds_center() {
    TEST_ASSERT_GREATER_THAN(SERVO_NEUTRAL_MICROS, computeServoMicros(COMMAND_CENTER + 50, NO_TRIM));
}

void test_just_left_of_center_below_center() {
    TEST_ASSERT_LESS_THAN(SERVO_NEUTRAL_MICROS, computeServoMicros(COMMAND_CENTER - 50, NO_TRIM));
}

void test_full_commands_reach_travel_stops() {
    TEST_ASSERT_EQUAL(RIGHT_STOP, computeServoMicros(COMMAND_MAX, NO_TRIM));
    TEST_ASSERT_EQUAL(LEFT_STOP, computeServoMicros(COMMAND_MIN, NO_TRIM));
}

void test_out_of_range_commands_clamp() {
    TEST_ASSERT_EQUAL(computeServoMicros(COMMAND_MIN, NO_TRIM), computeServoMicros(-100, NO_TRIM));
    TEST_ASSERT_EQUAL(computeServoMicros(COMMAND_MAX, NO_TRIM), computeServoMicros(5000, NO_TRIM));
}

void test_trim_moves_center_beyond_steering_travel() {
    const int trim = SERVO_DEFAULT_TRAVEL_MICROS * 3;
    TEST_ASSERT_EQUAL(SERVO_NEUTRAL_MICROS + trim, computeServoMicros(COMMAND_CENTER, trimmedBy(trim)));
}

void test_travel_follows_trimmed_center() {
    const int trim = -SERVO_DEFAULT_TRAVEL_MICROS * 2;
    const int center = SERVO_NEUTRAL_MICROS + trim;
    TEST_ASSERT_EQUAL(center + RIGHT_TRAVEL, computeServoMicros(COMMAND_MAX, trimmedBy(trim)));
    TEST_ASSERT_EQUAL(center - LEFT_TRAVEL, computeServoMicros(COMMAND_MIN, trimmedBy(trim)));
}

void test_extreme_trim_saturates_at_pulse_range() {
    TEST_ASSERT_EQUAL(SERVO_PULSE_MAX_MICROS, computeServoMicros(COMMAND_MAX, trimmedBy(SERVO_TRIM_MAX_MICROS)));
    TEST_ASSERT_EQUAL(SERVO_PULSE_MIN_MICROS, computeServoMicros(COMMAND_MIN, trimmedBy(SERVO_TRIM_MIN_MICROS)));
    TEST_ASSERT_EQUAL(SERVO_PULSE_MAX_MICROS, computeServoCenterMicros(SERVO_TRIM_MAX_MICROS * 2));
}

void test_each_side_scales_to_its_own_travel() {
    const int halfLeft = COMMAND_CENTER - (COMMAND_CENTER - COMMAND_MIN) / 2;
    const int halfRight = COMMAND_CENTER + (COMMAND_MAX - COMMAND_CENTER) / 2;
    TEST_ASSERT_INT_WITHIN(1, SERVO_NEUTRAL_MICROS - LEFT_TRAVEL / 2, computeServoMicros(halfLeft, NO_TRIM));
    TEST_ASSERT_INT_WITHIN(1, SERVO_NEUTRAL_MICROS + RIGHT_TRAVEL / 2, computeServoMicros(halfRight, NO_TRIM));
}

void test_reversed_direction_mirrors_the_pulse_and_keeps_each_sides_travel() {
    const ServoCalibration reversed{0, LEFT_TRAVEL, RIGHT_TRAVEL, true};
    TEST_ASSERT_EQUAL(SERVO_NEUTRAL_MICROS + LEFT_TRAVEL, computeServoMicros(COMMAND_MIN, reversed));
    TEST_ASSERT_EQUAL(SERVO_NEUTRAL_MICROS - RIGHT_TRAVEL, computeServoMicros(COMMAND_MAX, reversed));
    TEST_ASSERT_EQUAL(SERVO_NEUTRAL_MICROS, computeServoMicros(COMMAND_CENTER, reversed));
}

void test_default_calibration_uses_the_configured_travel() {
    const ServoCalibration calibration = defaultServoCalibration();
    TEST_ASSERT_EQUAL(SERVO_DEFAULT_TRIM_MICROS, calibration.trimMicros);
    TEST_ASSERT_EQUAL(SERVO_DEFAULT_TRAVEL_MICROS, calibration.leftTravelMicros);
    TEST_ASSERT_EQUAL(SERVO_DEFAULT_TRAVEL_MICROS, calibration.rightTravelMicros);
    TEST_ASSERT_EQUAL(SERVO_DEFAULT_DIRECTION_REVERSED, calibration.isDirectionReversed);
}

void test_sanitising_bounds_trim_and_travel() {
    const ServoCalibration cleaned = sanitizedServoCalibration(
        ServoCalibration{SERVO_TRIM_MAX_MICROS + 1000, 0, SERVO_TRAVEL_MAX_MICROS + 1000, true});
    TEST_ASSERT_TRUE(cleaned.isDirectionReversed);
    TEST_ASSERT_EQUAL(SERVO_TRIM_MAX_MICROS, cleaned.trimMicros);
    TEST_ASSERT_EQUAL(SERVO_TRAVEL_MIN_MICROS, cleaned.leftTravelMicros);
    TEST_ASSERT_EQUAL(SERVO_TRAVEL_MAX_MICROS, cleaned.rightTravelMicros);
}

void test_twitch_stays_inside_the_narrower_side() {
    const int narrow = SERVO_TRAVEL_MIN_MICROS;
    TEST_ASSERT_EQUAL(narrow, computeServoTwitchOffsetMicros(ServoCalibration{0, narrow, SERVO_TRAVEL_MAX_MICROS, false}));
    TEST_ASSERT_EQUAL(narrow, computeServoTwitchOffsetMicros(ServoCalibration{0, SERVO_TRAVEL_MAX_MICROS, narrow, false}));
    TEST_ASSERT_EQUAL(SERVO_TWITCH_OFFSET_MICROS, computeServoTwitchOffsetMicros(
        ServoCalibration{0, SERVO_TRAVEL_MAX_MICROS, SERVO_TRAVEL_MAX_MICROS, false}));
}

void test_output_monotonically_non_decreasing() {
    int previous = computeServoMicros(COMMAND_MIN, NO_TRIM);
    for (int command = COMMAND_MIN + 1; command <= COMMAND_MAX; command++) {
        const int current = computeServoMicros(command, NO_TRIM);
        TEST_ASSERT_GREATER_OR_EQUAL(previous, current);
        previous = current;
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_center_command_returns_neutral_without_trim);
    RUN_TEST(test_just_right_of_center_exceeds_center);
    RUN_TEST(test_just_left_of_center_below_center);
    RUN_TEST(test_full_commands_reach_travel_stops);
    RUN_TEST(test_out_of_range_commands_clamp);
    RUN_TEST(test_trim_moves_center_beyond_steering_travel);
    RUN_TEST(test_travel_follows_trimmed_center);
    RUN_TEST(test_extreme_trim_saturates_at_pulse_range);
    RUN_TEST(test_each_side_scales_to_its_own_travel);
    RUN_TEST(test_reversed_direction_mirrors_the_pulse_and_keeps_each_sides_travel);
    RUN_TEST(test_default_calibration_uses_the_configured_travel);
    RUN_TEST(test_sanitising_bounds_trim_and_travel);
    RUN_TEST(test_twitch_stays_inside_the_narrower_side);
    RUN_TEST(test_output_monotonically_non_decreasing);
    return UNITY_END();
}
