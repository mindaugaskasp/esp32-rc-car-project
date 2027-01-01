#include <unity.h>
#include "comm/JoystickSendLogic.h"

static JoystickSendState state;

void setUp() { state = JoystickSendState{}; }
void tearDown() {}

// The tuned deadzones under test. Taken from config so the suite survives
// recalibration, and passed explicitly now that they are runtime-settable.
static const JoystickRest REST{{STEERING_CENTER_RAW, JOY_DEADZONE_X},
                               {THROTTLE_CENTER_RAW, JOY_DEADZONE_Y}};

static const int REST_X = STEERING_CENTER_RAW;
static const int REST_Y = THROTTLE_CENTER_RAW;
static const int FULL_FORWARD_Y = THROTTLE_JOY_MAX;

// Transmits one sample and advances the state, as the sender does.
static void transmit(int joystickX, int joystickY, unsigned long nowMs) {
    state = buildStateAfterJoystickSend(state, joystickX, joystickY, nowMs, REST);
}

// --- First send ---

void test_first_sample_always_sends() {
    TEST_ASSERT_TRUE(shouldSendJoystickSample(state, REST_X, REST_Y, 0, REST));
}

// --- Movement ---

void test_idle_stick_is_suppressed_between_repeats() {
    transmit(REST_X, REST_Y, 1000);
    TEST_ASSERT_FALSE(shouldSendJoystickSample(state, REST_X, REST_Y, 1000 + JOY_SEND_REPEAT_MS - 1, REST));
}

void test_moving_the_throttle_sends_immediately() {
    transmit(REST_X, REST_Y, 1000);
    TEST_ASSERT_TRUE(shouldSendJoystickSample(state, REST_X, REST_Y + JOY_DEADZONE_Y + 1, 1001, REST));
}

void test_movement_within_the_deadzone_does_not_send() {
    transmit(REST_X, REST_Y, 1000);
    TEST_ASSERT_FALSE(shouldSendJoystickSample(state, REST_X, REST_Y + JOY_DEADZONE_Y, 1001, REST));
}

void test_crossing_from_forward_to_reverse_sends_immediately() {
    const int forward = REST_Y + JOY_DEADZONE_Y + 50;
    const int reverse = REST_Y - JOY_DEADZONE_Y - 50;
    transmit(REST_X, forward, 1000);
    TEST_ASSERT_TRUE(shouldSendJoystickSample(state, REST_X, reverse, 1001, REST));
}

// --- Deflected stick repeats, so a dropped packet is covered ---

void test_held_throttle_repeats_on_the_cadence() {
    transmit(REST_X, FULL_FORWARD_Y, 1000);
    TEST_ASSERT_TRUE(shouldSendJoystickSample(state, REST_X, FULL_FORWARD_Y, 1000 + JOY_SEND_REPEAT_MS, REST));
}

void test_held_throttle_repeats_indefinitely() {
    unsigned long now = 1000;
    for (int repeat = 0; repeat < 20; repeat++) {
        transmit(REST_X, FULL_FORWARD_Y, now);
        now += JOY_SEND_REPEAT_MS;
        TEST_ASSERT_TRUE(shouldSendJoystickSample(state, REST_X, FULL_FORWARD_Y, now, REST));
    }
}

void test_held_steering_sends_every_tick() {
    const int deflected = STEERING_CENTER_RAW + JOY_DEADZONE_X + 100;
    transmit(deflected, REST_Y, 1000);
    TEST_ASSERT_TRUE(shouldSendJoystickSample(state, deflected, REST_Y, 1001, REST));
}

void test_slow_steering_change_below_the_deadzone_still_sends() {
    const int deflected = STEERING_CENTER_RAW + JOY_DEADZONE_X + 100;
    transmit(deflected, REST_Y, 1000);
    TEST_ASSERT_TRUE(shouldSendJoystickSample(state, deflected + 1, REST_Y, 1020, REST));
}

// --- Releasing the stick: the stop must be repeated, not sent once ---

void test_releasing_full_throttle_sends_the_stop_at_once() {
    transmit(REST_X, FULL_FORWARD_Y, 1000);
    TEST_ASSERT_TRUE(shouldSendJoystickSample(state, REST_X, REST_Y, 1001, REST));
}

void test_stop_is_retransmitted_so_one_lost_packet_cannot_strand_the_car() {
    transmit(REST_X, FULL_FORWARD_Y, 1000);
    unsigned long now = 1001;
    // The stop goes out, then must keep going out for a run of frames.
    for (int frame = 0; frame < JOY_NEUTRAL_REPEAT_FRAMES; frame++) {
        TEST_ASSERT_TRUE(shouldSendJoystickSample(state, REST_X, REST_Y, now, REST));
        transmit(REST_X, REST_Y, now);
        now += JOY_SEND_REPEAT_MS;
    }
}

void test_repeating_stops_once_the_stop_run_is_complete() {
    transmit(REST_X, FULL_FORWARD_Y, 1000);
    unsigned long now = 1001;
    for (int frame = 0; frame < JOY_NEUTRAL_REPEAT_FRAMES; frame++) {
        transmit(REST_X, REST_Y, now);
        now += JOY_SEND_REPEAT_MS;
    }
    TEST_ASSERT_FALSE(shouldSendJoystickSample(state, REST_X, REST_Y, now, REST));
}

void test_the_stop_run_covers_longer_than_one_repeat_interval() {
    // The whole point: the car must not be able to sit on a stale throttle for a
    // single dropped packet, so the stop is repeated over a real span of time.
    TEST_ASSERT_TRUE(JOY_NEUTRAL_REPEAT_FRAMES * JOY_SEND_REPEAT_MS >= 2 * JOY_SEND_REPEAT_MS);
}

// --- Per-axis centres ---

// Neutrality must be measured from each axis's OWN centre. Sharing one centre
// across both axes misclassified a deflected throttle as neutral, which stopped the
// stop command being repeated.
void test_throttle_neutrality_is_measured_from_the_throttle_centre() {
    TEST_ASSERT_TRUE(isJoystickAtRest(REST_X, THROTTLE_CENTER_RAW + JOY_DEADZONE_Y, REST));
    TEST_ASSERT_FALSE(isJoystickAtRest(REST_X, THROTTLE_CENTER_RAW + JOY_DEADZONE_Y + 1, REST));
    TEST_ASSERT_FALSE(isJoystickAtRest(REST_X, THROTTLE_CENTER_RAW - JOY_DEADZONE_Y - 1, REST));
}

void test_steering_neutrality_is_measured_from_the_steering_centre() {
    TEST_ASSERT_TRUE(isJoystickAtRest(STEERING_CENTER_RAW + JOY_DEADZONE_X, REST_Y, REST));
    TEST_ASSERT_FALSE(isJoystickAtRest(STEERING_CENTER_RAW + JOY_DEADZONE_X + 1, REST_Y, REST));
    TEST_ASSERT_FALSE(isJoystickAtRest(STEERING_CENTER_RAW - JOY_DEADZONE_X - 1, REST_Y, REST));
}

// A deflected throttle must keep being retransmitted, whatever the steering does.
void test_deflected_throttle_keeps_repeating_with_steering_centred() {
    const int deflected = THROTTLE_CENTER_RAW + JOY_DEADZONE_Y + 1;
    transmit(REST_X, deflected, 1000);
    TEST_ASSERT_TRUE(shouldSendJoystickSample(state, REST_X, deflected, 1000 + JOY_SEND_REPEAT_MS, REST));
}

void test_stick_at_its_own_rest_point_is_neutral() {
    TEST_ASSERT_TRUE(isJoystickAtRest(REST_X, REST_Y, REST));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_first_sample_always_sends);
    RUN_TEST(test_idle_stick_is_suppressed_between_repeats);
    RUN_TEST(test_moving_the_throttle_sends_immediately);
    RUN_TEST(test_movement_within_the_deadzone_does_not_send);
    RUN_TEST(test_crossing_from_forward_to_reverse_sends_immediately);
    RUN_TEST(test_held_throttle_repeats_on_the_cadence);
    RUN_TEST(test_held_throttle_repeats_indefinitely);
    RUN_TEST(test_held_steering_sends_every_tick);
    RUN_TEST(test_slow_steering_change_below_the_deadzone_still_sends);
    RUN_TEST(test_releasing_full_throttle_sends_the_stop_at_once);
    RUN_TEST(test_stop_is_retransmitted_so_one_lost_packet_cannot_strand_the_car);
    RUN_TEST(test_repeating_stops_once_the_stop_run_is_complete);
    RUN_TEST(test_the_stop_run_covers_longer_than_one_repeat_interval);
    RUN_TEST(test_throttle_neutrality_is_measured_from_the_throttle_centre);
    RUN_TEST(test_steering_neutrality_is_measured_from_the_steering_centre);
    RUN_TEST(test_deflected_throttle_keeps_repeating_with_steering_centred);
    RUN_TEST(test_stick_at_its_own_rest_point_is_neutral);
    return UNITY_END();
}
