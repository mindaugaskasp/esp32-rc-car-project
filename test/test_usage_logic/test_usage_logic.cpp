#include <initializer_list>
#include <unity.h>
#include "app/persistence/TemperatureMedianLogic.h"
#include "app/persistence/UsageLogic.h"
#include "ui/TimeTextLogic.h"

void setUp() {}
void tearDown() {}

// --- Switching on ---

static Usage usedFor(uint16_t minutes, uint8_t medianChipCelsius) {
    Usage usage{};
    usage.sessions[0] = {minutes, medianChipCelsius, 1};
    usage.drivenSeconds = 600;
    return usage;
}

void test_switching_on_moves_the_running_session_down() {
    const Usage next = buildUsageAfterSwitchOn(usedFor(42, 51));
    TEST_ASSERT_EQUAL_UINT16(0, next.sessions[0].minutes);
    TEST_ASSERT_EQUAL_UINT8(0, next.sessions[0].medianChipCelsius);
    TEST_ASSERT_EQUAL_UINT8(0, next.sessions[0].isScreenCleaned);
    TEST_ASSERT_EQUAL_UINT16(42, next.sessions[1].minutes);
    TEST_ASSERT_EQUAL_UINT8(51, next.sessions[1].medianChipCelsius);
}

void test_driving_time_goes_on_across_the_switch() {
    TEST_ASSERT_EQUAL_UINT32(600, buildUsageAfterSwitchOn(usedFor(42, 51)).drivenSeconds);
}

void test_the_oldest_session_drops_out() {
    Usage usage{};
    for (int index = 0; index < USAGE_KEPT_COUNT; index++) usage.sessions[index].minutes = static_cast<uint16_t>(index + 1);
    TEST_ASSERT_EQUAL_UINT16(USAGE_KEPT_COUNT - 1, buildUsageAfterSwitchOn(usage).sessions[USAGE_KEPT_COUNT - 1].minutes);
}

void test_a_session_under_a_minute_is_not_kept() {
    Usage usage = usedFor(0, 40);
    usage.sessions[1].minutes = 42;
    TEST_ASSERT_EQUAL_UINT16(42, buildUsageAfterSwitchOn(usage).sessions[1].minutes);
}

void test_a_dropped_session_leaves_nothing_to_the_next() {
    const Usage next = buildUsageAfterSwitchOn(usedFor(0, 40));
    TEST_ASSERT_EQUAL_UINT8(0, next.sessions[0].medianChipCelsius);
    TEST_ASSERT_EQUAL_UINT8(0, next.sessions[0].isScreenCleaned);
}

// --- Counting ---

void test_time_counts_in_whole_minutes() {
    TEST_ASSERT_EQUAL_UINT16(0, computeRunningMinutes(0, USAGE_MILLIS_PER_MINUTE - 1));
    TEST_ASSERT_EQUAL_UINT16(1, computeRunningMinutes(0, USAGE_MILLIS_PER_MINUTE));
}

void test_a_restart_counts_on() {
    TEST_ASSERT_EQUAL_UINT16(32, computeRunningMinutes(30, 2 * USAGE_MILLIS_PER_MINUTE));
}

void test_a_very_long_session_stops_at_the_highest_value() {
    TEST_ASSERT_EQUAL_UINT16(UINT16_MAX, computeRunningMinutes(UINT16_MAX, USAGE_MILLIS_PER_MINUTE));
}

void test_times_read_in_hours_and_minutes() {
    char text[20];
    formatMinutes(59, text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING("59 min", text);
    formatMinutes(125, text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING("2 h 05 min", text);
}

// --- Median temperature ---

void test_nothing_measured_has_no_median() {
    TEST_ASSERT_EQUAL_UINT8(0, TemperatureMedian().getCelsius());
}

void test_median_is_the_middle_value() {
    TemperatureMedian median;
    for (const int celsius : {50, 40, 45}) median.add(celsius);
    TEST_ASSERT_EQUAL_UINT8(45, median.getCelsius());
}

void test_a_short_hot_moment_does_not_move_it() {
    TemperatureMedian median;
    median.add(45, 100);
    median.add(90, 10);
    TEST_ASSERT_EQUAL_UINT8(45, median.getCelsius());
}

void test_readings_past_the_scale_count_at_its_ends() {
    TemperatureMedian median;
    median.add(500);
    TEST_ASSERT_EQUAL_UINT8(TemperatureMedian::HIGHEST_CELSIUS, median.getCelsius());
}

static void assertSessionReads(const char* expected, int sessionsAgo) {
    char text[SESSIONS_AGO_TEXT_SIZE];
    formatSessionsAgo(sessionsAgo, text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING(expected, text);
}

void test_sessions_are_named_in_words() {
    assertSessionReads("This session", 0);
    assertSessionReads("Last session", 1);
    assertSessionReads("2 sessions ago", 2);
    assertSessionReads("99 sessions ago", SESSIONS_AGO_LARGEST_SHOWN);
    assertSessionReads("Long ago", SESSIONS_AGO_LARGEST_SHOWN + 1);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_switching_on_moves_the_running_session_down);
    RUN_TEST(test_driving_time_goes_on_across_the_switch);
    RUN_TEST(test_the_oldest_session_drops_out);
    RUN_TEST(test_a_session_under_a_minute_is_not_kept);
    RUN_TEST(test_a_dropped_session_leaves_nothing_to_the_next);
    RUN_TEST(test_time_counts_in_whole_minutes);
    RUN_TEST(test_a_restart_counts_on);
    RUN_TEST(test_a_very_long_session_stops_at_the_highest_value);
    RUN_TEST(test_times_read_in_hours_and_minutes);
    RUN_TEST(test_nothing_measured_has_no_median);
    RUN_TEST(test_median_is_the_middle_value);
    RUN_TEST(test_a_short_hot_moment_does_not_move_it);
    RUN_TEST(test_readings_past_the_scale_count_at_its_ends);
    RUN_TEST(test_sessions_are_named_in_words);
    return UNITY_END();
}
