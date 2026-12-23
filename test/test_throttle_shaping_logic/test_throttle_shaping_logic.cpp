#include <unity.h>
#include "drivers/esc/ThrottleShapingLogic.h"

void setUp() {}
void tearDown() {}

static constexpr int FORWARD = ESC_NEUTRAL_MICROS + 200;
static constexpr int REVERSE = ESC_NEUTRAL_MICROS - 200;

// --- Ramp ---

void test_ramp_limits_movement_away_from_neutral() {
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + 10 * ESC_RAMP_MICROS_PER_MS,
                      rampedEscMicros(ESC_NEUTRAL_MICROS, ESC_MAX_MICROS, 10));
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - 10 * ESC_RAMP_MICROS_PER_MS,
                      rampedEscMicros(ESC_NEUTRAL_MICROS, ESC_MIN_MICROS, 10));
}

void test_ramp_stops_at_the_target() {
    TEST_ASSERT_EQUAL(FORWARD, rampedEscMicros(FORWARD - 1, FORWARD, 10));
    TEST_ASSERT_EQUAL(FORWARD, rampedEscMicros(ESC_NEUTRAL_MICROS, FORWARD, 100000));
}

void test_releasing_the_throttle_is_never_delayed() {
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, rampedEscMicros(ESC_MAX_MICROS, ESC_NEUTRAL_MICROS, 0));
    TEST_ASSERT_EQUAL(FORWARD, rampedEscMicros(ESC_MAX_MICROS, FORWARD, 0));
    TEST_ASSERT_EQUAL(REVERSE, rampedEscMicros(ESC_MIN_MICROS, REVERSE, 0));
}

void test_changing_side_ramps_out_from_neutral() {
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - ESC_RAMP_MICROS_PER_MS,
                      rampedEscMicros(ESC_MAX_MICROS, ESC_MIN_MICROS, 1));
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, rampedEscMicros(ESC_MAX_MICROS, ESC_MIN_MICROS, 0));
}

void test_no_time_passing_moves_nothing_away_from_neutral() {
    TEST_ASSERT_EQUAL(FORWARD, rampedEscMicros(FORWARD, ESC_MAX_MICROS, 0));
}

// --- Automatic reverse ---

void test_forward_passes_straight_through() {
    AutoReverseState state;
    TEST_ASSERT_EQUAL(FORWARD, autoReverseMicros(state, FORWARD, 0));
}

void test_reverse_after_forward_brakes_then_releases_then_reverses() {
    AutoReverseState state;
    autoReverseMicros(state, FORWARD, 0);
    TEST_ASSERT_EQUAL(REVERSE, autoReverseMicros(state, REVERSE, 1000));
    TEST_ASSERT_EQUAL(REVERSE, autoReverseMicros(state, REVERSE, 1000 + ESC_AUTO_REVERSE_BRAKE_MS - 1));

    const unsigned long releasedAtMs = 1000 + ESC_AUTO_REVERSE_BRAKE_MS;
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, autoReverseMicros(state, REVERSE, releasedAtMs));
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS,
                      autoReverseMicros(state, REVERSE, releasedAtMs + ESC_AUTO_REVERSE_NEUTRAL_MS - 1));
    TEST_ASSERT_EQUAL(REVERSE, autoReverseMicros(state, REVERSE, releasedAtMs + ESC_AUTO_REVERSE_NEUTRAL_MS));
}

static void completeReverseSequence(AutoReverseState& state) {
    autoReverseMicros(state, REVERSE, 0);
    autoReverseMicros(state, REVERSE, ESC_AUTO_REVERSE_BRAKE_MS);
    autoReverseMicros(state, REVERSE, ESC_AUTO_REVERSE_BRAKE_MS + ESC_AUTO_REVERSE_NEUTRAL_MS);
}

void test_once_reversing_the_stick_passes_straight_through() {
    AutoReverseState state;
    completeReverseSequence(state);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, autoReverseMicros(state, ESC_NEUTRAL_MICROS, 5000));
    TEST_ASSERT_EQUAL(REVERSE, autoReverseMicros(state, REVERSE, 5001));
    TEST_ASSERT_EQUAL(ESC_MIN_MICROS, autoReverseMicros(state, ESC_MIN_MICROS, 5002));
}

void test_driving_forward_again_rearms_the_sequence() {
    AutoReverseState state;
    completeReverseSequence(state);
    autoReverseMicros(state, FORWARD, 5000);
    autoReverseMicros(state, REVERSE, 6000);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS,
                      autoReverseMicros(state, REVERSE, 6000 + ESC_AUTO_REVERSE_BRAKE_MS));
}

void test_a_short_dab_of_brake_never_reaches_reverse() {
    AutoReverseState state;
    autoReverseMicros(state, FORWARD, 0);
    autoReverseMicros(state, REVERSE, 1000);
    autoReverseMicros(state, ESC_NEUTRAL_MICROS, 1100);
    TEST_ASSERT_EQUAL(REVERSE, autoReverseMicros(state, REVERSE, 5000));
    TEST_ASSERT_EQUAL(REVERSE, autoReverseMicros(state, REVERSE, 5000 + ESC_AUTO_REVERSE_BRAKE_MS - 1));
    TEST_ASSERT_TRUE(state.nextReverseOnlyBrakes);
}

// --- Start kick ---

static constexpr int GENTLE_FORWARD = ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS / 2;
static constexpr int GENTLE_REVERSE = ESC_NEUTRAL_MICROS - ESC_START_KICK_MICROS / 2;

void test_a_gentle_start_is_kicked_then_settles_to_the_stick() {
    StartKickState state;
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS,
                      startKickMicros(state, GENTLE_FORWARD, false, 1000));
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS,
                      startKickMicros(state, GENTLE_FORWARD, false, 1000 + ESC_START_KICK_MS - 1));
    TEST_ASSERT_EQUAL(GENTLE_FORWARD, startKickMicros(state, GENTLE_FORWARD, false, 1000 + ESC_START_KICK_MS));
}

void test_a_gentle_reverse_start_is_kicked_backwards() {
    StartKickState state;
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - ESC_START_KICK_MICROS,
                      startKickMicros(state, GENTLE_REVERSE, false, 0));
}

void test_a_start_stronger_than_the_kick_is_left_alone() {
    StartKickState state;
    TEST_ASSERT_EQUAL(ESC_MAX_MICROS, startKickMicros(state, ESC_MAX_MICROS, false, 0));
}

void test_a_running_motor_is_not_kicked_again() {
    StartKickState state;
    startKickMicros(state, FORWARD, false, 0);
    TEST_ASSERT_EQUAL(GENTLE_FORWARD, startKickMicros(state, GENTLE_FORWARD, false, 5000));
}

void test_returning_to_neutral_rearms_the_kick() {
    StartKickState state;
    startKickMicros(state, GENTLE_FORWARD, false, 0);
    startKickMicros(state, ESC_NEUTRAL_MICROS, false, 5000);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS,
                      startKickMicros(state, GENTLE_FORWARD, false, 6000));
}

void test_a_brake_is_never_kicked() {
    StartKickState state;
    TEST_ASSERT_EQUAL(GENTLE_REVERSE, startKickMicros(state, GENTLE_REVERSE, true, 0));
    TEST_ASSERT_EQUAL(GENTLE_REVERSE, startKickMicros(state, GENTLE_REVERSE, false, 10));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_ramp_limits_movement_away_from_neutral);
    RUN_TEST(test_ramp_stops_at_the_target);
    RUN_TEST(test_releasing_the_throttle_is_never_delayed);
    RUN_TEST(test_changing_side_ramps_out_from_neutral);
    RUN_TEST(test_no_time_passing_moves_nothing_away_from_neutral);
    RUN_TEST(test_forward_passes_straight_through);
    RUN_TEST(test_reverse_after_forward_brakes_then_releases_then_reverses);
    RUN_TEST(test_once_reversing_the_stick_passes_straight_through);
    RUN_TEST(test_driving_forward_again_rearms_the_sequence);
    RUN_TEST(test_a_short_dab_of_brake_never_reaches_reverse);
    RUN_TEST(test_a_gentle_start_is_kicked_then_settles_to_the_stick);
    RUN_TEST(test_a_gentle_reverse_start_is_kicked_backwards);
    RUN_TEST(test_a_start_stronger_than_the_kick_is_left_alone);
    RUN_TEST(test_a_running_motor_is_not_kicked_again);
    RUN_TEST(test_returning_to_neutral_rearms_the_kick);
    RUN_TEST(test_a_brake_is_never_kicked);
    return UNITY_END();
}
