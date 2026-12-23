#include <unity.h>
#include "drivers/controls/NavigationGestureLogic.h"

static NavigationGestureState state;

void setUp() { state = NavigationGestureState{}; }
void tearDown() {}

// Feeds one sample and returns the gesture reported for it.
static NavigationGesture sample(bool pressed, unsigned long nowMs) {
    return updateNavigationGesture(state, pressed, nowMs);
}

// A press-and-release short enough not to be a long press. Returns the gesture
// reported on the release tick — None for a first tap, DoubleTap for a second.
static NavigationGesture click(unsigned long pressAtMs) {
    sample(true, pressAtMs);
    return sample(false, pressAtMs + 50);
}

// --- Tap ---

void test_release_alone_reports_nothing_until_the_double_tap_window_closes() {
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None), static_cast<int>(click(1000)));
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None),
                      static_cast<int>(sample(false, 1050 + NAV_DOUBLE_TAP_WINDOW_MS)));
}

void test_tap_reports_once_the_double_tap_window_expires() {
    click(1000);
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::Tap),
                      static_cast<int>(sample(false, 1051 + NAV_DOUBLE_TAP_WINDOW_MS)));
}

void test_tap_reports_only_on_one_tick() {
    click(1000);
    sample(false, 1051 + NAV_DOUBLE_TAP_WINDOW_MS);
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None),
                      static_cast<int>(sample(false, 1052 + NAV_DOUBLE_TAP_WINDOW_MS)));
}

// --- Double tap ---

void test_second_click_inside_the_window_reports_double_tap() {
    click(1000);
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::DoubleTap),
                      static_cast<int>(click(1050 + NAV_DOUBLE_TAP_WINDOW_MS - 20)));
}

void test_double_tap_does_not_also_report_a_tap() {
    click(1000);
    click(1050 + NAV_DOUBLE_TAP_WINDOW_MS - 20);
    for (unsigned long offset = 0; offset <= 3 * NAV_DOUBLE_TAP_WINDOW_MS; offset += 20) {
        TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None),
                          static_cast<int>(sample(false, 2000 + offset)));
    }
}

void test_second_click_outside_the_window_is_two_separate_taps() {
    click(1000);
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::Tap),
                      static_cast<int>(sample(false, 1051 + NAV_DOUBLE_TAP_WINDOW_MS)));
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None),
                      static_cast<int>(click(2000)));
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::Tap),
                      static_cast<int>(sample(false, 2051 + NAV_DOUBLE_TAP_WINDOW_MS)));
}

// --- Long press ---

void test_long_press_reports_while_still_held() {
    sample(true, 1000);
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::LongPress),
                      static_cast<int>(sample(true, 1000 + NAV_LONG_PRESS_MS)));
}

void test_long_press_reports_only_once_per_hold() {
    sample(true, 1000);
    sample(true, 1000 + NAV_LONG_PRESS_MS);
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None),
                      static_cast<int>(sample(true, 1000 + 4 * NAV_LONG_PRESS_MS)));
}

void test_long_press_release_produces_no_tap() {
    sample(true, 1000);
    sample(true, 1000 + NAV_LONG_PRESS_MS);
    sample(false, 1000 + NAV_LONG_PRESS_MS + 10);
    for (unsigned long offset = 0; offset <= 3 * NAV_DOUBLE_TAP_WINDOW_MS; offset += 20) {
        TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None),
                          static_cast<int>(sample(false, 3000 + offset)));
    }
}

void test_pending_tap_is_discarded_when_the_next_press_becomes_a_long_press() {
    click(1000);
    sample(true, 1100);
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::LongPress),
                      static_cast<int>(sample(true, 1100 + NAV_LONG_PRESS_MS)));
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None),
                      static_cast<int>(sample(false, 1200 + NAV_LONG_PRESS_MS)));
}

void test_release_just_short_of_the_threshold_is_a_tap_not_a_long_press() {
    sample(true, 1000);
    sample(true, 1000 + NAV_LONG_PRESS_MS - 1);
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::None),
                      static_cast<int>(sample(false, 1000 + NAV_LONG_PRESS_MS - 1)));
    TEST_ASSERT_EQUAL(static_cast<int>(NavigationGesture::Tap),
                      static_cast<int>(sample(false, 1001 + NAV_LONG_PRESS_MS + NAV_DOUBLE_TAP_WINDOW_MS)));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_release_alone_reports_nothing_until_the_double_tap_window_closes);
    RUN_TEST(test_tap_reports_once_the_double_tap_window_expires);
    RUN_TEST(test_tap_reports_only_on_one_tick);
    RUN_TEST(test_second_click_inside_the_window_reports_double_tap);
    RUN_TEST(test_double_tap_does_not_also_report_a_tap);
    RUN_TEST(test_second_click_outside_the_window_is_two_separate_taps);
    RUN_TEST(test_long_press_reports_while_still_held);
    RUN_TEST(test_long_press_reports_only_once_per_hold);
    RUN_TEST(test_long_press_release_produces_no_tap);
    RUN_TEST(test_pending_tap_is_discarded_when_the_next_press_becomes_a_long_press);
    RUN_TEST(test_release_just_short_of_the_threshold_is_a_tap_not_a_long_press);
    return UNITY_END();
}
