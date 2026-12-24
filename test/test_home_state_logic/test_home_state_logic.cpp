#include <unity.h>
#include "comm/LinkQualityLogic.h"
#include "ui/HomeStateLogic.h"

void setUp() {}
void tearDown() {}

void test_a_linked_car_is_ready_once_armed() {
    TEST_ASSERT_TRUE(homeStateFor(true, true, false, true) == HomeState::Ready);
    TEST_ASSERT_TRUE(homeStateFor(true, false, false, true) == HomeState::NotArmed);
}

void test_a_car_never_heard_is_being_searched_for() {
    TEST_ASSERT_TRUE(homeStateFor(false, false, false, false) == HomeState::Searching);
}

void test_a_car_that_went_quiet_is_a_lost_link() {
    TEST_ASSERT_TRUE(homeStateFor(false, true, false, true) == HomeState::LinkLost);
}

void test_a_car_on_another_protocol_is_named_whether_or_not_it_was_heard_before() {
    TEST_ASSERT_TRUE(homeStateFor(false, false, true, false) == HomeState::OtherFirmware);
    TEST_ASSERT_TRUE(homeStateFor(false, false, true, true) == HomeState::OtherFirmware);
}

void test_only_ready_and_not_armed_count_as_linked() {
    TEST_ASSERT_TRUE(isCarLinkedIn(HomeState::Ready));
    TEST_ASSERT_TRUE(isCarLinkedIn(HomeState::NotArmed));
    TEST_ASSERT_FALSE(isCarLinkedIn(HomeState::Searching));
    TEST_ASSERT_FALSE(isCarLinkedIn(HomeState::LinkLost));
    TEST_ASSERT_FALSE(isCarLinkedIn(HomeState::OtherFirmware));
}

void test_unknown_signal_shows_no_bars() {
    TEST_ASSERT_EQUAL(0, signalBarCount(0));
}

void test_bars_follow_the_signal_thresholds() {
    TEST_ASSERT_EQUAL(SIGNAL_BAR_COUNT, signalBarCount(SIGNAL_FOUR_BARS_DBM));
    TEST_ASSERT_EQUAL(3, signalBarCount(SIGNAL_FOUR_BARS_DBM - 1));
    TEST_ASSERT_EQUAL(3, signalBarCount(SIGNAL_THREE_BARS_DBM));
    TEST_ASSERT_EQUAL(2, signalBarCount(SIGNAL_TWO_BARS_DBM));
    TEST_ASSERT_EQUAL(1, signalBarCount(SIGNAL_TWO_BARS_DBM - 1));
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_a_linked_car_is_ready_once_armed);
    RUN_TEST(test_a_car_never_heard_is_being_searched_for);
    RUN_TEST(test_a_car_that_went_quiet_is_a_lost_link);
    RUN_TEST(test_a_car_on_another_protocol_is_named_whether_or_not_it_was_heard_before);
    RUN_TEST(test_only_ready_and_not_armed_count_as_linked);
    RUN_TEST(test_unknown_signal_shows_no_bars);
    RUN_TEST(test_bars_follow_the_signal_thresholds);
    return UNITY_END();
}
