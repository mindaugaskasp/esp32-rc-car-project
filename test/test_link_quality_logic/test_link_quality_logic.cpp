#include <unity.h>
#include "comm/LinkQualityLogic.h"

void setUp() {}
void tearDown() {}

void test_consecutive_commands_lose_nothing() {
    TEST_ASSERT_EQUAL_UINT16(0, countLostFrames(10, 11));
}

void test_a_gap_counts_the_missing_commands() {
    TEST_ASSERT_EQUAL_UINT16(3, countLostFrames(10, 14));
}

void test_sequence_wraps_without_counting_a_loss() {
    TEST_ASSERT_EQUAL_UINT16(0, countLostFrames(65535, 0));
    TEST_ASSERT_EQUAL_UINT16(1, countLostFrames(65535, 1));
}

void test_a_repeated_sequence_number_loses_nothing() {
    TEST_ASSERT_EQUAL_UINT16(0, countLostFrames(10, 10));
}

void test_transmitter_restart_is_not_counted_as_loss() {
    TEST_ASSERT_EQUAL_UINT16(0, countLostFrames(40000, 3));
    TEST_ASSERT_EQUAL_UINT16(0, countLostFrames(10, static_cast<uint16_t>(11 + FRAME_SEQUENCE_RESYNC_GAP)));
}

void test_loss_percent_is_the_undelivered_share() {
    TEST_ASSERT_EQUAL(0, computeLossPercent(100, 0));
    TEST_ASSERT_EQUAL(25, computeLossPercent(75, 25));
    TEST_ASSERT_EQUAL(100, computeLossPercent(0, 8));
}

void test_loss_percent_is_unknown_when_nothing_was_sent() {
    TEST_ASSERT_EQUAL(-1, computeLossPercent(0, 0));
}

void test_round_trip_excludes_the_time_the_car_held_the_command() {
    TEST_ASSERT_EQUAL(1800, computeRoundTripMicros(101800, 1000, 99000));
}

void test_round_trip_never_goes_negative() {
    TEST_ASSERT_EQUAL(0, computeRoundTripMicros(1010, 1000, 50));
}

void test_round_trip_is_unknown_without_a_usable_timestamp() {
    TEST_ASSERT_EQUAL(-1, computeRoundTripMicros(1000, 0, 0));
    TEST_ASSERT_EQUAL(-1, computeRoundTripMicros(1000, 2000, 0));
    TEST_ASSERT_EQUAL(-1, computeRoundTripMicros(LONGEST_ROUND_TRIP_MICROS + 2, 1, 0));
}

void test_round_trip_survives_the_microsecond_counter_wrapping() {
    const uint32_t sentJustBeforeWrap = UINT32_MAX - 499;
    TEST_ASSERT_EQUAL(2000, computeRoundTripMicros(1500, sentJustBeforeWrap, 0));
}

void test_microseconds_round_to_the_nearest_millisecond() {
    TEST_ASSERT_EQUAL(1, computeRoundedMillisFromMicros(1499));
    TEST_ASSERT_EQUAL(2, computeRoundedMillisFromMicros(1500));
    TEST_ASSERT_EQUAL(0, computeRoundedMillisFromMicros(0));
}

void test_counter_increase_is_the_growth_since_the_previous_reading() {
    uint32_t previousCount = 10;
    TEST_ASSERT_EQUAL_UINT32(5, takeCounterIncrease(previousCount, 15));
    TEST_ASSERT_EQUAL_UINT32(0, takeCounterIncrease(previousCount, 15));
    TEST_ASSERT_EQUAL_UINT32(1, takeCounterIncrease(previousCount, 16));
}

void test_uptime_going_backwards_means_the_car_rebooted() {
    TEST_ASSERT_TRUE(hasCarRebooted(120, 3));
    TEST_ASSERT_FALSE(hasCarRebooted(120, 121));
    TEST_ASSERT_FALSE(hasCarRebooted(UINT16_MAX, UINT16_MAX));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_consecutive_commands_lose_nothing);
    RUN_TEST(test_a_gap_counts_the_missing_commands);
    RUN_TEST(test_sequence_wraps_without_counting_a_loss);
    RUN_TEST(test_a_repeated_sequence_number_loses_nothing);
    RUN_TEST(test_transmitter_restart_is_not_counted_as_loss);
    RUN_TEST(test_loss_percent_is_the_undelivered_share);
    RUN_TEST(test_loss_percent_is_unknown_when_nothing_was_sent);
    RUN_TEST(test_round_trip_excludes_the_time_the_car_held_the_command);
    RUN_TEST(test_round_trip_never_goes_negative);
    RUN_TEST(test_round_trip_is_unknown_without_a_usable_timestamp);
    RUN_TEST(test_round_trip_survives_the_microsecond_counter_wrapping);
    RUN_TEST(test_microseconds_round_to_the_nearest_millisecond);
    RUN_TEST(test_counter_increase_is_the_growth_since_the_previous_reading);
    RUN_TEST(test_uptime_going_backwards_means_the_car_rebooted);
    return UNITY_END();
}
