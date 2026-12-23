#include <unity.h>
#include "comm/LinkDiscoveryLogic.h"

void setUp() {}
void tearDown() {}

static int phase(LinkChannelPhase p) { return static_cast<int>(p); }

// --- Healthy link ---

void test_recent_traffic_stays_operational() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Operational, 0, 0,
                                                 RECEIVER_DISCOVERY_WINDOWS)));
}

void test_traffic_just_inside_the_window_stays_operational() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                 LINK_DISCOVERY_ALTERNATE_AFTER_MS - 1,
                                                 0, RECEIVER_DISCOVERY_WINDOWS)));
}

// --- Alternating ---

void test_silence_past_the_threshold_leaves_the_operational_channel() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Operational,
                                                 LINK_DISCOVERY_ALTERNATE_AFTER_MS,
                                                 LINK_DISCOVERY_ALTERNATE_MS,
                                                 RECEIVER_DISCOVERY_WINDOWS)));
}

void test_phase_is_held_until_its_window_expires() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                 LINK_DISCOVERY_ALTERNATE_AFTER_MS,
                                                 LINK_DISCOVERY_ALTERNATE_MS - 1,
                                                 RECEIVER_DISCOVERY_WINDOWS)));
}

void test_alternating_flips_back_to_operational() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                 LINK_DISCOVERY_ALTERNATE_AFTER_MS,
                                                 LINK_DISCOVERY_ALTERNATE_MS,
                                                 RECEIVER_DISCOVERY_WINDOWS)));
}

void test_transmitter_holds_discovery_longer_than_the_receiver() {
    // The same elapsed time that ends a receiver discovery window must NOT end the
    // transmitter's — that asymmetry is what guarantees the windows overlap.
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                 LINK_DISCOVERY_ALTERNATE_AFTER_MS,
                                                 LINK_DISCOVERY_ALTERNATE_MS,
                                                 TRANSMITTER_DISCOVERY_WINDOWS)));
}

// --- Camping ---

void test_sustained_silence_camps_on_discovery() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Operational,
                                                 LINK_DISCOVERY_CAMP_AFTER_MS, 0,
                                                 RECEIVER_DISCOVERY_WINDOWS)));
}

void test_camping_never_leaves_the_discovery_channel() {
    for (unsigned long elapsed = 0; elapsed <= 10 * LINK_DISCOVERY_ADVERTISE_MS;
         elapsed += LINK_DISCOVERY_ALTERNATE_MS) {
        TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                          phase(nextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                     LINK_DISCOVERY_CAMP_AFTER_MS + elapsed,
                                                     elapsed, RECEIVER_DISCOVERY_WINDOWS)));
        TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                          phase(nextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                     LINK_DISCOVERY_CAMP_AFTER_MS + elapsed,
                                                     elapsed, TRANSMITTER_DISCOVERY_WINDOWS)));
    }
}

void test_both_boards_camp_so_they_always_converge() {
    // Whatever phase each board is in when the camp deadline passes, both are asked
    // for Discovery — the property the whole fallback rests on.
    const LinkChannelPhase phases[] = {LinkChannelPhase::Operational, LinkChannelPhase::Discovery};
    for (LinkChannelPhase transmitter : phases) {
        for (LinkChannelPhase receiver : phases) {
            TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                              phase(nextLinkChannelPhase(transmitter, LINK_DISCOVERY_CAMP_AFTER_MS,
                                                         0, TRANSMITTER_DISCOVERY_WINDOWS)));
            TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                              phase(nextLinkChannelPhase(receiver, LINK_DISCOVERY_CAMP_AFTER_MS,
                                                         0, RECEIVER_DISCOVERY_WINDOWS)));
        }
    }
}

// --- Recovery ---

void test_traffic_after_camping_returns_to_operational() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Discovery, 0, 0,
                                                 RECEIVER_DISCOVERY_WINDOWS)));
}

// --- Joining an advertised channel ---

void test_car_waits_on_the_discovery_channel_for_a_command() {
    TEST_ASSERT_FALSE(shouldJoinAdvertisedChannel(false, LINK_DISCOVERY_COMMAND_WAIT_MS - 1));
}

void test_car_joins_as_soon_as_a_command_arrives() {
    TEST_ASSERT_TRUE(shouldJoinAdvertisedChannel(true, 0));
}

void test_car_joins_alone_when_no_command_comes() {
    TEST_ASSERT_TRUE(shouldJoinAdvertisedChannel(false, LINK_DISCOVERY_COMMAND_WAIT_MS));
}

void test_joining_a_channel_restarts_the_wait_for_the_transmitter() {
    const unsigned long longSilenceMs = LINK_DISCOVERY_CAMP_AFTER_MS + 1;
    TEST_ASSERT_EQUAL(100, silenceForChannelSchedule(longSilenceMs, 100));
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(nextLinkChannelPhase(LinkChannelPhase::Operational,
                                                 silenceForChannelSchedule(longSilenceMs, 100), 100,
                                                 RECEIVER_DISCOVERY_WINDOWS)));
}

void test_a_command_after_joining_is_what_the_schedule_counts() {
    TEST_ASSERT_EQUAL(40, silenceForChannelSchedule(40, 5000));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_recent_traffic_stays_operational);
    RUN_TEST(test_traffic_just_inside_the_window_stays_operational);
    RUN_TEST(test_silence_past_the_threshold_leaves_the_operational_channel);
    RUN_TEST(test_phase_is_held_until_its_window_expires);
    RUN_TEST(test_alternating_flips_back_to_operational);
    RUN_TEST(test_transmitter_holds_discovery_longer_than_the_receiver);
    RUN_TEST(test_sustained_silence_camps_on_discovery);
    RUN_TEST(test_camping_never_leaves_the_discovery_channel);
    RUN_TEST(test_both_boards_camp_so_they_always_converge);
    RUN_TEST(test_traffic_after_camping_returns_to_operational);
    RUN_TEST(test_car_waits_on_the_discovery_channel_for_a_command);
    RUN_TEST(test_car_joins_as_soon_as_a_command_arrives);
    RUN_TEST(test_car_joins_alone_when_no_command_comes);
    RUN_TEST(test_joining_a_channel_restarts_the_wait_for_the_transmitter);
    RUN_TEST(test_a_command_after_joining_is_what_the_schedule_counts);
    return UNITY_END();
}
