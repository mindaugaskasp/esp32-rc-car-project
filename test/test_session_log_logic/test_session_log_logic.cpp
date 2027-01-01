#include <unity.h>
#include "drivers/debug/SessionLogLogic.h"

void setUp() {}
void tearDown() {}

static SessionLogIndex appendTimes(int count) {
    SessionLogIndex index{0, 0};
    for (int append = 0; append < count; append++) index = buildIndexAfterAppend(index);
    return index;
}

void test_empty_ring_is_valid() {
    TEST_ASSERT_TRUE(isValidSessionLogIndex(SessionLogIndex{0, 0}));
}

void test_line_count_grows_until_full() {
    const SessionLogIndex index = appendTimes(3);
    TEST_ASSERT_EQUAL_UINT16(3, index.lineCount);
    TEST_ASSERT_EQUAL_UINT16(3, index.nextSlot);
}

void test_line_count_saturates_at_capacity() {
    const SessionLogIndex index = appendTimes(SESSION_LOG_LINE_COUNT * 3);
    TEST_ASSERT_EQUAL_UINT16(SESSION_LOG_LINE_COUNT, index.lineCount);
}

void test_write_cursor_wraps() {
    const SessionLogIndex index = appendTimes(SESSION_LOG_LINE_COUNT);
    TEST_ASSERT_EQUAL_UINT16(0, index.nextSlot);
}

void test_partial_ring_reads_oldest_first_from_slot_zero() {
    const SessionLogIndex index = appendTimes(3);
    TEST_ASSERT_EQUAL_UINT16(0, getSessionLogSlotForAge(index, 0));
    TEST_ASSERT_EQUAL_UINT16(2, getSessionLogSlotForAge(index, 2));
}

// Once wrapped, the oldest line sits just after the write cursor — reading from
// slot zero would report the newest lines as the oldest.
void test_wrapped_ring_reads_oldest_from_the_write_cursor() {
    const SessionLogIndex index = appendTimes(SESSION_LOG_LINE_COUNT + 1);
    TEST_ASSERT_EQUAL_UINT16(1, index.nextSlot);
    TEST_ASSERT_EQUAL_UINT16(1, getSessionLogSlotForAge(index, 0));
}

void test_every_slot_is_visited_exactly_once_when_full() {
    const SessionLogIndex index = appendTimes(SESSION_LOG_LINE_COUNT + 7);
    bool seen[SESSION_LOG_LINE_COUNT] = {false};
    for (uint16_t age = 0; age < index.lineCount; age++) {
        const uint16_t slot = getSessionLogSlotForAge(index, age);
        TEST_ASSERT_TRUE(slot < SESSION_LOG_LINE_COUNT);
        TEST_ASSERT_FALSE(seen[slot]);
        seen[slot] = true;
    }
    for (uint16_t slot = 0; slot < SESSION_LOG_LINE_COUNT; slot++) TEST_ASSERT_TRUE(seen[slot]);
}

void test_corrupt_index_is_rejected() {
    TEST_ASSERT_FALSE(isValidSessionLogIndex(SessionLogIndex{SESSION_LOG_LINE_COUNT, 0}));
    TEST_ASSERT_FALSE(isValidSessionLogIndex(
        SessionLogIndex{0, static_cast<uint16_t>(SESSION_LOG_LINE_COUNT + 1)}));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_empty_ring_is_valid);
    RUN_TEST(test_line_count_grows_until_full);
    RUN_TEST(test_line_count_saturates_at_capacity);
    RUN_TEST(test_write_cursor_wraps);
    RUN_TEST(test_partial_ring_reads_oldest_first_from_slot_zero);
    RUN_TEST(test_wrapped_ring_reads_oldest_from_the_write_cursor);
    RUN_TEST(test_every_slot_is_visited_exactly_once_when_full);
    RUN_TEST(test_corrupt_index_is_rejected);
    return UNITY_END();
}
