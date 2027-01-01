#include <unity.h>
#include "ui/SpeedometerLogic.h"

void setUp() {}
void tearDown() {}

static const int RADIUS = 20;

static void assertPoint(int x, int y, const SpeedometerPoint& point) {
    TEST_ASSERT_EQUAL_INT(x, point.x);
    TEST_ASSERT_EQUAL_INT(y, point.y);
}

void test_dial_runs_from_left_over_the_top_to_the_right() {
    assertPoint(-RADIUS, 0, buildSpeedometerPoint(0, RADIUS));
    assertPoint(0, -RADIUS, buildSpeedometerPoint(50, RADIUS));
    assertPoint(RADIUS, 0, buildSpeedometerPoint(100, RADIUS));
}

void test_needle_starts_at_the_old_value_and_ends_at_the_new_one() {
    const NeedleSweep sweep = buildNeedleSweepTo(NeedleSweep{20, 20, 0}, 70, 1000);
    TEST_ASSERT_EQUAL_INT(20, computeNeedlePercent(sweep, 1000));
    TEST_ASSERT_EQUAL_INT(70, computeNeedlePercent(sweep, 1000 + NEEDLE_SWEEP_MS));
}

void test_needle_never_passes_its_goal_or_turns_back() {
    const NeedleSweep sweep = buildNeedleSweepTo(NeedleSweep{100, 100, 0}, 20, 0);
    int before = 100;
    for (unsigned long now = 0; now <= NEEDLE_SWEEP_MS; now += 50) {
        const int percent = computeNeedlePercent(sweep, now);
        TEST_ASSERT_LESS_OR_EQUAL(before, percent);
        TEST_ASSERT_GREATER_OR_EQUAL(20, percent);
        before = percent;
    }
}

void test_a_change_during_a_sweep_goes_on_from_where_the_needle_is() {
    const NeedleSweep first = buildNeedleSweepTo(NeedleSweep{}, 100, 0);
    const int reached = computeNeedlePercent(first, NEEDLE_SWEEP_MS / 2);
    const NeedleSweep second = buildNeedleSweepTo(first, 20, NEEDLE_SWEEP_MS / 2);
    TEST_ASSERT_EQUAL_INT(reached, computeNeedlePercent(second, NEEDLE_SWEEP_MS / 2));
}

void test_the_same_value_starts_no_sweep() {
    const NeedleSweep resting{70, 70, 0};
    TEST_ASSERT_FALSE(isNeedleSweeping(buildNeedleSweepTo(resting, 70, 10), 10));
}

void test_a_sweep_is_over_after_its_time() {
    const NeedleSweep sweep = buildNeedleSweepTo(NeedleSweep{}, 70, 1000);
    TEST_ASSERT_TRUE(isNeedleSweeping(sweep, 1000 + NEEDLE_SWEEP_MS - 1));
    TEST_ASSERT_FALSE(isNeedleSweeping(sweep, 1000 + NEEDLE_SWEEP_MS));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_dial_runs_from_left_over_the_top_to_the_right);
    RUN_TEST(test_needle_starts_at_the_old_value_and_ends_at_the_new_one);
    RUN_TEST(test_needle_never_passes_its_goal_or_turns_back);
    RUN_TEST(test_a_change_during_a_sweep_goes_on_from_where_the_needle_is);
    RUN_TEST(test_the_same_value_starts_no_sweep);
    RUN_TEST(test_a_sweep_is_over_after_its_time);
    return UNITY_END();
}
