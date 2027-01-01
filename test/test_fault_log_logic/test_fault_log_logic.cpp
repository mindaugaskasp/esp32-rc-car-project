#include <unity.h>
#include "drivers/debug/FaultLogLogic.h"

static FaultHistory history;

void setUp() { history = FaultHistory{}; }
void tearDown() {}

void test_the_newest_fault_comes_first() {
    addFault(history, Fault::LinkLost, 3, 5);
    addFault(history, Fault::CarRestarted, 9, 7);
    TEST_ASSERT_EQUAL_INT(2, history.count);
    TEST_ASSERT_TRUE(history.records[0].fault == Fault::CarRestarted);
    TEST_ASSERT_TRUE(history.records[1].fault == Fault::LinkLost);
    TEST_ASSERT_EQUAL_INT(3, history.records[1].detail);
}

void test_the_same_fault_again_counts_up() {
    addFault(history, Fault::CarSignalGap, 0, 5);
    addFault(history, Fault::CarSignalGap, 0, 8);
    TEST_ASSERT_EQUAL_INT(1, history.count);
    TEST_ASSERT_EQUAL_INT(2, history.records[0].times);
    TEST_ASSERT_EQUAL_INT(8, history.records[0].minutesAfterStart);
}

void test_faults_that_alternate_push_nothing_out() {
    addFault(history, Fault::CarRestarted, 9, 1);
    for (int round = 0; round < FAULT_KEPT_COUNT; round++) {
        addFault(history, Fault::LinkLost, 2, 3);
        addFault(history, Fault::BadChannel, 30, 3);
    }
    TEST_ASSERT_EQUAL_INT(3, history.count);
    TEST_ASSERT_TRUE(history.records[0].fault == Fault::BadChannel);
    TEST_ASSERT_TRUE(history.records[1].fault == Fault::LinkLost);
    TEST_ASSERT_EQUAL_INT(FAULT_KEPT_COUNT, history.records[1].times);
    TEST_ASSERT_TRUE(history.records[2].fault == Fault::CarRestarted);
}

void test_the_same_fault_in_another_session_is_a_new_one() {
    addFault(history, Fault::CarSignalGap, 0, 5);
    history.session++;
    addFault(history, Fault::CarSignalGap, 0, 1);
    TEST_ASSERT_EQUAL_INT(2, history.count);
    TEST_ASSERT_EQUAL_INT(1, history.records[0].times);
    TEST_ASSERT_EQUAL_INT(0, getSessionsAgo(history, history.records[0]));
    TEST_ASSERT_EQUAL_INT(1, getSessionsAgo(history, history.records[1]));
}

void test_the_oldest_fault_drops_out() {
    for (int session = 0; session <= FAULT_KEPT_COUNT; session++) {
        history.session = static_cast<uint16_t>(session);
        addFault(history, Fault::LinkLost, 1, 0);
    }
    TEST_ASSERT_EQUAL_INT(FAULT_KEPT_COUNT, history.count);
    TEST_ASSERT_EQUAL_INT(1, history.records[FAULT_KEPT_COUNT - 1].session);
}

void test_sessions_ago_survives_the_counter_wrapping() {
    history.session = UINT16_MAX;
    addFault(history, Fault::LinkLost, 1, 0);
    history.session = 1;
    TEST_ASSERT_EQUAL_INT(2, getSessionsAgo(history, history.records[0]));
}

void test_long_outages_stop_at_the_highest_value() {
    TEST_ASSERT_EQUAL_INT(3, computeCappedDetail(3));
    TEST_ASSERT_EQUAL_INT(UINT8_MAX, computeCappedDetail(100000));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_the_newest_fault_comes_first);
    RUN_TEST(test_the_same_fault_again_counts_up);
    RUN_TEST(test_faults_that_alternate_push_nothing_out);
    RUN_TEST(test_the_same_fault_in_another_session_is_a_new_one);
    RUN_TEST(test_the_oldest_fault_drops_out);
    RUN_TEST(test_sessions_ago_survives_the_counter_wrapping);
    RUN_TEST(test_long_outages_stop_at_the_highest_value);
    return UNITY_END();
}
