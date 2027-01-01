#include <unity.h>
#include "drivers/esc/ThrottleShapingLogic.h"

void setUp() {}
void tearDown() {}

static constexpr int FORWARD = ESC_NEUTRAL_MICROS + 200;
static constexpr int REVERSE = ESC_NEUTRAL_MICROS - 200;

// --- Ramp ---

void test_ramp_limits_movement_away_from_neutral() {
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + 10 * ESC_RAMP_MICROS_PER_MS,
                      computeRampedEscMicros(ESC_NEUTRAL_MICROS, ESC_MAX_MICROS, 10));
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - 10 * ESC_RAMP_MICROS_PER_MS,
                      computeRampedEscMicros(ESC_NEUTRAL_MICROS, ESC_MIN_MICROS, 10));
}

void test_ramp_stops_at_the_target() {
    TEST_ASSERT_EQUAL(FORWARD, computeRampedEscMicros(FORWARD - 1, FORWARD, 10));
    TEST_ASSERT_EQUAL(FORWARD, computeRampedEscMicros(ESC_NEUTRAL_MICROS, FORWARD, 100000));
}

void test_releasing_the_throttle_is_never_delayed() {
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, computeRampedEscMicros(ESC_MAX_MICROS, ESC_NEUTRAL_MICROS, 0));
    TEST_ASSERT_EQUAL(FORWARD, computeRampedEscMicros(ESC_MAX_MICROS, FORWARD, 0));
    TEST_ASSERT_EQUAL(REVERSE, computeRampedEscMicros(ESC_MIN_MICROS, REVERSE, 0));
}

void test_changing_side_ramps_out_from_neutral() {
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - ESC_RAMP_MICROS_PER_MS,
                      computeRampedEscMicros(ESC_MAX_MICROS, ESC_MIN_MICROS, 1));
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, computeRampedEscMicros(ESC_MAX_MICROS, ESC_MIN_MICROS, 0));
}

void test_no_time_passing_moves_nothing_away_from_neutral() {
    TEST_ASSERT_EQUAL(FORWARD, computeRampedEscMicros(FORWARD, ESC_MAX_MICROS, 0));
}

// --- Standstill estimate ---

void test_a_car_that_was_never_driven_is_at_standstill() {
    const StandstillEstimate estimate;
    TEST_ASSERT_TRUE(isAtStandstill(estimate));
}

static constexpr unsigned long LONG_ENOUGH_TO_REACH_ANY_SPEED_MS = 60000;

static StandstillEstimate estimateAfterDrivingAt(int drivePulseMicros) {
    StandstillEstimate estimate;
    noteDriving(estimate, drivePulseMicros, LONG_ENOUGH_TO_REACH_ANY_SPEED_MS);
    return estimate;
}

void test_sustained_driving_owes_coasting_time_in_proportion_to_the_pulse() {
    TEST_ASSERT_EQUAL_UINT32(200UL * ESC_COAST_TO_STANDSTILL_MS_PER_MICRO,
                             estimateAfterDrivingAt(FORWARD).coastMsUntilStandstill);
    TEST_ASSERT_EQUAL_UINT32(200UL * ESC_COAST_TO_STANDSTILL_MS_PER_MICRO,
                             estimateAfterDrivingAt(REVERSE).coastMsUntilStandstill);
}

void test_a_flick_of_the_throttle_owes_only_the_speed_it_had_time_to_build() {
    StandstillEstimate estimate;
    noteDriving(estimate, ESC_MAX_MICROS, 60);
    TEST_ASSERT_EQUAL_UINT32(60UL * ESC_SPEED_BUILD_FACTOR, estimate.coastMsUntilStandstill);
}

void test_easing_off_slows_the_car_only_at_the_coasting_rate() {
    StandstillEstimate estimate = estimateAfterDrivingAt(ESC_MAX_MICROS);
    const unsigned long owedAtFullThrottle = estimate.coastMsUntilStandstill;
    noteDriving(estimate, FORWARD, 100);
    TEST_ASSERT_EQUAL_UINT32(owedAtFullThrottle - 100, estimate.coastMsUntilStandstill);
}

void test_a_full_brake_stops_the_car_sooner_than_coasting() {
    StandstillEstimate coasting = estimateAfterDrivingAt(FORWARD);
    StandstillEstimate braking = estimateAfterDrivingAt(FORWARD);
    creditStoppingTime(coasting, 100);
    noteBraking(braking, ESC_MIN_MICROS, 100);
    TEST_ASSERT_EQUAL_UINT32(coasting.coastMsUntilStandstill - 100UL * (ESC_BRAKE_STOPPING_FACTOR - 1),
                             braking.coastMsUntilStandstill);
}

void test_a_light_brake_stops_the_car_no_sooner_than_coasting() {
    TEST_ASSERT_EQUAL_UINT32(1, computeBrakeStoppingFactor(ESC_NEUTRAL_MICROS - ESC_NEUTRAL_BAND_MICROS));
    TEST_ASSERT_EQUAL_UINT32(ESC_BRAKE_STOPPING_FACTOR, computeBrakeStoppingFactor(ESC_MIN_MICROS));
    TEST_ASSERT_LESS_THAN_UINT32(ESC_BRAKE_STOPPING_FACTOR, computeBrakeStoppingFactor(REVERSE));
}

void test_stopping_time_never_goes_below_zero() {
    StandstillEstimate estimate = estimateAfterDrivingAt(FORWARD);
    creditStoppingTime(estimate, 1000000UL);
    TEST_ASSERT_TRUE(isAtStandstill(estimate));
}

// --- Automatic reverse ---

static constexpr bool STOPPED = true;
static constexpr bool ROLLING = false;
static constexpr int INSIDE_NEUTRAL_BAND_REVERSE = ESC_NEUTRAL_MICROS - ESC_NEUTRAL_BAND_MICROS + 1;
static constexpr int INSIDE_NEUTRAL_BAND_FORWARD = ESC_NEUTRAL_MICROS + ESC_NEUTRAL_BAND_MICROS - 1;

void test_forward_passes_straight_through() {
    AutoReverseState state;
    TEST_ASSERT_EQUAL(FORWARD, computeAutoReverseMicros(state, FORWARD, ROLLING, 0));
}

void test_reverse_after_forward_brakes_then_releases_then_reverses() {
    AutoReverseState state;
    computeAutoReverseMicros(state, FORWARD, ROLLING, 0);
    TEST_ASSERT_EQUAL(REVERSE, computeAutoReverseMicros(state, REVERSE, STOPPED, 1000));
    TEST_ASSERT_EQUAL(REVERSE, computeAutoReverseMicros(state, REVERSE, STOPPED, 1000 + ESC_AUTO_REVERSE_MIN_BRAKE_MS - 1));

    const unsigned long releasedAtMs = 1000 + ESC_AUTO_REVERSE_MIN_BRAKE_MS;
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, computeAutoReverseMicros(state, REVERSE, STOPPED, releasedAtMs));
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS,
                      computeAutoReverseMicros(state, REVERSE, STOPPED, releasedAtMs + ESC_AUTO_REVERSE_NEUTRAL_MS - 1));
    TEST_ASSERT_EQUAL(REVERSE, computeAutoReverseMicros(state, REVERSE, STOPPED, releasedAtMs + ESC_AUTO_REVERSE_NEUTRAL_MS));
}

void test_the_brake_is_held_for_as_long_as_the_car_is_rolling() {
    AutoReverseState state;
    computeAutoReverseMicros(state, FORWARD, ROLLING, 0);
    computeAutoReverseMicros(state, REVERSE, ROLLING, 1000);
    TEST_ASSERT_EQUAL(REVERSE, computeAutoReverseMicros(state, REVERSE, ROLLING, 1000 + 100 * ESC_AUTO_REVERSE_MIN_BRAKE_MS));
    TEST_ASSERT_TRUE(state.nextReverseOnlyBrakes);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS,
                      computeAutoReverseMicros(state, REVERSE, STOPPED, 1001 + 100 * ESC_AUTO_REVERSE_MIN_BRAKE_MS));
}

static void completeReverseSequence(AutoReverseState& state) {
    computeAutoReverseMicros(state, REVERSE, STOPPED, 0);
    computeAutoReverseMicros(state, REVERSE, STOPPED, ESC_AUTO_REVERSE_MIN_BRAKE_MS);
    computeAutoReverseMicros(state, REVERSE, STOPPED, ESC_AUTO_REVERSE_MIN_BRAKE_MS + ESC_AUTO_REVERSE_NEUTRAL_MS);
}

void test_once_reversing_the_stick_passes_straight_through() {
    AutoReverseState state;
    completeReverseSequence(state);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, computeAutoReverseMicros(state, ESC_NEUTRAL_MICROS, STOPPED, 5000));
    TEST_ASSERT_EQUAL(REVERSE, computeAutoReverseMicros(state, REVERSE, STOPPED, 5001));
    TEST_ASSERT_EQUAL(ESC_MIN_MICROS, computeAutoReverseMicros(state, ESC_MIN_MICROS, ROLLING, 5002));
}

void test_driving_forward_again_rearms_the_sequence() {
    AutoReverseState state;
    completeReverseSequence(state);
    computeAutoReverseMicros(state, FORWARD, ROLLING, 5000);
    computeAutoReverseMicros(state, REVERSE, STOPPED, 6000);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS,
                      computeAutoReverseMicros(state, REVERSE, STOPPED, 6000 + ESC_AUTO_REVERSE_MIN_BRAKE_MS));
}

void test_a_short_dab_of_brake_never_reaches_reverse() {
    AutoReverseState state;
    computeAutoReverseMicros(state, FORWARD, ROLLING, 0);
    computeAutoReverseMicros(state, REVERSE, STOPPED, 1000);
    computeAutoReverseMicros(state, ESC_NEUTRAL_MICROS, STOPPED, 1100);
    TEST_ASSERT_EQUAL(REVERSE, computeAutoReverseMicros(state, REVERSE, STOPPED, 5000));
    TEST_ASSERT_EQUAL(REVERSE, computeAutoReverseMicros(state, REVERSE, STOPPED, 5000 + ESC_AUTO_REVERSE_MIN_BRAKE_MS - 1));
    TEST_ASSERT_TRUE(state.nextReverseOnlyBrakes);
}

void test_a_pulse_inside_the_neutral_band_does_not_count_as_braking() {
    AutoReverseState state;
    computeAutoReverseMicros(state, FORWARD, ROLLING, 0);
    computeAutoReverseMicros(state, INSIDE_NEUTRAL_BAND_REVERSE, STOPPED, 1000);
    computeAutoReverseMicros(state, INSIDE_NEUTRAL_BAND_REVERSE, STOPPED, 1000 + 10 * ESC_AUTO_REVERSE_MIN_BRAKE_MS);
    TEST_ASSERT_EQUAL(AutoReversePhase::Idle, state.phase);
    TEST_ASSERT_TRUE(state.nextReverseOnlyBrakes);
}

void test_a_forward_pulse_inside_the_neutral_band_does_not_rearm_the_sequence() {
    AutoReverseState state;
    completeReverseSequence(state);
    computeAutoReverseMicros(state, INSIDE_NEUTRAL_BAND_FORWARD, STOPPED, 5000);
    TEST_ASSERT_FALSE(state.nextReverseOnlyBrakes);
}

// --- Start kick ---

static constexpr int GENTLE_FORWARD = ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS / 2;
static constexpr int GENTLE_REVERSE = ESC_NEUTRAL_MICROS - ESC_START_KICK_MICROS / 2;
static constexpr bool BRAKE = true;
static constexpr bool DRIVE = false;

void test_a_gentle_start_is_kicked_then_settles_to_the_stick() {
    StartKickState state;
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS,
                      computeStartKickMicros(state, GENTLE_FORWARD, DRIVE, STOPPED, 1000));
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS,
                      computeStartKickMicros(state, GENTLE_FORWARD, DRIVE, ROLLING, 1000 + ESC_START_KICK_MS - 1));
    TEST_ASSERT_EQUAL(GENTLE_FORWARD,
                      computeStartKickMicros(state, GENTLE_FORWARD, DRIVE, ROLLING, 1000 + ESC_START_KICK_MS));
}

void test_a_gentle_reverse_start_is_kicked_backwards() {
    StartKickState state;
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - ESC_START_KICK_MICROS,
                      computeStartKickMicros(state, GENTLE_REVERSE, DRIVE, STOPPED, 0));
}

void test_a_start_stronger_than_the_kick_is_left_alone() {
    StartKickState state;
    TEST_ASSERT_EQUAL(ESC_MAX_MICROS, computeStartKickMicros(state, ESC_MAX_MICROS, DRIVE, STOPPED, 0));
}

void test_a_running_motor_is_not_kicked_again() {
    StartKickState state;
    computeStartKickMicros(state, FORWARD, DRIVE, STOPPED, 0);
    TEST_ASSERT_EQUAL(GENTLE_FORWARD, computeStartKickMicros(state, GENTLE_FORWARD, DRIVE, ROLLING, 5000));
}

void test_returning_to_neutral_rearms_the_kick_once_the_car_has_stopped() {
    StartKickState state;
    computeStartKickMicros(state, GENTLE_FORWARD, DRIVE, STOPPED, 0);
    computeStartKickMicros(state, ESC_NEUTRAL_MICROS, DRIVE, ROLLING, 5000);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS,
                      computeStartKickMicros(state, GENTLE_FORWARD, DRIVE, STOPPED, 6000));
}

void test_a_car_still_rolling_is_not_kicked() {
    StartKickState state;
    computeStartKickMicros(state, FORWARD, DRIVE, STOPPED, 0);
    computeStartKickMicros(state, ESC_NEUTRAL_MICROS, DRIVE, ROLLING, 5000);
    TEST_ASSERT_EQUAL(GENTLE_FORWARD, computeStartKickMicros(state, GENTLE_FORWARD, DRIVE, ROLLING, 5100));
}

void test_a_request_inside_the_neutral_band_is_not_kicked() {
    StartKickState state;
    TEST_ASSERT_EQUAL(INSIDE_NEUTRAL_BAND_FORWARD,
                      computeStartKickMicros(state, INSIDE_NEUTRAL_BAND_FORWARD, DRIVE, STOPPED, 0));
}

void test_a_brake_is_never_kicked() {
    StartKickState state;
    TEST_ASSERT_EQUAL(GENTLE_REVERSE, computeStartKickMicros(state, GENTLE_REVERSE, BRAKE, STOPPED, 0));
}

// --- The whole chain, one pass per millisecond as the car's loop runs it ---

struct ShapingRun {
    ThrottleShapingState state;
    int pulseMicros = ESC_NEUTRAL_MICROS;
    unsigned long nowMs = 1000;
};

static void holdRequest(ShapingRun& run, int requestedMicros, unsigned long durationMs) {
    for (unsigned long elapsed = 0; elapsed < durationMs; elapsed++) {
        run.nowMs++;
        run.pulseMicros = computeShapedEscMicros(run.state, requestedMicros, run.pulseMicros, run.nowMs);
    }
}

static constexpr unsigned long FULL_THROTTLE_COAST_MS =
    static_cast<unsigned long>(ESC_MAX_MICROS - ESC_NEUTRAL_MICROS) * ESC_COAST_TO_STANDSTILL_MS_PER_MICRO;
static constexpr unsigned long FULL_THROTTLE_BRAKE_MS = FULL_THROTTLE_COAST_MS / ESC_BRAKE_STOPPING_FACTOR;

void test_a_brake_on_a_rolling_car_takes_effect_in_one_pass() {
    ShapingRun run;
    holdRequest(run, ESC_MAX_MICROS, 1000);
    holdRequest(run, ESC_MIN_MICROS, 1);
    TEST_ASSERT_EQUAL(ESC_MIN_MICROS, run.pulseMicros);
}

void test_the_first_reverse_pull_on_a_standing_car_is_ramped() {
    ShapingRun run;
    holdRequest(run, ESC_NEUTRAL_MICROS, 100);
    holdRequest(run, ESC_MIN_MICROS, 1);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - ESC_RAMP_MICROS_PER_MS, run.pulseMicros);
}

void test_a_light_brake_is_held_longer_than_a_full_one() {
    ShapingRun run;
    holdRequest(run, ESC_MAX_MICROS, 2000);
    holdRequest(run, ESC_NEUTRAL_MICROS - ESC_NEUTRAL_BAND_MICROS, FULL_THROTTLE_BRAKE_MS * 2);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - ESC_NEUTRAL_BAND_MICROS, run.pulseMicros);
    TEST_ASSERT_TRUE(run.state.autoReverse.nextReverseOnlyBrakes);
}

void test_a_gentle_start_soon_after_a_flick_is_still_kicked() {
    ShapingRun run;
    holdRequest(run, ESC_NEUTRAL_MICROS, 100);
    holdRequest(run, ESC_MAX_MICROS, 60);
    holdRequest(run, ESC_NEUTRAL_MICROS, 2000);
    holdRequest(run, GENTLE_FORWARD, ESC_START_KICK_MS / 2);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS, run.pulseMicros);
}

void test_a_held_brake_lasts_until_the_car_is_estimated_stopped_then_reverses() {
    ShapingRun run;
    holdRequest(run, ESC_MAX_MICROS, 1000);
    holdRequest(run, ESC_MIN_MICROS, FULL_THROTTLE_BRAKE_MS - 1);
    TEST_ASSERT_EQUAL(ESC_MIN_MICROS, run.pulseMicros);
    TEST_ASSERT_TRUE(run.state.autoReverse.nextReverseOnlyBrakes);

    holdRequest(run, ESC_MIN_MICROS, 3);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS, run.pulseMicros);
    holdRequest(run, ESC_MIN_MICROS, ESC_AUTO_REVERSE_NEUTRAL_MS + 1);
    TEST_ASSERT_FALSE(run.state.autoReverse.nextReverseOnlyBrakes);
    TEST_ASSERT_LESS_THAN(ESC_NEUTRAL_MICROS, run.pulseMicros);
}

void test_reverse_after_the_brake_is_ramped_and_kicked() {
    ShapingRun run;
    holdRequest(run, FORWARD, 1000);
    holdRequest(run, GENTLE_REVERSE, 5000);
    TEST_ASSERT_FALSE(run.state.autoReverse.nextReverseOnlyBrakes);
    TEST_ASSERT_EQUAL(GENTLE_REVERSE, run.pulseMicros);

    holdRequest(run, ESC_NEUTRAL_MICROS, 5000);
    holdRequest(run, GENTLE_REVERSE, 1);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - ESC_RAMP_MICROS_PER_MS, run.pulseMicros);
    holdRequest(run, GENTLE_REVERSE, ESC_START_KICK_MS / 2);
    TEST_ASSERT_EQUAL(ESC_NEUTRAL_MICROS - ESC_START_KICK_MICROS, run.pulseMicros);
}

void test_lifting_and_reapplying_the_throttle_while_rolling_is_not_kicked() {
    ShapingRun run;
    holdRequest(run, ESC_MAX_MICROS, 1000);
    holdRequest(run, ESC_NEUTRAL_MICROS, 300);
    holdRequest(run, GENTLE_FORWARD, ESC_START_KICK_MS / 2);
    TEST_ASSERT_EQUAL(GENTLE_FORWARD, run.pulseMicros);
}

void test_a_stick_resting_on_the_edge_of_the_deadzone_never_kicks() {
    ShapingRun run;
    for (int flutter = 0; flutter < 5; flutter++) {
        holdRequest(run, INSIDE_NEUTRAL_BAND_FORWARD, 400);
        TEST_ASSERT_EQUAL(INSIDE_NEUTRAL_BAND_FORWARD, run.pulseMicros);
        holdRequest(run, ESC_NEUTRAL_MICROS, 400);
    }
}

void test_a_failsafe_neutral_does_not_forget_that_the_car_is_rolling() {
    ShapingRun run;
    holdRequest(run, ESC_MAX_MICROS, 1000);
    run.pulseMicros = ESC_NEUTRAL_MICROS;
    holdRequest(run, ESC_NEUTRAL_MICROS, 300);
    holdRequest(run, ESC_MIN_MICROS, ESC_AUTO_REVERSE_MIN_BRAKE_MS + ESC_AUTO_REVERSE_NEUTRAL_MS);
    TEST_ASSERT_EQUAL(ESC_MIN_MICROS, run.pulseMicros);
    TEST_ASSERT_TRUE(run.state.autoReverse.nextReverseOnlyBrakes);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_ramp_limits_movement_away_from_neutral);
    RUN_TEST(test_ramp_stops_at_the_target);
    RUN_TEST(test_releasing_the_throttle_is_never_delayed);
    RUN_TEST(test_changing_side_ramps_out_from_neutral);
    RUN_TEST(test_no_time_passing_moves_nothing_away_from_neutral);
    RUN_TEST(test_a_car_that_was_never_driven_is_at_standstill);
    RUN_TEST(test_sustained_driving_owes_coasting_time_in_proportion_to_the_pulse);
    RUN_TEST(test_a_flick_of_the_throttle_owes_only_the_speed_it_had_time_to_build);
    RUN_TEST(test_easing_off_slows_the_car_only_at_the_coasting_rate);
    RUN_TEST(test_a_full_brake_stops_the_car_sooner_than_coasting);
    RUN_TEST(test_a_light_brake_stops_the_car_no_sooner_than_coasting);
    RUN_TEST(test_stopping_time_never_goes_below_zero);
    RUN_TEST(test_forward_passes_straight_through);
    RUN_TEST(test_reverse_after_forward_brakes_then_releases_then_reverses);
    RUN_TEST(test_the_brake_is_held_for_as_long_as_the_car_is_rolling);
    RUN_TEST(test_once_reversing_the_stick_passes_straight_through);
    RUN_TEST(test_driving_forward_again_rearms_the_sequence);
    RUN_TEST(test_a_short_dab_of_brake_never_reaches_reverse);
    RUN_TEST(test_a_pulse_inside_the_neutral_band_does_not_count_as_braking);
    RUN_TEST(test_a_forward_pulse_inside_the_neutral_band_does_not_rearm_the_sequence);
    RUN_TEST(test_a_gentle_start_is_kicked_then_settles_to_the_stick);
    RUN_TEST(test_a_gentle_reverse_start_is_kicked_backwards);
    RUN_TEST(test_a_start_stronger_than_the_kick_is_left_alone);
    RUN_TEST(test_a_running_motor_is_not_kicked_again);
    RUN_TEST(test_returning_to_neutral_rearms_the_kick_once_the_car_has_stopped);
    RUN_TEST(test_a_car_still_rolling_is_not_kicked);
    RUN_TEST(test_a_request_inside_the_neutral_band_is_not_kicked);
    RUN_TEST(test_a_brake_is_never_kicked);
    RUN_TEST(test_a_brake_on_a_rolling_car_takes_effect_in_one_pass);
    RUN_TEST(test_the_first_reverse_pull_on_a_standing_car_is_ramped);
    RUN_TEST(test_a_light_brake_is_held_longer_than_a_full_one);
    RUN_TEST(test_a_gentle_start_soon_after_a_flick_is_still_kicked);
    RUN_TEST(test_a_held_brake_lasts_until_the_car_is_estimated_stopped_then_reverses);
    RUN_TEST(test_reverse_after_the_brake_is_ramped_and_kicked);
    RUN_TEST(test_lifting_and_reapplying_the_throttle_while_rolling_is_not_kicked);
    RUN_TEST(test_a_stick_resting_on_the_edge_of_the_deadzone_never_kicks);
    RUN_TEST(test_a_failsafe_neutral_does_not_forget_that_the_car_is_rolling);
    return UNITY_END();
}
