#include <unity.h>
#include "comm/LinkDiscoveryLogic.h"

void setUp() {}
void tearDown() {}

static int phase(LinkChannelPhase p) { return static_cast<int>(p); }

// --- Healthy link ---

void test_recent_traffic_stays_operational() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Operational, 0, 0,
                                                    RECEIVER_DISCOVERY_WINDOWS)));
}

void test_traffic_just_inside_the_window_stays_operational() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                    LINK_DISCOVERY_ALTERNATE_AFTER_MS - 1,
                                                    0, RECEIVER_DISCOVERY_WINDOWS)));
}

// --- Alternating ---

void test_silence_past_the_threshold_leaves_the_operational_channel() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Operational,
                                                    LINK_DISCOVERY_ALTERNATE_AFTER_MS,
                                                    LINK_DISCOVERY_ALTERNATE_MS,
                                                    RECEIVER_DISCOVERY_WINDOWS)));
}

void test_phase_is_held_until_its_window_expires() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                    LINK_DISCOVERY_ALTERNATE_AFTER_MS,
                                                    LINK_DISCOVERY_ALTERNATE_MS - 1,
                                                    RECEIVER_DISCOVERY_WINDOWS)));
}

void test_alternating_flips_back_to_operational() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                    LINK_DISCOVERY_ALTERNATE_AFTER_MS,
                                                    LINK_DISCOVERY_ALTERNATE_MS,
                                                    RECEIVER_DISCOVERY_WINDOWS)));
}

void test_transmitter_holds_discovery_longer_than_the_receiver() {
    // The same elapsed time that ends a receiver discovery window must NOT end the
    // transmitter's — that asymmetry is what guarantees the windows overlap.
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                    LINK_DISCOVERY_ALTERNATE_AFTER_MS,
                                                    LINK_DISCOVERY_ALTERNATE_MS,
                                                    TRANSMITTER_DISCOVERY_WINDOWS)));
}

// --- Camping ---

void test_sustained_silence_camps_on_discovery() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Operational,
                                                    LINK_DISCOVERY_CAMP_AFTER_MS, 0,
                                                    TRANSMITTER_DISCOVERY_WINDOWS)));
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Operational,
                                                    LINK_LAST_CHANNEL_HOLD_MS, 0,
                                                    RECEIVER_DISCOVERY_WINDOWS)));
}

void test_car_keeps_returning_to_its_last_channel_after_the_transmitter_camps() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                    LINK_LAST_CHANNEL_HOLD_MS - 1,
                                                    LINK_DISCOVERY_ALTERNATE_MS,
                                                    RECEIVER_DISCOVERY_WINDOWS)));
}

void test_camping_never_leaves_the_discovery_channel() {
    for (unsigned long elapsed = 0; elapsed <= 10 * LINK_DISCOVERY_ADVERTISE_MS;
         elapsed += LINK_DISCOVERY_ALTERNATE_MS) {
        TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                          phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                        LINK_LAST_CHANNEL_HOLD_MS + elapsed,
                                                        elapsed, RECEIVER_DISCOVERY_WINDOWS)));
        TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                          phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery,
                                                        LINK_DISCOVERY_CAMP_AFTER_MS + elapsed,
                                                        elapsed, TRANSMITTER_DISCOVERY_WINDOWS)));
    }
}

void test_both_boards_camp_so_they_always_converge() {
    // Whatever phase each board is in when its camp deadline passes, it is asked for
    // Discovery — the property the whole fallback rests on.
    const LinkChannelPhase phases[] = {LinkChannelPhase::Operational, LinkChannelPhase::Discovery};
    for (LinkChannelPhase transmitter : phases) {
        for (LinkChannelPhase receiver : phases) {
            TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                              phase(getNextLinkChannelPhase(transmitter, LINK_DISCOVERY_CAMP_AFTER_MS,
                                                            0, TRANSMITTER_DISCOVERY_WINDOWS)));
            TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                              phase(getNextLinkChannelPhase(receiver, LINK_LAST_CHANNEL_HOLD_MS,
                                                            0, RECEIVER_DISCOVERY_WINDOWS)));
        }
    }
}

// --- Recovery ---

void test_traffic_after_camping_returns_to_operational() {
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery, 0, 0,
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
    const unsigned long longSilenceMs = LINK_LAST_CHANNEL_HOLD_MS + 1;
    TEST_ASSERT_EQUAL(0, computeSilenceForChannelSchedule(longSilenceMs, 100));
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Operational,
                                                    computeSilenceForChannelSchedule(longSilenceMs, 100), 100,
                                                    RECEIVER_DISCOVERY_WINDOWS)));
}

void test_a_joined_car_is_still_listening_when_the_advertisement_window_closes() {
    const unsigned long longSilenceMs = LINK_LAST_CHANNEL_HOLD_MS + 1;
    const unsigned long firstCommandDueMs = LINK_DISCOVERY_ADVERTISE_MS + LINK_DISCOVERY_FIRST_COMMAND_MARGIN_MS;
    const unsigned long silentMs = computeSilenceForChannelSchedule(longSilenceMs, firstCommandDueMs - 1);
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Operational, silentMs, firstCommandDueMs - 1,
                                                    RECEIVER_DISCOVERY_WINDOWS)));
}

void test_a_joined_car_goes_looking_once_the_transmitter_is_overdue() {
    const unsigned long longSilenceMs = LINK_LAST_CHANNEL_HOLD_MS + 1;
    const unsigned long overdueMs = LINK_DISCOVERY_JOIN_GRACE_MS + LINK_DISCOVERY_ALTERNATE_AFTER_MS;
    TEST_ASSERT_EQUAL(LINK_DISCOVERY_ALTERNATE_AFTER_MS, computeSilenceForChannelSchedule(longSilenceMs, overdueMs));
}

void test_a_car_receiving_commands_on_its_channel_ignores_advertisements() {
    TEST_ASSERT_FALSE(shouldHeedAdvertisement(LinkChannelPhase::Operational, true, 0));
    TEST_ASSERT_FALSE(shouldHeedAdvertisement(LinkChannelPhase::Operational, true, COMMAND_LOSS_TIMEOUT_MS));
}

void test_a_car_without_a_transmitter_heeds_advertisements() {
    TEST_ASSERT_TRUE(shouldHeedAdvertisement(LinkChannelPhase::Operational, true, COMMAND_LOSS_TIMEOUT_MS + 1));
    TEST_ASSERT_TRUE(shouldHeedAdvertisement(LinkChannelPhase::Operational, false, 0));
}

void test_a_car_on_the_discovery_channel_heeds_advertisements_even_while_commands_arrive() {
    TEST_ASSERT_TRUE(shouldHeedAdvertisement(LinkChannelPhase::Discovery, true, 0));
}

void test_a_command_after_joining_is_what_the_schedule_counts() {
    TEST_ASSERT_EQUAL(40, computeSilenceForChannelSchedule(40, 5000));
}

// --- Starting with only the last channel ---

void test_a_car_starting_on_its_last_channel_alternates_at_once() {
    const unsigned long silentMs = computeSilenceWhileSearchingFromStart(0, 0);
    TEST_ASSERT_EQUAL(LINK_DISCOVERY_ALTERNATE_AFTER_MS, silentMs);
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Operational),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Discovery, silentMs,
                                                    LINK_DISCOVERY_ALTERNATE_MS, RECEIVER_DISCOVERY_WINDOWS)));
}

void test_a_car_starting_on_its_last_channel_camps_once_the_hold_has_passed() {
    const unsigned long sinceStartMs = LINK_LAST_CHANNEL_HOLD_MS;
    TEST_ASSERT_EQUAL(phase(LinkChannelPhase::Discovery),
                      phase(getNextLinkChannelPhase(LinkChannelPhase::Operational,
                                                    computeSilenceWhileSearchingFromStart(sinceStartMs, sinceStartMs),
                                                    0, RECEIVER_DISCOVERY_WINDOWS)));
}

void test_a_command_ends_the_search_from_start() {
    TEST_ASSERT_EQUAL(40, computeSilenceWhileSearchingFromStart(40, 5000));
}

void test_a_starting_remote_calls_for_longer_than_the_car_stays_away() {
    TEST_ASSERT_GREATER_THAN(RECEIVER_DISCOVERY_WINDOWS.discoveryMs, LINK_LAST_CHANNEL_CALL_MS);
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
    RUN_TEST(test_car_keeps_returning_to_its_last_channel_after_the_transmitter_camps);
    RUN_TEST(test_camping_never_leaves_the_discovery_channel);
    RUN_TEST(test_both_boards_camp_so_they_always_converge);
    RUN_TEST(test_traffic_after_camping_returns_to_operational);
    RUN_TEST(test_car_waits_on_the_discovery_channel_for_a_command);
    RUN_TEST(test_car_joins_as_soon_as_a_command_arrives);
    RUN_TEST(test_car_joins_alone_when_no_command_comes);
    RUN_TEST(test_joining_a_channel_restarts_the_wait_for_the_transmitter);
    RUN_TEST(test_a_joined_car_is_still_listening_when_the_advertisement_window_closes);
    RUN_TEST(test_a_joined_car_goes_looking_once_the_transmitter_is_overdue);
    RUN_TEST(test_a_car_receiving_commands_on_its_channel_ignores_advertisements);
    RUN_TEST(test_a_car_without_a_transmitter_heeds_advertisements);
    RUN_TEST(test_a_car_on_the_discovery_channel_heeds_advertisements_even_while_commands_arrive);
    RUN_TEST(test_a_command_after_joining_is_what_the_schedule_counts);
    RUN_TEST(test_a_car_starting_on_its_last_channel_alternates_at_once);
    RUN_TEST(test_a_car_starting_on_its_last_channel_camps_once_the_hold_has_passed);
    RUN_TEST(test_a_command_ends_the_search_from_start);
    RUN_TEST(test_a_starting_remote_calls_for_longer_than_the_car_stays_away);
    return UNITY_END();
}
