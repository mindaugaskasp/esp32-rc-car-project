#include <unity.h>
#include "comm/LinkModeLogic.h"

void setUp() {}
void tearDown() {}

void test_wire_round_trip() {
    TEST_ASSERT_EQUAL_UINT8(0, encodeLinkMode(LinkPhyMode::Standard));
    TEST_ASSERT_EQUAL_UINT8(1, encodeLinkMode(LinkPhyMode::LongRange));
    TEST_ASSERT_TRUE(decodeLinkMode(0) == LinkPhyMode::Standard);
    TEST_ASSERT_TRUE(decodeLinkMode(1) == LinkPhyMode::LongRange);
}

void test_wire_unknown_value_is_standard() {
    // Any unexpected byte must decode to the safe fallback, never a stray LR.
    TEST_ASSERT_TRUE(decodeLinkMode(2) == LinkPhyMode::Standard);
    TEST_ASSERT_TRUE(decodeLinkMode(255) == LinkPhyMode::Standard);
}

void test_toggle() {
    TEST_ASSERT_TRUE(getToggledLinkMode(LinkPhyMode::Standard) == LinkPhyMode::LongRange);
    TEST_ASSERT_TRUE(getToggledLinkMode(LinkPhyMode::LongRange) == LinkPhyMode::Standard);
}

void test_rx_adopts_only_on_difference() {
    TEST_ASSERT_TRUE(shouldReceiverAdopt(LinkPhyMode::LongRange, LinkPhyMode::Standard));
    TEST_ASSERT_TRUE(shouldReceiverAdopt(LinkPhyMode::Standard, LinkPhyMode::LongRange));
    TEST_ASSERT_FALSE(shouldReceiverAdopt(LinkPhyMode::Standard, LinkPhyMode::Standard));
    TEST_ASSERT_FALSE(shouldReceiverAdopt(LinkPhyMode::LongRange, LinkPhyMode::LongRange));
}

void test_tx_adopts_only_after_rx_confirms() {
    // Desired LR, still on Standard, RX now reports LR -> switch.
    TEST_ASSERT_TRUE(shouldTransmitterAdopt(LinkPhyMode::LongRange, LinkPhyMode::LongRange, LinkPhyMode::Standard));
    // RX has not moved yet -> hold.
    TEST_ASSERT_FALSE(shouldTransmitterAdopt(LinkPhyMode::Standard, LinkPhyMode::LongRange, LinkPhyMode::Standard));
    // Already matched -> nothing to do.
    TEST_ASSERT_FALSE(shouldTransmitterAdopt(LinkPhyMode::LongRange, LinkPhyMode::LongRange, LinkPhyMode::LongRange));
    // Toggling back to Standard, RX reports Standard -> switch.
    TEST_ASSERT_TRUE(shouldTransmitterAdopt(LinkPhyMode::Standard, LinkPhyMode::Standard, LinkPhyMode::LongRange));
}

void test_no_revert_from_standard() {
    TEST_ASSERT_FALSE(shouldRevertToStandard(LinkPhyMode::Standard, false, 100000, 800));
    TEST_ASSERT_FALSE(shouldRevertToStandard(LinkPhyMode::Standard, true, 100000, 800));
}

void test_unconfirmed_long_range_reverts_after_the_timeout() {
    TEST_ASSERT_FALSE(shouldRevertToStandard(LinkPhyMode::LongRange, false, 799, 800));
    TEST_ASSERT_TRUE(shouldRevertToStandard(LinkPhyMode::LongRange, false, 800, 800));
}

// A dropout on a working Long Range link means range, so the mode is kept.
void test_confirmed_long_range_survives_any_silence() {
    TEST_ASSERT_FALSE(shouldRevertToStandard(LinkPhyMode::LongRange, true, 100000, 800));
}

void test_give_up_only_while_link_alive_and_mismatched() {
    // Alive link, request unacked past the deadline -> give up.
    TEST_ASSERT_TRUE(shouldTransmitterGiveUpRequest(LinkPhyMode::LongRange, LinkPhyMode::Standard, true, 3000, 3000));
    // Not yet at the deadline.
    TEST_ASSERT_FALSE(shouldTransmitterGiveUpRequest(LinkPhyMode::LongRange, LinkPhyMode::Standard, true, 2999, 3000));
    // Link dead -> the revert path handles it, not give-up.
    TEST_ASSERT_FALSE(shouldTransmitterGiveUpRequest(LinkPhyMode::LongRange, LinkPhyMode::Standard, false, 5000, 3000));
    // Already settled -> nothing to give up.
    TEST_ASSERT_FALSE(shouldTransmitterGiveUpRequest(LinkPhyMode::Standard, LinkPhyMode::Standard, true, 5000, 3000));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_wire_round_trip);
    RUN_TEST(test_wire_unknown_value_is_standard);
    RUN_TEST(test_toggle);
    RUN_TEST(test_rx_adopts_only_on_difference);
    RUN_TEST(test_tx_adopts_only_after_rx_confirms);
    RUN_TEST(test_no_revert_from_standard);
    RUN_TEST(test_unconfirmed_long_range_reverts_after_the_timeout);
    RUN_TEST(test_confirmed_long_range_survives_any_silence);
    RUN_TEST(test_give_up_only_while_link_alive_and_mismatched);
    return UNITY_END();
}
