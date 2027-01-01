#include <initializer_list>
#include <stdlib.h>
#include <unity.h>
#include "ui/calibration/ServoCalibrationLogic.h"

void setUp() {}
void tearDown() {}

void test_step_exceeds_receiver_deadband() {
    TEST_ASSERT_GREATER_THAN(SERVO_DEADBAND_MICROS, SERVO_CALIBRATION_STEP_MICROS);
}

void test_step_moves_by_one_step_each_way() {
    TEST_ASSERT_EQUAL(SERVO_CALIBRATION_STEP_MICROS, stepServoTrimMicros(0, 1));
    TEST_ASSERT_EQUAL(-SERVO_CALIBRATION_STEP_MICROS, stepServoTrimMicros(0, -1));
}

void test_trim_reaches_past_steering_travel() {
    int trim = 0;
    while (trim <= SERVO_DEFAULT_TRAVEL_MICROS) trim = stepServoTrimMicros(trim, 1);
    TEST_ASSERT_GREATER_THAN(SERVO_DEFAULT_TRAVEL_MICROS, trim);
}

void test_trim_stops_only_at_servo_pulse_range() {
    TEST_ASSERT_EQUAL(SERVO_TRIM_MAX_MICROS, stepServoTrimMicros(SERVO_TRIM_MAX_MICROS, 1));
    TEST_ASSERT_EQUAL(SERVO_TRIM_MIN_MICROS, stepServoTrimMicros(SERVO_TRIM_MIN_MICROS, -1));
}

void test_travel_steps_wider_and_narrower() {
    const int travel = SERVO_DEFAULT_TRAVEL_MICROS;
    TEST_ASSERT_EQUAL(travel + SERVO_CALIBRATION_STEP_MICROS, stepServoTravelMicros(travel, 1, SERVO_TRAVEL_MAX_MICROS));
    TEST_ASSERT_EQUAL(travel - SERVO_CALIBRATION_STEP_MICROS, stepServoTravelMicros(travel, -1, SERVO_TRAVEL_MAX_MICROS));
}

void test_travel_can_be_widened_past_the_default() {
    int travel = SERVO_DEFAULT_TRAVEL_MICROS;
    for (int step = 0; step < 3; step++) travel = stepServoTravelMicros(travel, 1, SERVO_TRAVEL_MAX_MICROS);
    TEST_ASSERT_GREATER_THAN(SERVO_DEFAULT_TRAVEL_MICROS, travel);
}

void test_travel_stops_at_its_bounds() {
    TEST_ASSERT_EQUAL(SERVO_TRAVEL_MAX_MICROS, stepServoTravelMicros(SERVO_TRAVEL_MAX_MICROS, 1, SERVO_TRAVEL_MAX_MICROS));
    TEST_ASSERT_EQUAL(SERVO_TRAVEL_MIN_MICROS, stepServoTravelMicros(SERVO_TRAVEL_MIN_MICROS, -1, SERVO_TRAVEL_MAX_MICROS));
}

// The shown travel must not count on while the servo already stands at its pulse limit.
void test_every_travel_step_moves_the_servo() {
    for (const int trim : {-300, 0, 300}) {
        for (const bool isReversed : {false, true}) {
            for (const bool isLeft : {false, true}) {
                ServoCalibration calibration{trim, SERVO_DEFAULT_TRAVEL_MICROS, SERVO_DEFAULT_TRAVEL_MICROS, isReversed};
                int& travel = isLeft ? calibration.leftTravelMicros : calibration.rightTravelMicros;
                const int command = isLeft ? COMMAND_MIN : COMMAND_MAX;
                const int largest = computeLargestTravelMicros(calibration, isLeft);
                while (travel < largest) {
                    const int shownBefore = travel;
                    const int pulseBefore = computeServoMicros(command, calibration);
                    travel = stepServoTravelMicros(travel, 1, largest);
                    TEST_ASSERT_EQUAL(travel - shownBefore, abs(computeServoMicros(command, calibration) - pulseBefore));
                }
            }
        }
    }
}

void test_swapping_direction_keeps_each_limit_on_its_physical_stop() {
    const ServoCalibration original{30, 120, 200, false};
    const ServoCalibration swapped = buildSwappedSteeringCalibration(original);
    TEST_ASSERT_TRUE(swapped.isDirectionReversed);
    TEST_ASSERT_EQUAL(original.trimMicros, swapped.trimMicros);
    TEST_ASSERT_EQUAL(computeServoMicros(COMMAND_MIN, original), computeServoMicros(COMMAND_MAX, swapped));
    TEST_ASSERT_EQUAL(computeServoMicros(COMMAND_MAX, original), computeServoMicros(COMMAND_MIN, swapped));
}

void test_swapping_direction_twice_restores_the_calibration() {
    const ServoCalibration original{30, 120, 200, false};
    const ServoCalibration restored = buildSwappedSteeringCalibration(buildSwappedSteeringCalibration(original));
    TEST_ASSERT_FALSE(restored.isDirectionReversed);
    TEST_ASSERT_EQUAL(original.leftTravelMicros, restored.leftTravelMicros);
    TEST_ASSERT_EQUAL(original.rightTravelMicros, restored.rightTravelMicros);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_step_exceeds_receiver_deadband);
    RUN_TEST(test_step_moves_by_one_step_each_way);
    RUN_TEST(test_trim_reaches_past_steering_travel);
    RUN_TEST(test_trim_stops_only_at_servo_pulse_range);
    RUN_TEST(test_travel_steps_wider_and_narrower);
    RUN_TEST(test_travel_can_be_widened_past_the_default);
    RUN_TEST(test_travel_stops_at_its_bounds);
    RUN_TEST(test_every_travel_step_moves_the_servo);
    RUN_TEST(test_swapping_direction_keeps_each_limit_on_its_physical_stop);
    RUN_TEST(test_swapping_direction_twice_restores_the_calibration);
    return UNITY_END();
}
