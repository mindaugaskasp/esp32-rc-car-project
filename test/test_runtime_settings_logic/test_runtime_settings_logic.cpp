#include <unity.h>
#include "drivers/controls/RuntimeSettingsLogic.h"

void setUp() {}
void tearDown() {}

// --- Defaults come from the compiled configuration ---

void test_defaults_match_the_firmware_configuration() {
    const RuntimeSettings defaults = buildDefaultRuntimeSettings();
    TEST_ASSERT_EQUAL(JOY_DEADZONE_X, defaults.steering.deadzoneRaw);
    TEST_ASSERT_EQUAL(STEERING_EXPO, defaults.steering.expoPerMille);
    TEST_ASSERT_EQUAL(STEERING_RATE, defaults.steering.ratePerMille);
    TEST_ASSERT_EQUAL(JOY_DEADZONE_Y, defaults.throttle.deadzoneRaw);
    TEST_ASSERT_EQUAL(THROTTLE_EXPO, defaults.throttle.expoPerMille);
    TEST_ASSERT_EQUAL(THROTTLE_RATE, defaults.throttle.ratePerMille);
}

// A board that comes up on defaults must be the least surprising one, not the
// fastest: Full Power is the mode the car's own tuning already describes.
void test_default_drive_mode_is_full_power() {
    TEST_ASSERT_EQUAL(static_cast<int>(DriveMode::FullPower),
                      static_cast<int>(buildDefaultRuntimeSettings().driveMode));
}

void test_defaults_are_themselves_valid() {
    const RuntimeSettings defaults = buildDefaultRuntimeSettings();
    TEST_ASSERT_TRUE(isValidAxisTuning(defaults.steering));
    TEST_ASSERT_TRUE(isValidAxisTuning(defaults.throttle));
}

void test_auto_sleep_is_on_by_default() {
    TEST_ASSERT_TRUE(buildDefaultRuntimeSettings().autoSleep.isOn);
    TEST_ASSERT_EQUAL(SLEEP_IDLE_SECONDS_DEFAULT, buildDefaultRuntimeSettings().autoSleep.idleSeconds);
}

void test_sanitising_keeps_auto_sleep_as_it_was_set() {
    RuntimeSettings settings = buildDefaultRuntimeSettings();
    settings.autoSleep = {false, SLEEP_IDLE_SECONDS_MIN + SLEEP_IDLE_SECONDS_STEP};
    TEST_ASSERT_FALSE(buildSanitizedRuntimeSettings(settings).autoSleep.isOn);
    TEST_ASSERT_EQUAL(SLEEP_IDLE_SECONDS_MIN + SLEEP_IDLE_SECONDS_STEP, buildSanitizedRuntimeSettings(settings).autoSleep.idleSeconds);
}

void test_stored_sleep_time_is_sanitised() {
    RuntimeSettings settings = buildDefaultRuntimeSettings();
    settings.autoSleep.idleSeconds = 0;
    TEST_ASSERT_EQUAL(SLEEP_IDLE_SECONDS_MIN, buildSanitizedRuntimeSettings(settings).autoSleep.idleSeconds);
    settings.autoSleep.idleSeconds = SLEEP_IDLE_SECONDS_MAX + 1;
    TEST_ASSERT_EQUAL(SLEEP_IDLE_SECONDS_MAX, buildSanitizedRuntimeSettings(settings).autoSleep.idleSeconds);
}

// --- Validation ---

// {centerRaw, minRaw, maxRaw, deadzoneRaw, expoPerMille, ratePerMille}
static AxisTuning tuningWith(int deadzoneRaw, int expoPerMille, int ratePerMille) {
    return AxisTuning{ADC_MIDPOINT_RAW, 0, ADC_MAX_RAW, deadzoneRaw, expoPerMille, ratePerMille};
}

void test_in_range_tuning_is_valid() {
    TEST_ASSERT_TRUE(isValidAxisTuning(tuningWith(JOY_DEADZONE_MAX, RESPONSE_FULL_SCALE,
                                                  RESPONSE_FULL_SCALE)));
    TEST_ASSERT_TRUE(isValidAxisTuning(tuningWith(JOY_DEADZONE_MIN, 0, 0)));
}

// A centre outside its own travel makes one side of the axis unreachable.
void test_travel_must_contain_the_centre() {
    TEST_ASSERT_FALSE(isValidAxisTuning(AxisTuning{100, 200, ADC_MAX_RAW, 0, 0, 0}));
    TEST_ASSERT_FALSE(isValidAxisTuning(AxisTuning{4000, 0, 3000, 0, 0, 0}));
}

void test_sanitising_widens_travel_to_contain_the_centre() {
    const AxisTuning cleaned = buildSanitizedAxisTuning(AxisTuning{100, 200, ADC_MAX_RAW, 0, 0, 0});
    TEST_ASSERT_TRUE(cleaned.minRaw < cleaned.centerRaw);
    TEST_ASSERT_TRUE(cleaned.maxRaw > cleaned.centerRaw);
    TEST_ASSERT_TRUE(isValidAxisTuning(cleaned));
}

void test_out_of_range_tuning_is_rejected() {
    TEST_ASSERT_FALSE(isValidAxisTuning(tuningWith(JOY_DEADZONE_MAX + 1, 0, 0)));
    TEST_ASSERT_FALSE(isValidAxisTuning(tuningWith(JOY_DEADZONE_MIN - 1, 0, 0)));
    TEST_ASSERT_FALSE(isValidAxisTuning(tuningWith(0, RESPONSE_FULL_SCALE + 1, 0)));
    TEST_ASSERT_FALSE(isValidAxisTuning(tuningWith(0, 0, RESPONSE_FULL_SCALE + 1)));
    TEST_ASSERT_FALSE(isValidAxisTuning(tuningWith(0, -RESPONSE_FULL_SCALE - 1, 0)));
}

// --- Sanitising: storage can hand back anything ---

void test_sanitising_leaves_valid_values_untouched() {
    const AxisTuning good = tuningWith(JOY_DEADZONE_MAX / 2, RESPONSE_FULL_SCALE / 2,
                                       RESPONSE_FULL_SCALE);
    const AxisTuning cleaned = buildSanitizedAxisTuning(good);
    TEST_ASSERT_EQUAL(good.deadzoneRaw, cleaned.deadzoneRaw);
    TEST_ASSERT_EQUAL(good.expoPerMille, cleaned.expoPerMille);
    TEST_ASSERT_EQUAL(good.ratePerMille, cleaned.ratePerMille);
}

// Clamping rather than rejecting is deliberate: a remote that will not reach full
// travel is usable, one that refuses to start is not.
void test_sanitising_clamps_rather_than_rejects() {
    const AxisTuning cleaned = buildSanitizedAxisTuning(
        tuningWith(JOY_DEADZONE_MAX + 5000, RESPONSE_FULL_SCALE + 5000, -5000));
    TEST_ASSERT_EQUAL(JOY_DEADZONE_MAX, cleaned.deadzoneRaw);
    TEST_ASSERT_EQUAL(RESPONSE_FULL_SCALE, cleaned.expoPerMille);
    TEST_ASSERT_EQUAL(0, cleaned.ratePerMille);
}

void test_anything_sanitised_is_valid() {
    const int wild[] = {-99999, -1, 0, 7, JOY_DEADZONE_MAX, RESPONSE_FULL_SCALE, 99999};
    for (int deadzone : wild) {
        for (int curve : wild) {
            TEST_ASSERT_TRUE(isValidAxisTuning(buildSanitizedAxisTuning(
                tuningWith(deadzone, curve, curve))));
        }
    }
}

void test_sanitising_covers_both_axes() {
    RuntimeSettings wild = buildDefaultRuntimeSettings();
    wild.steering.deadzoneRaw = -1;
    wild.throttle.ratePerMille = RESPONSE_FULL_SCALE + 1;
    const RuntimeSettings cleaned = buildSanitizedRuntimeSettings(wild);
    TEST_ASSERT_EQUAL(JOY_DEADZONE_MIN, cleaned.steering.deadzoneRaw);
    TEST_ASSERT_EQUAL(RESPONSE_FULL_SCALE, cleaned.throttle.ratePerMille);
}

// --- Drive mode read back from storage ---

void test_stored_drive_mode_index_is_range_checked() {
    for (int index = 0; index < DRIVE_MODE_COUNT; index++) TEST_ASSERT_TRUE(isValidDriveMode(index));
    TEST_ASSERT_FALSE(isValidDriveMode(-1));
    TEST_ASSERT_FALSE(isValidDriveMode(DRIVE_MODE_COUNT));
    TEST_ASSERT_FALSE(isValidDriveMode(255));
}

void test_stored_servo_calibration_is_sanitised() {
    RuntimeSettings settings = buildDefaultRuntimeSettings();
    settings.servo.trimMicros = SERVO_TRIM_MIN_MICROS - 1000;
    settings.servo.leftTravelMicros = SERVO_TRAVEL_MAX_MICROS + 1000;
    settings.servo.rightTravelMicros = -5;
    const ServoCalibration cleaned = buildSanitizedRuntimeSettings(settings).servo;
    TEST_ASSERT_EQUAL(SERVO_TRIM_MIN_MICROS, cleaned.trimMicros);
    TEST_ASSERT_EQUAL(SERVO_TRAVEL_MAX_MICROS, cleaned.leftTravelMicros);
    TEST_ASSERT_EQUAL(SERVO_TRAVEL_MIN_MICROS, cleaned.rightTravelMicros);
}

void test_default_servo_calibration_is_the_firmware_configuration() {
    const ServoCalibration servo = buildDefaultRuntimeSettings().servo;
    TEST_ASSERT_EQUAL(SERVO_DEFAULT_TRIM_MICROS, servo.trimMicros);
    TEST_ASSERT_EQUAL(SERVO_DEFAULT_TRAVEL_MICROS, servo.leftTravelMicros);
    TEST_ASSERT_EQUAL(SERVO_DEFAULT_TRAVEL_MICROS, servo.rightTravelMicros);
}

void test_default_drive_train_is_the_one_the_drive_modes_were_tuned_on() {
    TEST_ASSERT_EQUAL(DRIVE_MODE_REFERENCE_PINION_TEETH, buildDefaultRuntimeSettings().driveTrain.pinionTeeth);
    TEST_ASSERT_EQUAL(DRIVE_MODE_REFERENCE_CELL_COUNT, buildDefaultRuntimeSettings().driveTrain.batteryCellCount);
}

void test_stored_pinion_is_sanitised() {
    RuntimeSettings settings = buildDefaultRuntimeSettings();
    settings.driveTrain.pinionTeeth = 0;
    TEST_ASSERT_EQUAL(PINION_TEETH_MIN, buildSanitizedRuntimeSettings(settings).driveTrain.pinionTeeth);
    settings.driveTrain.pinionTeeth = PINION_TEETH_MAX + 100;
    TEST_ASSERT_EQUAL(PINION_TEETH_MAX, buildSanitizedRuntimeSettings(settings).driveTrain.pinionTeeth);
}

void test_stored_car_battery_is_sanitised() {
    RuntimeSettings settings = buildDefaultRuntimeSettings();
    settings.driveTrain.batteryCellCount = 0;
    TEST_ASSERT_EQUAL(BATTERY_CAR_CELL_COUNT_MIN, buildSanitizedRuntimeSettings(settings).driveTrain.batteryCellCount);
    settings.driveTrain.batteryCellCount = BATTERY_CAR_CELL_COUNT_MAX + 1;
    TEST_ASSERT_EQUAL(BATTERY_CAR_CELL_COUNT_MAX, buildSanitizedRuntimeSettings(settings).driveTrain.batteryCellCount);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_defaults_match_the_firmware_configuration);
    RUN_TEST(test_default_drive_mode_is_full_power);
    RUN_TEST(test_defaults_are_themselves_valid);
    RUN_TEST(test_auto_sleep_is_on_by_default);
    RUN_TEST(test_sanitising_keeps_auto_sleep_as_it_was_set);
    RUN_TEST(test_stored_sleep_time_is_sanitised);
    RUN_TEST(test_in_range_tuning_is_valid);
    RUN_TEST(test_travel_must_contain_the_centre);
    RUN_TEST(test_sanitising_widens_travel_to_contain_the_centre);
    RUN_TEST(test_out_of_range_tuning_is_rejected);
    RUN_TEST(test_sanitising_leaves_valid_values_untouched);
    RUN_TEST(test_sanitising_clamps_rather_than_rejects);
    RUN_TEST(test_anything_sanitised_is_valid);
    RUN_TEST(test_sanitising_covers_both_axes);
    RUN_TEST(test_stored_drive_mode_index_is_range_checked);
    RUN_TEST(test_stored_servo_calibration_is_sanitised);
    RUN_TEST(test_default_servo_calibration_is_the_firmware_configuration);
    RUN_TEST(test_default_drive_train_is_the_one_the_drive_modes_were_tuned_on);
    RUN_TEST(test_stored_pinion_is_sanitised);
    RUN_TEST(test_stored_car_battery_is_sanitised);
    return UNITY_END();
}
