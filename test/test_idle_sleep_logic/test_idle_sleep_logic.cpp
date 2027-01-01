#include <unity.h>
#include "app/IdleSleepLogic.h"
#include "drivers/controls/AutoSleepLogic.h"

void setUp() {}
void tearDown() {}

// --- When to sleep ---

static const int IDLE_SECONDS = SLEEP_IDLE_SECONDS_DEFAULT;
static const unsigned long IDLE_MS = IDLE_SECONDS * 1000UL;

void test_remote_just_used_stays_awake() {
    TEST_ASSERT_FALSE(isSleepDue(5000, 5000, IDLE_SECONDS));
}

void test_remote_stays_awake_until_the_idle_time_is_full() {
    TEST_ASSERT_FALSE(isSleepDue(5000 + IDLE_MS - 1, 5000, IDLE_SECONDS));
    TEST_ASSERT_TRUE(isSleepDue(5000 + IDLE_MS, 5000, IDLE_SECONDS));
}

void test_the_chosen_time_is_the_one_that_counts() {
    TEST_ASSERT_TRUE(isSleepDue(SLEEP_IDLE_SECONDS_MIN * 1000UL, 0, SLEEP_IDLE_SECONDS_MIN));
    TEST_ASSERT_FALSE(isSleepDue(SLEEP_IDLE_SECONDS_MIN * 1000UL, 0, SLEEP_IDLE_SECONDS_MAX));
}

void test_idle_time_counts_on_when_millis_wraps() {
    const unsigned long justBeforeWrap = static_cast<unsigned long>(-1) - 999;
    TEST_ASSERT_FALSE(isSleepDue(justBeforeWrap + IDLE_MS - 1, justBeforeWrap, IDLE_SECONDS));
    TEST_ASSERT_TRUE(isSleepDue(justBeforeWrap + IDLE_MS, justBeforeWrap, IDLE_SECONDS));
}

// --- Choosing the time ---

void test_a_step_changes_the_time_by_one_increment() {
    TEST_ASSERT_EQUAL_INT(IDLE_SECONDS + SLEEP_IDLE_SECONDS_STEP, stepSleepIdleSeconds(IDLE_SECONDS, 1));
    TEST_ASSERT_EQUAL_INT(IDLE_SECONDS - SLEEP_IDLE_SECONDS_STEP, stepSleepIdleSeconds(IDLE_SECONDS, -1));
    TEST_ASSERT_EQUAL_INT(IDLE_SECONDS, stepSleepIdleSeconds(IDLE_SECONDS, 0));
}

void test_steps_stop_at_both_ends() {
    TEST_ASSERT_EQUAL_INT(SLEEP_IDLE_SECONDS_MAX, stepSleepIdleSeconds(SLEEP_IDLE_SECONDS_MAX, 1));
    TEST_ASSERT_EQUAL_INT(SLEEP_IDLE_SECONDS_MIN, stepSleepIdleSeconds(SLEEP_IDLE_SECONDS_MIN, -1));
}

void test_whole_steps_lead_from_the_default_to_both_ends() {
    TEST_ASSERT_EQUAL_INT(0, (SLEEP_IDLE_SECONDS_MAX - IDLE_SECONDS) % SLEEP_IDLE_SECONDS_STEP);
    TEST_ASSERT_EQUAL_INT(0, (IDLE_SECONDS - SLEEP_IDLE_SECONDS_MIN) % SLEEP_IDLE_SECONDS_STEP);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_remote_just_used_stays_awake);
    RUN_TEST(test_remote_stays_awake_until_the_idle_time_is_full);
    RUN_TEST(test_the_chosen_time_is_the_one_that_counts);
    RUN_TEST(test_idle_time_counts_on_when_millis_wraps);
    RUN_TEST(test_a_step_changes_the_time_by_one_increment);
    RUN_TEST(test_steps_stop_at_both_ends);
    RUN_TEST(test_whole_steps_lead_from_the_default_to_both_ends);
    return UNITY_END();
}
