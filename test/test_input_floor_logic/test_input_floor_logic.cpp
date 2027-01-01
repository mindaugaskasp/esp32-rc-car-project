#include <unity.h>
#include "../InputConditioningFixture.h"

void setUp() {}
void tearDown() {}

// --- Floor lifts the smallest non-zero output clear of an actuator's dead band ---

static const int FLOOR = 100;

static int flooredAxis(int raw) {
    return computeConditionedAxis(raw, CENTER, MIN_RAW, MAX_RAW, DEADZONE, 0, 500, FLOOR);
}

void test_floor_leaves_the_deadzone_exactly_at_center() {
    for (int raw = CENTER - DEADZONE; raw <= CENTER + DEADZONE; raw++) {
        TEST_ASSERT_EQUAL(COMMAND_CENTER, flooredAxis(raw));
    }
}

// The smallest deflection the floor can produce is the floor itself; a real first
// step out of the deadzone is already worth a little of the band above it.
void test_smallest_shaped_deflection_is_the_floor() {
    TEST_ASSERT_EQUAL(SPAN * FLOOR / RESPONSE_FULL_SCALE,
                      computeShapedDeflection(1, SPAN, 0, 500, FLOOR));
}

void test_first_step_outside_the_deadzone_starts_at_or_above_the_floor() {
    TEST_ASSERT_GREATER_OR_EQUAL(commandAbove(FLOOR, RESPONSE_FULL_SCALE),
                                 flooredAxis(CENTER + DEADZONE + 1));
    TEST_ASSERT_LESS_OR_EQUAL(commandBelow(FLOOR, RESPONSE_FULL_SCALE),
                              flooredAxis(CENTER - DEADZONE - 1));
}

void test_floor_lifts_the_first_step_above_the_unfloored_curve() {
    const int raw = CENTER + DEADZONE + 1;
    const int unfloored = computeConditionedAxis(raw, CENTER, MIN_RAW, MAX_RAW, DEADZONE, 0, 500,
                                                 RESPONSE_NO_FLOOR);
    TEST_ASSERT_GREATER_THAN(unfloored, flooredAxis(raw));
}

void test_floor_does_not_change_the_capped_endpoint() {
    TEST_ASSERT_EQUAL(commandAbove(1, 2), flooredAxis(MAX_RAW));
    TEST_ASSERT_EQUAL(commandBelow(1, 2), flooredAxis(MIN_RAW));
}

void test_zero_magnitude_is_never_lifted_by_the_floor() {
    TEST_ASSERT_EQUAL(0, computeShapedDeflection(0, SPAN, 0, RESPONSE_FULL_SCALE, FLOOR));
}

// A floor above the rate would run the curve backwards; it is clamped to the rate.
void test_floor_above_rate_is_clamped_to_the_rate() {
    const int rate = 300;
    const int atFloor = computeShapedDeflection(1, SPAN, 0, rate, RESPONSE_FULL_SCALE);
    const int atFull = computeShapedDeflection(SPAN, SPAN, 0, rate, RESPONSE_FULL_SCALE);
    TEST_ASSERT_EQUAL(SPAN * rate / RESPONSE_FULL_SCALE, atFloor);
    TEST_ASSERT_EQUAL(atFloor, atFull);
}

void test_floored_curve_never_falls_as_the_stick_rises() {
    int previous = flooredAxis(MIN_RAW);
    for (int raw = MIN_RAW + 1; raw <= MAX_RAW; raw++) {
        const int current = flooredAxis(raw);
        TEST_ASSERT_GREATER_OR_EQUAL(previous, current);
        previous = current;
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_floor_leaves_the_deadzone_exactly_at_center);
    RUN_TEST(test_smallest_shaped_deflection_is_the_floor);
    RUN_TEST(test_first_step_outside_the_deadzone_starts_at_or_above_the_floor);
    RUN_TEST(test_floor_lifts_the_first_step_above_the_unfloored_curve);
    RUN_TEST(test_floor_does_not_change_the_capped_endpoint);
    RUN_TEST(test_zero_magnitude_is_never_lifted_by_the_floor);
    RUN_TEST(test_floor_above_rate_is_clamped_to_the_rate);
    RUN_TEST(test_floored_curve_never_falls_as_the_stick_rises);
    return UNITY_END();
}
