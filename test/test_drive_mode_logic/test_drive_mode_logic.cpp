#include <unity.h>
#include "comm/ArmingLogic.h"
#include "drivers/controls/DriveModeLogic.h"
#include "drivers/controls/InputConditioningLogic.h"

// Every assertion derives from the config symbols, so the suite survives a
// recalibration of the stick, the rate or the floor.

void setUp() {}
void tearDown() {}

static int throttleCommandFor(int rawThrottle, DriveMode mode) {
    const ThrottleLimit limit = buildThrottleLimitForDriveMode(mode, THROTTLE_RATE, buildReferenceDriveTrain());
    return computeConditionedAxis(rawThrottle, COMMAND_CENTER, THROTTLE_JOY_MIN, THROTTLE_JOY_MAX,
                                  JOY_DEADZONE_Y, THROTTLE_EXPO, limit.ratePerMille, limit.floorPerMille);
}

static int deflectionFor(int rawThrottle, DriveMode mode) {
    const int deflection = throttleCommandFor(rawThrottle, mode) - COMMAND_CENTER;
    return deflection < 0 ? -deflection : deflection;
}

// --- Mode table ---

void test_index_round_trip_covers_every_mode() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        TEST_ASSERT_EQUAL_INT8(index, getIndexOfDriveMode(getDriveModeAtIndex(index)));
    }
}

void test_index_outside_the_list_falls_back_to_slowest() {
    TEST_ASSERT_TRUE(getDriveModeAtIndex(-1) == DriveMode::Turtle);
    TEST_ASSERT_TRUE(getDriveModeAtIndex(DRIVE_MODE_COUNT) == DriveMode::Turtle);
}

void test_caps_come_from_config() {
    TEST_ASSERT_EQUAL(DRIVE_MODE_TURTLE_RATE, getTunedThrottleCapForDriveMode(DriveMode::Turtle));
    TEST_ASSERT_EQUAL(DRIVE_MODE_SUPER_SLOW_RATE, getTunedThrottleCapForDriveMode(DriveMode::SuperSlow));
    TEST_ASSERT_EQUAL(DRIVE_MODE_SLOW_RATE, getTunedThrottleCapForDriveMode(DriveMode::Slow));
    TEST_ASSERT_EQUAL(DRIVE_MODE_AVERAGE_RATE, getTunedThrottleCapForDriveMode(DriveMode::Average));
    TEST_ASSERT_EQUAL(RESPONSE_FULL_SCALE, getTunedThrottleCapForDriveMode(DriveMode::FullPower));
}

void test_caps_increase_with_the_menu_order() {
    for (int8_t index = 1; index < DRIVE_MODE_COUNT; index++) {
        TEST_ASSERT_LESS_THAN(getTunedThrottleCapForDriveMode(getDriveModeAtIndex(index)),
                              getTunedThrottleCapForDriveMode(getDriveModeAtIndex(index - 1)));
    }
}

// A cap at or under the floor would leave the stick nothing to modulate.
void test_every_limited_mode_keeps_range_above_the_floor() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        const ThrottleLimit limit = buildThrottleLimitForDriveMode(getDriveModeAtIndex(index), THROTTLE_RATE, buildReferenceDriveTrain());
        TEST_ASSERT_GREATER_THAN(limit.floorPerMille, limit.ratePerMille);
    }
}

void test_displayed_percent_matches_the_cap() {
    TEST_ASSERT_EQUAL(DRIVE_MODE_SLOW_RATE * 100 / RESPONSE_FULL_SCALE,
                      getDriveModeMaxThrottlePercent(DriveMode::Slow, buildReferenceDriveTrain()));
    TEST_ASSERT_EQUAL(100, getDriveModeMaxThrottlePercent(DriveMode::FullPower, buildReferenceDriveTrain()));
}

void test_every_mode_is_named() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        TEST_ASSERT_NOT_NULL(getDriveModeName(getDriveModeAtIndex(index)));
        TEST_ASSERT_TRUE(getDriveModeName(getDriveModeAtIndex(index))[0] != '\0');
    }
}

// --- Limits ---

// Full Power must stay exactly what the tuned configuration already described, or
// selecting it would not restore the behavior the car was calibrated for.
void test_full_power_is_the_tuned_rate_with_no_floor() {
    const ThrottleLimit limit = buildThrottleLimitForDriveMode(DriveMode::FullPower, THROTTLE_RATE, buildReferenceDriveTrain());
    TEST_ASSERT_EQUAL(THROTTLE_RATE, limit.ratePerMille);
    TEST_ASSERT_EQUAL(RESPONSE_NO_FLOOR, limit.floorPerMille);
}

void test_limited_modes_scale_the_tuned_rate() {
    TEST_ASSERT_EQUAL(THROTTLE_RATE * DRIVE_MODE_SLOW_RATE / RESPONSE_FULL_SCALE,
                      buildThrottleLimitForDriveMode(DriveMode::Slow, THROTTLE_RATE, buildReferenceDriveTrain()).ratePerMille);
    TEST_ASSERT_EQUAL(THROTTLE_RATE * DRIVE_MODE_AVERAGE_RATE / RESPONSE_FULL_SCALE,
                      buildThrottleLimitForDriveMode(DriveMode::Average, THROTTLE_RATE, buildReferenceDriveTrain()).ratePerMille);
}

void test_limited_modes_carry_the_floor() {
    TEST_ASSERT_EQUAL(DRIVE_MODE_THROTTLE_FLOOR,
                      buildThrottleLimitForDriveMode(DriveMode::Slow, THROTTLE_RATE, buildReferenceDriveTrain()).floorPerMille);
    TEST_ASSERT_EQUAL(DRIVE_MODE_THROTTLE_FLOOR,
                      buildThrottleLimitForDriveMode(DriveMode::Average, THROTTLE_RATE, buildReferenceDriveTrain()).floorPerMille);
}

// --- Safety: neutral is neutral in every mode ---

void test_released_stick_is_exactly_center_in_every_mode() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        const DriveMode mode = getDriveModeAtIndex(index);
        for (int raw = COMMAND_CENTER - JOY_DEADZONE_Y;
             raw <= COMMAND_CENTER + JOY_DEADZONE_Y; raw++) {
            TEST_ASSERT_EQUAL(COMMAND_CENTER, throttleCommandFor(raw, mode));
        }
    }
}

void test_center_stays_neutral_for_the_receivers_arming_check() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        TEST_ASSERT_TRUE(isNeutralThrottleCommand(
            throttleCommandFor(COMMAND_CENTER, getDriveModeAtIndex(index))));
    }
}

// --- The point of the floor: the first stick movement actually moves the car ---

void test_first_command_past_the_deadzone_clears_the_arming_band() {
    const int justForward = COMMAND_CENTER + JOY_DEADZONE_Y + 1;
    const int justReverse = COMMAND_CENTER - JOY_DEADZONE_Y - 1;
    TEST_ASSERT_FALSE(isNeutralThrottleCommand(throttleCommandFor(justForward, DriveMode::Turtle)));
    TEST_ASSERT_FALSE(isNeutralThrottleCommand(throttleCommandFor(justReverse, DriveMode::Turtle)));
}

void test_floor_lifts_the_first_command_above_the_unfloored_one() {
    const int justForward = COMMAND_CENTER + JOY_DEADZONE_Y + 1;
    TEST_ASSERT_GREATER_THAN(deflectionFor(justForward, DriveMode::FullPower),
                             deflectionFor(justForward, DriveMode::Slow));
}

// --- The point of the cap: full stick is limited, symmetrically ---

void test_full_stick_is_capped_per_mode() {
    TEST_ASSERT_LESS_THAN(deflectionFor(THROTTLE_JOY_MAX, DriveMode::Average),
                          deflectionFor(THROTTLE_JOY_MAX, DriveMode::Slow));
    TEST_ASSERT_LESS_THAN(deflectionFor(THROTTLE_JOY_MAX, DriveMode::FullPower),
                          deflectionFor(THROTTLE_JOY_MAX, DriveMode::Average));
}

void test_reverse_is_limited_like_forward() {
    TEST_ASSERT_LESS_THAN(deflectionFor(THROTTLE_JOY_MIN, DriveMode::FullPower),
                          deflectionFor(THROTTLE_JOY_MIN, DriveMode::Slow));
}

void test_full_stick_reaches_the_modes_share_of_full_travel() {
    const long fullSpan = deflectionFor(THROTTLE_JOY_MAX, DriveMode::FullPower);
    const long expected = fullSpan * DRIVE_MODE_SLOW_RATE / RESPONSE_FULL_SCALE;
    const long actual = deflectionFor(THROTTLE_JOY_MAX, DriveMode::Slow);
    TEST_ASSERT_INT_WITHIN(2, expected, actual);
}

void test_full_power_matches_the_unlimited_conditioning() {
    for (int raw = THROTTLE_JOY_MIN; raw <= THROTTLE_JOY_MAX; raw += 37) {
        const int unlimited = computeConditionedAxis(raw, COMMAND_CENTER, THROTTLE_JOY_MIN,
                                                     THROTTLE_JOY_MAX, JOY_DEADZONE_Y, THROTTLE_EXPO,
                                                     THROTTLE_RATE, RESPONSE_NO_FLOOR);
        TEST_ASSERT_EQUAL(unlimited, throttleCommandFor(raw, DriveMode::FullPower));
    }
}

void test_command_never_falls_as_the_stick_rises() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        const DriveMode mode = getDriveModeAtIndex(index);
        int previous = throttleCommandFor(THROTTLE_JOY_MIN, mode);
        for (int raw = THROTTLE_JOY_MIN + 1; raw <= THROTTLE_JOY_MAX; raw++) {
            const int current = throttleCommandFor(raw, mode);
            TEST_ASSERT_GREATER_OR_EQUAL(previous, current);
            previous = current;
        }
    }
}

// --- Drive train ---

static DriveTrain withPinion(int pinionTeeth) {
    return DriveTrain{pinionTeeth, DRIVE_MODE_REFERENCE_CELL_COUNT};
}

static void forEveryDriveTrain(void (*check)(const DriveTrain& driveTrain)) {
    for (int cellCount = BATTERY_CAR_CELL_COUNT_MIN; cellCount <= BATTERY_CAR_CELL_COUNT_MAX; cellCount++) {
        for (int pinionTeeth = PINION_TEETH_MIN; pinionTeeth <= PINION_TEETH_MAX; pinionTeeth++) {
            check(DriveTrain{pinionTeeth, cellCount});
        }
    }
}

void test_the_reference_drive_train_leaves_every_cap_as_tuned() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        const DriveMode mode = getDriveModeAtIndex(index);
        TEST_ASSERT_EQUAL(getTunedThrottleCapForDriveMode(mode),
                          getThrottleCapForDriveMode(mode, buildReferenceDriveTrain()));
    }
}

void test_a_smaller_pinion_raises_a_limited_cap_in_proportion() {
    const int smallerPinionTeeth = DRIVE_MODE_REFERENCE_PINION_TEETH * 2 / 3;
    TEST_ASSERT_EQUAL(DRIVE_MODE_TURTLE_RATE * DRIVE_MODE_REFERENCE_PINION_TEETH / smallerPinionTeeth,
                      getThrottleCapForDriveMode(DriveMode::Turtle, withPinion(smallerPinionTeeth)));
}

void test_a_cap_never_exceeds_the_whole_scale() {
    TEST_ASSERT_EQUAL(RESPONSE_FULL_SCALE, getThrottleCapForDriveMode(DriveMode::Average, withPinion(PINION_TEETH_MIN)));
}

void test_a_limited_mode_keeps_its_floor_when_its_cap_reaches_the_whole_scale() {
    const ThrottleLimit limit = buildThrottleLimitForDriveMode(DriveMode::Average, THROTTLE_RATE, withPinion(PINION_TEETH_MIN));
    TEST_ASSERT_EQUAL(DRIVE_MODE_THROTTLE_FLOOR, limit.floorPerMille);
}

void test_a_bigger_battery_lowers_a_limited_cap_in_proportion() {
    const DriveTrain biggerBattery{DRIVE_MODE_REFERENCE_PINION_TEETH, BATTERY_CAR_CELL_COUNT_MAX};
    TEST_ASSERT_EQUAL(DRIVE_MODE_AVERAGE_RATE * DRIVE_MODE_REFERENCE_CELL_COUNT / BATTERY_CAR_CELL_COUNT_MAX,
                      getThrottleCapForDriveMode(DriveMode::Average, biggerBattery));
}

void test_full_power_ignores_the_drive_train() {
    forEveryDriveTrain([](const DriveTrain& driveTrain) {
        const ThrottleLimit limit = buildThrottleLimitForDriveMode(DriveMode::FullPower, THROTTLE_RATE, driveTrain);
        TEST_ASSERT_EQUAL(THROTTLE_RATE, limit.ratePerMille);
        TEST_ASSERT_EQUAL(RESPONSE_NO_FLOOR, limit.floorPerMille);
    });
}

void test_every_drive_train_leaves_every_limited_mode_range_above_the_floor() {
    forEveryDriveTrain([](const DriveTrain& driveTrain) {
        for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
            TEST_ASSERT_GREATER_THAN(DRIVE_MODE_THROTTLE_FLOOR,
                                     getThrottleCapForDriveMode(getDriveModeAtIndex(index), driveTrain));
        }
    });
}

void test_caps_never_decrease_with_the_menu_order_on_any_drive_train() {
    forEveryDriveTrain([](const DriveTrain& driveTrain) {
        for (int8_t index = 1; index < DRIVE_MODE_COUNT; index++) {
            TEST_ASSERT_GREATER_OR_EQUAL(getThrottleCapForDriveMode(getDriveModeAtIndex(index - 1), driveTrain),
                                         getThrottleCapForDriveMode(getDriveModeAtIndex(index), driveTrain));
        }
    });
}

void test_battery_steps_stop_at_the_offered_range() {
    TEST_ASSERT_EQUAL(BATTERY_CAR_CELL_COUNT_MIN, stepCarBatteryCellCount(BATTERY_CAR_CELL_COUNT_MIN, -1));
    TEST_ASSERT_EQUAL(BATTERY_CAR_CELL_COUNT_MAX, stepCarBatteryCellCount(BATTERY_CAR_CELL_COUNT_MAX, 1));
    TEST_ASSERT_EQUAL(BATTERY_CAR_CELL_COUNT_MIN + 1, stepCarBatteryCellCount(BATTERY_CAR_CELL_COUNT_MIN, 1));
}

void test_pinion_steps_stop_at_the_offered_range() {
    TEST_ASSERT_EQUAL(PINION_TEETH_MIN, stepPinionTeeth(PINION_TEETH_MIN, -1));
    TEST_ASSERT_EQUAL(PINION_TEETH_MAX, stepPinionTeeth(PINION_TEETH_MAX, 1));
    TEST_ASSERT_EQUAL(DRIVE_MODE_REFERENCE_PINION_TEETH + 1, stepPinionTeeth(DRIVE_MODE_REFERENCE_PINION_TEETH, 1));
}

int main(int argc, char** argv) {
    UNITY_BEGIN();
    RUN_TEST(test_index_round_trip_covers_every_mode);
    RUN_TEST(test_index_outside_the_list_falls_back_to_slowest);
    RUN_TEST(test_caps_come_from_config);
    RUN_TEST(test_caps_increase_with_the_menu_order);
    RUN_TEST(test_every_limited_mode_keeps_range_above_the_floor);
    RUN_TEST(test_displayed_percent_matches_the_cap);
    RUN_TEST(test_every_mode_is_named);
    RUN_TEST(test_full_power_is_the_tuned_rate_with_no_floor);
    RUN_TEST(test_limited_modes_scale_the_tuned_rate);
    RUN_TEST(test_limited_modes_carry_the_floor);
    RUN_TEST(test_released_stick_is_exactly_center_in_every_mode);
    RUN_TEST(test_center_stays_neutral_for_the_receivers_arming_check);
    RUN_TEST(test_first_command_past_the_deadzone_clears_the_arming_band);
    RUN_TEST(test_floor_lifts_the_first_command_above_the_unfloored_one);
    RUN_TEST(test_full_stick_is_capped_per_mode);
    RUN_TEST(test_reverse_is_limited_like_forward);
    RUN_TEST(test_full_stick_reaches_the_modes_share_of_full_travel);
    RUN_TEST(test_full_power_matches_the_unlimited_conditioning);
    RUN_TEST(test_command_never_falls_as_the_stick_rises);
    RUN_TEST(test_the_reference_drive_train_leaves_every_cap_as_tuned);
    RUN_TEST(test_a_smaller_pinion_raises_a_limited_cap_in_proportion);
    RUN_TEST(test_a_cap_never_exceeds_the_whole_scale);
    RUN_TEST(test_a_limited_mode_keeps_its_floor_when_its_cap_reaches_the_whole_scale);
    RUN_TEST(test_a_bigger_battery_lowers_a_limited_cap_in_proportion);
    RUN_TEST(test_full_power_ignores_the_drive_train);
    RUN_TEST(test_every_drive_train_leaves_every_limited_mode_range_above_the_floor);
    RUN_TEST(test_caps_never_decrease_with_the_menu_order_on_any_drive_train);
    RUN_TEST(test_battery_steps_stop_at_the_offered_range);
    RUN_TEST(test_pinion_steps_stop_at_the_offered_range);
    return UNITY_END();
}
