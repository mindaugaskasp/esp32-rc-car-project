#include <unity.h>
#include "comm/ArmingLogic.h"
#include "drivers/controls/DriveModeLogic.h"
#include "drivers/controls/InputConditioningLogic.h"

// Every assertion derives from the config symbols, so the suite survives a
// recalibration of the stick, the rate or the floor.

void setUp() {}
void tearDown() {}

static int throttleCommandFor(int rawThrottle, DriveMode mode) {
    const ThrottleLimit limit = throttleLimitForDriveMode(mode, THROTTLE_RATE);
    return conditionAxis(rawThrottle, COMMAND_CENTER, THROTTLE_JOY_MIN, THROTTLE_JOY_MAX,
                         JOY_DEADZONE_Y, THROTTLE_EXPO, limit.ratePerMille, limit.floorPerMille);
}

static int deflectionFor(int rawThrottle, DriveMode mode) {
    const int deflection = throttleCommandFor(rawThrottle, mode) - COMMAND_CENTER;
    return deflection < 0 ? -deflection : deflection;
}

// --- Mode table ---

void test_index_round_trip_covers_every_mode() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        TEST_ASSERT_EQUAL_INT8(index, indexOfDriveMode(driveModeAtIndex(index)));
    }
}

void test_index_outside_the_list_falls_back_to_slowest() {
    TEST_ASSERT_TRUE(driveModeAtIndex(-1) == DriveMode::Turtle);
    TEST_ASSERT_TRUE(driveModeAtIndex(DRIVE_MODE_COUNT) == DriveMode::Turtle);
}

void test_caps_come_from_config() {
    TEST_ASSERT_EQUAL(DRIVE_MODE_TURTLE_RATE, throttleCapForDriveMode(DriveMode::Turtle));
    TEST_ASSERT_EQUAL(DRIVE_MODE_SUPER_SLOW_RATE, throttleCapForDriveMode(DriveMode::SuperSlow));
    TEST_ASSERT_EQUAL(DRIVE_MODE_SLOW_RATE, throttleCapForDriveMode(DriveMode::Slow));
    TEST_ASSERT_EQUAL(DRIVE_MODE_AVERAGE_RATE, throttleCapForDriveMode(DriveMode::Average));
    TEST_ASSERT_EQUAL(RESPONSE_FULL_SCALE, throttleCapForDriveMode(DriveMode::FullPower));
}

void test_caps_increase_with_the_menu_order() {
    for (int8_t index = 1; index < DRIVE_MODE_COUNT; index++) {
        TEST_ASSERT_LESS_THAN(throttleCapForDriveMode(driveModeAtIndex(index)),
                              throttleCapForDriveMode(driveModeAtIndex(index - 1)));
    }
}

// A cap at or under the floor would leave the stick nothing to modulate.
void test_every_limited_mode_keeps_range_above_the_floor() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        const ThrottleLimit limit = throttleLimitForDriveMode(driveModeAtIndex(index), THROTTLE_RATE);
        TEST_ASSERT_GREATER_THAN(limit.floorPerMille, limit.ratePerMille);
    }
}

void test_displayed_percent_matches_the_cap() {
    TEST_ASSERT_EQUAL(DRIVE_MODE_SLOW_RATE * 100 / RESPONSE_FULL_SCALE,
                      driveModeMaxThrottlePercent(DriveMode::Slow));
    TEST_ASSERT_EQUAL(100, driveModeMaxThrottlePercent(DriveMode::FullPower));
}

void test_every_mode_is_named() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        TEST_ASSERT_NOT_NULL(driveModeName(driveModeAtIndex(index)));
        TEST_ASSERT_TRUE(driveModeName(driveModeAtIndex(index))[0] != '\0');
    }
}

// --- Limits ---

// Full Power must stay exactly what the tuned configuration already described, or
// selecting it would not restore the behavior the car was calibrated for.
void test_full_power_is_the_tuned_rate_with_no_floor() {
    const ThrottleLimit limit = throttleLimitForDriveMode(DriveMode::FullPower, THROTTLE_RATE);
    TEST_ASSERT_EQUAL(THROTTLE_RATE, limit.ratePerMille);
    TEST_ASSERT_EQUAL(RESPONSE_NO_FLOOR, limit.floorPerMille);
}

void test_limited_modes_scale_the_tuned_rate() {
    TEST_ASSERT_EQUAL(THROTTLE_RATE * DRIVE_MODE_SLOW_RATE / RESPONSE_FULL_SCALE,
                      throttleLimitForDriveMode(DriveMode::Slow, THROTTLE_RATE).ratePerMille);
    TEST_ASSERT_EQUAL(THROTTLE_RATE * DRIVE_MODE_AVERAGE_RATE / RESPONSE_FULL_SCALE,
                      throttleLimitForDriveMode(DriveMode::Average, THROTTLE_RATE).ratePerMille);
}

void test_limited_modes_carry_the_floor() {
    TEST_ASSERT_EQUAL(DRIVE_MODE_THROTTLE_FLOOR,
                      throttleLimitForDriveMode(DriveMode::Slow, THROTTLE_RATE).floorPerMille);
    TEST_ASSERT_EQUAL(DRIVE_MODE_THROTTLE_FLOOR,
                      throttleLimitForDriveMode(DriveMode::Average, THROTTLE_RATE).floorPerMille);
}

// --- Safety: neutral is neutral in every mode ---

void test_released_stick_is_exactly_center_in_every_mode() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        const DriveMode mode = driveModeAtIndex(index);
        for (int raw = COMMAND_CENTER - JOY_DEADZONE_Y;
             raw <= COMMAND_CENTER + JOY_DEADZONE_Y; raw++) {
            TEST_ASSERT_EQUAL(COMMAND_CENTER, throttleCommandFor(raw, mode));
        }
    }
}

void test_center_stays_neutral_for_the_receivers_arming_check() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        TEST_ASSERT_TRUE(isNeutralThrottleCommand(
            throttleCommandFor(COMMAND_CENTER, driveModeAtIndex(index))));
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
        const int unlimited = conditionAxis(raw, COMMAND_CENTER, THROTTLE_JOY_MIN,
                                            THROTTLE_JOY_MAX, JOY_DEADZONE_Y, THROTTLE_EXPO,
                                            THROTTLE_RATE, RESPONSE_NO_FLOOR);
        TEST_ASSERT_EQUAL(unlimited, throttleCommandFor(raw, DriveMode::FullPower));
    }
}

void test_command_never_falls_as_the_stick_rises() {
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        const DriveMode mode = driveModeAtIndex(index);
        int previous = throttleCommandFor(THROTTLE_JOY_MIN, mode);
        for (int raw = THROTTLE_JOY_MIN + 1; raw <= THROTTLE_JOY_MAX; raw++) {
            const int current = throttleCommandFor(raw, mode);
            TEST_ASSERT_GREATER_OR_EQUAL(previous, current);
            previous = current;
        }
    }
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
    return UNITY_END();
}
