#include <unity.h>
#include "comm/ChannelScoreLogic.h"

void setUp() {}
void tearDown() {}

void test_a_network_counts_fully_on_its_own_channel() {
    TEST_ASSERT_EQUAL(70, computeOverlapWeightedScore(70, 0));
}

void test_the_score_falls_with_each_channel_of_distance() {
    for (int distance = 1; distance < WIFI_CHANNEL_OVERLAP_SPAN; distance++) {
        TEST_ASSERT_LESS_THAN(computeOverlapWeightedScore(70, distance - 1), computeOverlapWeightedScore(70, distance));
        TEST_ASSERT_GREATER_THAN(0, computeOverlapWeightedScore(70, distance));
    }
}

void test_channels_a_full_span_apart_do_not_disturb_each_other() {
    TEST_ASSERT_EQUAL(0, computeOverlapWeightedScore(70, WIFI_CHANNEL_OVERLAP_SPAN));
    TEST_ASSERT_EQUAL(0, computeOverlapWeightedScore(70, 12));
}

void test_distance_is_symmetric() {
    TEST_ASSERT_EQUAL(computeOverlapWeightedScore(70, 2), computeOverlapWeightedScore(70, -2));
}

// The case the unweighted score got wrong: networks on 1 and 6 make 3 look empty.
void test_a_channel_between_two_busy_ones_is_not_scored_as_clear() {
    const int scoreOnChannel3 = computeOverlapWeightedScore(70, 3 - 1) + computeOverlapWeightedScore(70, 6 - 3);
    const int scoreOnChannel11 = computeOverlapWeightedScore(70, 11 - 1) + computeOverlapWeightedScore(70, 11 - 6);
    TEST_ASSERT_GREATER_THAN(scoreOnChannel11, scoreOnChannel3);
}

void test_stronger_networks_score_higher_and_inaudible_ones_score_nothing() {
    TEST_ASSERT_GREATER_THAN(computeCongestionScoreForRssi(-80), computeCongestionScoreForRssi(-30));
    TEST_ASSERT_EQUAL(0, computeCongestionScoreForRssi(-RSSI_SCORE_BASE));
    TEST_ASSERT_EQUAL(0, computeCongestionScoreForRssi(-RSSI_SCORE_BASE - 20));
}

static int quality(ChannelQuality value) {
    return static_cast<int>(value);
}

void test_an_undisturbed_channel_is_excellent() {
    TEST_ASSERT_EQUAL(quality(ChannelQuality::Excellent), quality(computeChannelQuality(0)));
}

void test_quality_follows_the_strongest_disturbing_network() {
    const int faint = computeCongestionScoreForRssi(CHANNEL_QUALITY_GOOD_BELOW_DBM - 1);
    const int moderate = computeCongestionScoreForRssi(CHANNEL_QUALITY_GOOD_BELOW_DBM);
    const int strong = computeCongestionScoreForRssi(CHANNEL_QUALITY_FAIR_BELOW_DBM);
    TEST_ASSERT_EQUAL(quality(ChannelQuality::Good), quality(computeChannelQuality(faint)));
    TEST_ASSERT_EQUAL(quality(ChannelQuality::Fair), quality(computeChannelQuality(moderate)));
    TEST_ASSERT_EQUAL(quality(ChannelQuality::Fair), quality(computeChannelQuality(strong - 1)));
    TEST_ASSERT_EQUAL(quality(ChannelQuality::Poor), quality(computeChannelQuality(strong)));
}

// The case the summed score got wrong: many faint networks nearby read as "Poor".
void test_a_strong_network_two_channels_away_rates_like_a_weaker_one_on_channel() {
    const int strongNeighbour = computeOverlapWeightedScore(computeCongestionScoreForRssi(-50), 2);
    TEST_ASSERT_EQUAL(quality(ChannelQuality::Fair), quality(computeChannelQuality(strongNeighbour)));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_a_network_counts_fully_on_its_own_channel);
    RUN_TEST(test_the_score_falls_with_each_channel_of_distance);
    RUN_TEST(test_channels_a_full_span_apart_do_not_disturb_each_other);
    RUN_TEST(test_distance_is_symmetric);
    RUN_TEST(test_a_channel_between_two_busy_ones_is_not_scored_as_clear);
    RUN_TEST(test_stronger_networks_score_higher_and_inaudible_ones_score_nothing);
    RUN_TEST(test_an_undisturbed_channel_is_excellent);
    RUN_TEST(test_quality_follows_the_strongest_disturbing_network);
    RUN_TEST(test_a_strong_network_two_channels_away_rates_like_a_weaker_one_on_channel);
    return UNITY_END();
}
