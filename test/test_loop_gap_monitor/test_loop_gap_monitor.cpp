#include <unity.h>
#include "drivers/debug/LoopGapMonitor.h"

void setUp() {}
void tearDown() {}

void test_first_pass_has_no_gap_to_measure() {
    LoopGapMonitor monitor;
    monitor.notePass(5000);
    TEST_ASSERT_EQUAL(0, monitor.getLongestGapMs());
}

void test_longest_gap_is_kept_over_shorter_ones() {
    LoopGapMonitor monitor;
    monitor.notePass(100);
    monitor.notePass(102);
    monitor.notePass(140);
    monitor.notePass(141);
    TEST_ASSERT_EQUAL(38, monitor.getLongestGapMs());
}

void test_a_new_window_forgets_the_old_longest_gap() {
    LoopGapMonitor monitor;
    monitor.notePass(100);
    monitor.notePass(180);
    monitor.startWindow();
    TEST_ASSERT_EQUAL(0, monitor.getLongestGapMs());
}

void test_a_gap_spanning_the_window_boundary_is_still_measured() {
    LoopGapMonitor monitor;
    monitor.notePass(100);
    monitor.startWindow();
    monitor.notePass(160);
    TEST_ASSERT_EQUAL(60, monitor.getLongestGapMs());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_first_pass_has_no_gap_to_measure);
    RUN_TEST(test_longest_gap_is_kept_over_shorter_ones);
    RUN_TEST(test_a_new_window_forgets_the_old_longest_gap);
    RUN_TEST(test_a_gap_spanning_the_window_boundary_is_still_measured);
    return UNITY_END();
}
