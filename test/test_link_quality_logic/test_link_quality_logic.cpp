#include <unity.h>
#include "comm/LinkQualityLogic.h"

void setUp() {}
void tearDown() {}

void test_consecutive_commands_lose_nothing() {
    TEST_ASSERT_EQUAL_UINT16(0, countLostCommands(10, 11));
}

void test_a_gap_counts_the_missing_commands() {
    TEST_ASSERT_EQUAL_UINT16(3, countLostCommands(10, 14));
}

void test_sequence_wraps_without_counting_a_loss() {
    TEST_ASSERT_EQUAL_UINT16(0, countLostCommands(65535, 0));
    TEST_ASSERT_EQUAL_UINT16(1, countLostCommands(65535, 1));
}

void test_a_repeated_sequence_number_loses_nothing() {
    TEST_ASSERT_EQUAL_UINT16(0, countLostCommands(10, 10));
}

void test_transmitter_restart_is_not_counted_as_loss() {
    TEST_ASSERT_EQUAL_UINT16(0, countLostCommands(40000, 3));
    TEST_ASSERT_EQUAL_UINT16(0, countLostCommands(10, static_cast<uint16_t>(11 + COMMAND_SEQUENCE_RESYNC_GAP)));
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
    TEST_ASSERT_EQUAL(8, computeRoundTripMs(1100, 1000, 92));
}

void test_round_trip_never_goes_negative() {
    TEST_ASSERT_EQUAL(0, computeRoundTripMs(1010, 1000, 50));
}

void test_round_trip_is_unknown_without_a_usable_timestamp() {
    TEST_ASSERT_EQUAL(-1, computeRoundTripMs(1000, 0, 0));
    TEST_ASSERT_EQUAL(-1, computeRoundTripMs(1000, 2000, 0));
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
    return UNITY_END();
}
