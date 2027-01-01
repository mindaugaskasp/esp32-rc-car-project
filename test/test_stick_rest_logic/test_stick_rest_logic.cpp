#include <unity.h>
#include "drivers/controls/StickRestLogic.h"

void setUp() {}
void tearDown() {}

static const JoystickRest REST{{STEERING_CENTER_RAW, JOY_DEADZONE_X}, {THROTTLE_CENTER_RAW, JOY_DEADZONE_Y}};

void test_resting_sticks_are_not_touched() {
    TEST_ASSERT_TRUE(isJoystickAtRest(STEERING_CENTER_RAW, THROTTLE_CENTER_RAW, buildTouchRest(REST)));
}

void test_jitter_past_the_deadzone_is_no_touch() {
    TEST_ASSERT_TRUE(isJoystickAtRest(STEERING_CENTER_RAW + JOY_DEADZONE_X + 1,
                                      THROTTLE_CENTER_RAW - JOY_DEADZONE_Y - 1, buildTouchRest(REST)));
}

void test_either_stick_counts_in_both_directions() {
    const JoystickRest touchRest = buildTouchRest(REST);
    const int moved = STICK_TOUCH_DEFLECTION_RAW + 1;
    TEST_ASSERT_FALSE(isJoystickAtRest(STEERING_CENTER_RAW + moved, THROTTLE_CENTER_RAW, touchRest));
    TEST_ASSERT_FALSE(isJoystickAtRest(STEERING_CENTER_RAW - moved, THROTTLE_CENTER_RAW, touchRest));
    TEST_ASSERT_FALSE(isJoystickAtRest(STEERING_CENTER_RAW, THROTTLE_CENTER_RAW + moved, touchRest));
    TEST_ASSERT_FALSE(isJoystickAtRest(STEERING_CENTER_RAW, THROTTLE_CENTER_RAW - moved, touchRest));
}

// A worn stick may need a deadzone wider than the usual touch.
void test_a_wider_deadzone_is_kept() {
    const AxisRest worn{STEERING_CENTER_RAW, JOY_DEADZONE_MAX};
    TEST_ASSERT_EQUAL_INT(JOY_DEADZONE_MAX, buildTouchRest(worn).deadzoneRaw);
    TEST_ASSERT_EQUAL_INT(STEERING_CENTER_RAW, buildTouchRest(worn).centerRaw);
}

// --- A throttle still held when a driving screen opens ---

static const int FULL_THROTTLE_RAW = THROTTLE_JOY_MAX;

void test_a_held_throttle_does_not_drive() {
    ThrottleGate gate{true};
    TEST_ASSERT_EQUAL_INT(THROTTLE_CENTER_RAW, applyThrottleGate(gate, FULL_THROTTLE_RAW, REST.throttle));
    TEST_ASSERT_EQUAL_INT(THROTTLE_CENTER_RAW, applyThrottleGate(gate, FULL_THROTTLE_RAW, REST.throttle));
}

void test_a_throttle_let_go_once_drives_again() {
    ThrottleGate gate{true};
    applyThrottleGate(gate, FULL_THROTTLE_RAW, REST.throttle);
    applyThrottleGate(gate, THROTTLE_CENTER_RAW, REST.throttle);
    TEST_ASSERT_EQUAL_INT(FULL_THROTTLE_RAW, applyThrottleGate(gate, FULL_THROTTLE_RAW, REST.throttle));
}

// A stick whose rest point has drifted past its deadzone must not lock the throttle.
void test_a_drifted_rest_point_opens_the_gate() {
    ThrottleGate gate{true};
    applyThrottleGate(gate, THROTTLE_CENTER_RAW + JOY_DEADZONE_Y + 1, REST.throttle);
    TEST_ASSERT_FALSE(gate.isWaitingForRelease);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_resting_sticks_are_not_touched);
    RUN_TEST(test_jitter_past_the_deadzone_is_no_touch);
    RUN_TEST(test_either_stick_counts_in_both_directions);
    RUN_TEST(test_a_wider_deadzone_is_kept);
    RUN_TEST(test_a_held_throttle_does_not_drive);
    RUN_TEST(test_a_throttle_let_go_once_drives_again);
    RUN_TEST(test_a_drifted_rest_point_opens_the_gate);
    return UNITY_END();
}
