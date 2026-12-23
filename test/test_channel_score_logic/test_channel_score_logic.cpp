#include <unity.h>
#include "comm/ChannelScoreLogic.h"

void setUp() {}
void tearDown() {}

void test_a_network_counts_fully_on_its_own_channel() {
    TEST_ASSERT_EQUAL(70, overlapWeightedScore(70, 0));
}

void test_the_score_falls_with_each_channel_of_distance() {
    for (int distance = 1; distance < WIFI_CHANNEL_OVERLAP_SPAN; distance++) {
        TEST_ASSERT_LESS_THAN(overlapWeightedScore(70, distance - 1), overlapWeightedScore(70, distance));
        TEST_ASSERT_GREATER_THAN(0, overlapWeightedScore(70, distance));
    }
}

void test_channels_a_full_span_apart_do_not_disturb_each_other() {
    TEST_ASSERT_EQUAL(0, overlapWeightedScore(70, WIFI_CHANNEL_OVERLAP_SPAN));
    TEST_ASSERT_EQUAL(0, overlapWeightedScore(70, 12));
}

void test_distance_is_symmetric() {
    TEST_ASSERT_EQUAL(overlapWeightedScore(70, 2), overlapWeightedScore(70, -2));
}

// The case the unweighted score got wrong: networks on 1 and 6 make 3 look empty.
void test_a_channel_between_two_busy_ones_is_not_scored_as_clear() {
    const int scoreOnChannel3 = overlapWeightedScore(70, 3 - 1) + overlapWeightedScore(70, 6 - 3);
    const int scoreOnChannel11 = overlapWeightedScore(70, 11 - 1) + overlapWeightedScore(70, 11 - 6);
    TEST_ASSERT_GREATER_THAN(scoreOnChannel11, scoreOnChannel3);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_a_network_counts_fully_on_its_own_channel);
    RUN_TEST(test_the_score_falls_with_each_channel_of_distance);
    RUN_TEST(test_channels_a_full_span_apart_do_not_disturb_each_other);
    RUN_TEST(test_distance_is_symmetric);
    RUN_TEST(test_a_channel_between_two_busy_ones_is_not_scored_as_clear);
    return UNITY_END();
}
