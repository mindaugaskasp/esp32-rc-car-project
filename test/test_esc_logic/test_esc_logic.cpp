#include <unity.h>
#include "drivers/esc/EscLogic.h"

void setUp() {}
void tearDown() {}

// THROTTLE_INVERT mirrors computeEscMicros() around neutral. The mirror is its own
// inverse, so undoing it here lets the assertions below pin the underlying mapping
// rather than whichever orientation the config is currently set to.
static int canonical(int micros) {
#if THROTTLE_INVERT
    return ESC_MIN_MICROS + ESC_MAX_MICROS - micros;
#else
    return micros;
#endif
}

// --- Endpoints ---

void test_full_brake_returns_min() {
    TEST_ASSERT_EQUAL(ESC_MIN_MICROS, canonical(computeEscMicros(COMMAND_MIN)));
}

void test_full_throttle_returns_max() {
    TEST_ASSERT_EQUAL(ESC_MAX_MICROS, canonical(computeEscMicros(COMMAND_MAX)));
}

// --- Center reads neutral (deadzone is now removed transmitter-side) ---

void test_center_is_neutral() {
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, canonical(computeEscMicros(COMMAND_CENTER)));
}

// --- Bidirectional mapping: below-center is reverse, above-center is forward ---

void test_below_center_is_reverse() {
    TEST_ASSERT_LESS_THAN(ESC_NEUTRAL_MICROS, canonical(computeEscMicros(COMMAND_CENTER - 1)));
    TEST_ASSERT_LESS_THAN(ESC_NEUTRAL_MICROS, canonical(computeEscMicros(500)));
}

void test_above_center_is_forward() {
    TEST_ASSERT_GREATER_THAN(ESC_NEUTRAL_MICROS, canonical(computeEscMicros(COMMAND_CENTER + 50)));
    TEST_ASSERT_GREATER_THAN(ESC_NEUTRAL_MICROS, canonical(computeEscMicros(3500)));
}

// --- Clamping ---

void test_negative_input_clamped_to_zero() {
    TEST_ASSERT_EQUAL(computeEscMicros(0), computeEscMicros(-1));
    TEST_ASSERT_EQUAL(computeEscMicros(0), computeEscMicros(-500));
}

void test_over_range_input_clamped_to_max() {
    TEST_ASSERT_EQUAL(computeEscMicros(4095), computeEscMicros(4096));
    TEST_ASSERT_EQUAL(computeEscMicros(4095), computeEscMicros(9999));
}

// --- Specific mapped values (integer arithmetic matches Arduino map()) ---
// Expected values are derived from the config constants, not hardcoded, so they
// stay correct when COMMAND_CENTER is recalibrated. They still pin the mapping
// to the exact Arduino map() integer arithmetic on each side of center.

static int expectedBelowCenter(int rawY) {
    return (int)((long)(rawY - COMMAND_MIN) * (ESC_NEUTRAL_MICROS - ESC_MIN_MICROS)
           / (COMMAND_CENTER - COMMAND_MIN)) + ESC_MIN_MICROS;
}

static int expectedAboveCenter(int rawY) {
    return (int)((long)(rawY - COMMAND_CENTER) * (ESC_MAX_MICROS - ESC_NEUTRAL_MICROS)
           / (COMMAND_MAX - COMMAND_CENTER)) + ESC_NEUTRAL_MICROS;
}

void test_known_value_below_center() {
    TEST_ASSERT_EQUAL(expectedBelowCenter(1000), canonical(computeEscMicros(1000)));
}

void test_known_value_above_center() {
    TEST_ASSERT_EQUAL(expectedAboveCenter(3000), canonical(computeEscMicros(3000)));
}

// --- Output always in valid PWM range ---

void test_output_always_within_esc_range() {
    for (int raw = 0; raw <= 4095; raw += 10) {
        int micros = computeEscMicros(raw);
        TEST_ASSERT_GREATER_OR_EQUAL(ESC_MIN_MICROS, micros);
        TEST_ASSERT_LESS_OR_EQUAL(ESC_MAX_MICROS, micros);
    }
}

// --- Which request changes are acted on ---

void test_a_change_smaller_than_the_deadband_is_ignored() {
    TEST_ASSERT_FALSE(isEscRequestChangeSignificant(1700 + ESC_DEADBAND_MICROS - 1, 1700));
    TEST_ASSERT_FALSE(isEscRequestChangeSignificant(1700, 1700));
}

void test_a_change_of_the_deadband_or_more_is_acted_on() {
    TEST_ASSERT_TRUE(isEscRequestChangeSignificant(1700 + ESC_DEADBAND_MICROS, 1700));
    TEST_ASSERT_TRUE(isEscRequestChangeSignificant(1700 - ESC_DEADBAND_MICROS, 1700));
}

void test_a_return_to_neutral_is_never_ignored() {
    TEST_ASSERT_TRUE(isEscRequestChangeSignificant(ESC_NEUTRAL_MICROS, ESC_NEUTRAL_MICROS + 1));
    TEST_ASSERT_TRUE(isEscRequestChangeSignificant(ESC_NEUTRAL_MICROS, ESC_NEUTRAL_MICROS - 1));
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_full_brake_returns_min);
    RUN_TEST(test_full_throttle_returns_max);
    RUN_TEST(test_center_is_neutral);
    RUN_TEST(test_below_center_is_reverse);
    RUN_TEST(test_above_center_is_forward);
    RUN_TEST(test_negative_input_clamped_to_zero);
    RUN_TEST(test_over_range_input_clamped_to_max);
    RUN_TEST(test_known_value_below_center);
    RUN_TEST(test_known_value_above_center);
    RUN_TEST(test_output_always_within_esc_range);
    RUN_TEST(test_a_change_smaller_than_the_deadband_is_ignored);
    RUN_TEST(test_a_change_of_the_deadband_or_more_is_acted_on);
    RUN_TEST(test_a_return_to_neutral_is_never_ignored);
    return UNITY_END();
}
