#include <unity.h>
#include "drivers/controls/DriveModeClickLogic.h"
#include "drivers/controls/DriveModeLogic.h"

static DriveModeClickState state;

void setUp() { state = DriveModeClickState{}; }
void tearDown() {}

static const bool PRESSED = true;
static const bool RELEASED = false;
static const bool NEAR_REST = true;
static const bool DRIVING = false;

static bool clickAt(unsigned long nowMs, bool isPressed, bool isNearRest) {
    return isDriveModeClick(state, isPressed, isNearRest, nowMs);
}

void test_a_press_counts_once() {
    TEST_ASSERT_FALSE(clickAt(1000, PRESSED, NEAR_REST));
    TEST_ASSERT_TRUE(clickAt(1000 + NAV_GESTURE_MIN_HOLD_MS, PRESSED, NEAR_REST));
    TEST_ASSERT_FALSE(clickAt(5000, PRESSED, NEAR_REST));
}

void test_the_next_press_counts_again() {
    clickAt(1000, PRESSED, NEAR_REST);
    clickAt(1000 + NAV_GESTURE_MIN_HOLD_MS, PRESSED, NEAR_REST);
    clickAt(1200, RELEASED, NEAR_REST);
    clickAt(2000, PRESSED, NEAR_REST);
    TEST_ASSERT_TRUE(clickAt(2000 + NAV_GESTURE_MIN_HOLD_MS, PRESSED, NEAR_REST));
}

void test_a_bounce_does_not_count() {
    clickAt(1000, PRESSED, NEAR_REST);
    TEST_ASSERT_FALSE(clickAt(1000 + NAV_GESTURE_MIN_HOLD_MS - 1, RELEASED, NEAR_REST));
}

void test_a_press_while_driving_does_not_count() {
    clickAt(1000, PRESSED, DRIVING);
    TEST_ASSERT_FALSE(clickAt(1000 + NAV_GESTURE_MIN_HOLD_MS, PRESSED, DRIVING));
}

// The driver lets go of the throttle with the stick still held down.
void test_a_press_begun_while_driving_stays_without_effect() {
    clickAt(1000, PRESSED, DRIVING);
    TEST_ASSERT_FALSE(clickAt(2000, PRESSED, NEAR_REST));
}

void test_near_rest_covers_the_push_of_a_click() {
    const int center = THROTTLE_CENTER_RAW;
    TEST_ASSERT_TRUE(isThrottleNearRest(center + JOY_DEADZONE_Y + 1, center));
    TEST_ASSERT_TRUE(isThrottleNearRest(center - DRIVE_MODE_CLICK_THROTTLE_BAND_RAW, center));
    TEST_ASSERT_FALSE(isThrottleNearRest(center + DRIVE_MODE_CLICK_THROTTLE_BAND_RAW + 1, center));
}

void test_modes_go_round_from_slowest_to_fastest() {
    TEST_ASSERT_TRUE(getNextDriveMode(DriveMode::Turtle) == DriveMode::SuperSlow);
    TEST_ASSERT_TRUE(getNextDriveMode(DriveMode::Average) == DriveMode::FullPower);
    TEST_ASSERT_TRUE(getNextDriveMode(DriveMode::FullPower) == DriveMode::Turtle);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_a_press_counts_once);
    RUN_TEST(test_the_next_press_counts_again);
    RUN_TEST(test_a_bounce_does_not_count);
    RUN_TEST(test_a_press_while_driving_does_not_count);
    RUN_TEST(test_a_press_begun_while_driving_stays_without_effect);
    RUN_TEST(test_near_rest_covers_the_push_of_a_click);
    RUN_TEST(test_modes_go_round_from_slowest_to_fastest);
    return UNITY_END();
}
