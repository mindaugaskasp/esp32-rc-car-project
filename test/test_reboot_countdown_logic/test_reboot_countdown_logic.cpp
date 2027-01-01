#include <unity.h>
#include "app/RebootCountdownLogic.h"

void setUp() {}
void tearDown() {}

void test_the_countdown_starts_at_its_full_length() {
    TEST_ASSERT_EQUAL(REBOOT_COUNTDOWN_SECONDS, computeRebootSecondsRemaining(0));
}

void test_each_second_shows_for_a_whole_second() {
    TEST_ASSERT_EQUAL(REBOOT_COUNTDOWN_SECONDS, computeRebootSecondsRemaining(REBOOT_MILLIS_PER_SECOND - 1));
    TEST_ASSERT_EQUAL(REBOOT_COUNTDOWN_SECONDS - 1, computeRebootSecondsRemaining(REBOOT_MILLIS_PER_SECOND));
}

void test_the_last_second_shows_one() {
    TEST_ASSERT_EQUAL(1, computeRebootSecondsRemaining(REBOOT_COUNTDOWN_SECONDS * REBOOT_MILLIS_PER_SECOND - 1));
}

void test_the_restart_is_due_when_the_countdown_ends() {
    TEST_ASSERT_EQUAL(0, computeRebootSecondsRemaining(REBOOT_COUNTDOWN_SECONDS * REBOOT_MILLIS_PER_SECOND));
    TEST_ASSERT_EQUAL(0, computeRebootSecondsRemaining(REBOOT_COUNTDOWN_SECONDS * REBOOT_MILLIS_PER_SECOND * 10));
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_the_countdown_starts_at_its_full_length);
    RUN_TEST(test_each_second_shows_for_a_whole_second);
    RUN_TEST(test_the_last_second_shows_one);
    RUN_TEST(test_the_restart_is_due_when_the_countdown_ends);
    return UNITY_END();
}
