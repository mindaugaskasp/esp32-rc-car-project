#include <unity.h>
#include "drivers/controls/StickSwipeLogic.h"

static const int RIGHT = JOY_GESTURE_UP_RAW + 1;
static const int LEFT = JOY_GESTURE_DOWN_RAW - 1;
static const int REST = ADC_MIDPOINT_RAW;

void setUp() {}
void tearDown() {}

static int gesture(NavigationGesture reported) { return static_cast<int>(reported); }

static StickSwipeState centredState() {
    StickSwipeState state{};
    detectGestureWithStickSwipes(state, NavigationGesture::None, REST, 0);
    return state;
}

// Holds the stick at joystickX from startMs and returns the gesture reported once the
// push has lasted long enough to count.
static NavigationGesture pushAndHold(StickSwipeState& state, int joystickX, unsigned long startMs) {
    detectGestureWithStickSwipes(state, NavigationGesture::None, joystickX, startMs);
    return detectGestureWithStickSwipes(state, NavigationGesture::None, joystickX, startMs + NAV_GESTURE_MIN_HOLD_MS);
}

void test_push_right_reports_a_right_swipe() {
    StickSwipeState state = centredState();
    TEST_ASSERT_EQUAL(gesture(NavigationGesture::SwipeRight), gesture(pushAndHold(state, RIGHT, 100)));
}

void test_push_left_reports_a_left_swipe() {
    StickSwipeState state = centredState();
    TEST_ASSERT_EQUAL(gesture(NavigationGesture::SwipeLeft), gesture(pushAndHold(state, LEFT, 100)));
}

void test_a_held_push_swipes_only_once() {
    StickSwipeState state = centredState();
    pushAndHold(state, RIGHT, 100);
    const unsigned long longAfterMs = 100 + NAV_GESTURE_MIN_HOLD_MS + NAV_HOLD_REPEAT_DELAY_MS;
    for (unsigned long now = longAfterMs; now < longAfterMs + 10 * NAV_HOLD_REPEAT_INTERVAL_MS; now += 20) {
        TEST_ASSERT_EQUAL(gesture(NavigationGesture::None),
                          gesture(detectGestureWithStickSwipes(state, NavigationGesture::None, RIGHT, now)));
    }
}

void test_a_stick_already_pushed_when_the_screen_opens_does_not_swipe() {
    StickSwipeState state{};
    TEST_ASSERT_EQUAL(gesture(NavigationGesture::None), gesture(pushAndHold(state, RIGHT, 0)));
    TEST_ASSERT_EQUAL(gesture(NavigationGesture::None),
                      gesture(detectGestureWithStickSwipes(state, NavigationGesture::None, RIGHT, 2000)));
}

void test_a_brief_glitch_does_not_swipe() {
    StickSwipeState state = centredState();
    detectGestureWithStickSwipes(state, NavigationGesture::None, RIGHT, 100);
    TEST_ASSERT_EQUAL(gesture(NavigationGesture::None),
                      gesture(detectGestureWithStickSwipes(state, NavigationGesture::None, REST, 120)));
}

void test_the_button_gesture_wins_over_a_swipe() {
    StickSwipeState state = centredState();
    detectGestureWithStickSwipes(state, NavigationGesture::None, RIGHT, 100);
    TEST_ASSERT_EQUAL(gesture(NavigationGesture::Tap),
                      gesture(detectGestureWithStickSwipes(state, NavigationGesture::Tap, RIGHT,
                                                           100 + NAV_GESTURE_MIN_HOLD_MS)));
}

void test_a_button_gesture_passes_through_with_the_stick_at_rest() {
    StickSwipeState state = centredState();
    TEST_ASSERT_EQUAL(gesture(NavigationGesture::LongPress),
                      gesture(detectGestureWithStickSwipes(state, NavigationGesture::LongPress, REST, 100)));
}

void test_only_a_long_press_or_a_left_swipe_goes_back() {
    TEST_ASSERT_TRUE(isBackGesture(NavigationGesture::LongPress));
    TEST_ASSERT_TRUE(isBackGesture(NavigationGesture::SwipeLeft));
    TEST_ASSERT_FALSE(isBackGesture(NavigationGesture::SwipeRight));
    TEST_ASSERT_FALSE(isBackGesture(NavigationGesture::Tap));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_push_right_reports_a_right_swipe);
    RUN_TEST(test_push_left_reports_a_left_swipe);
    RUN_TEST(test_a_held_push_swipes_only_once);
    RUN_TEST(test_a_stick_already_pushed_when_the_screen_opens_does_not_swipe);
    RUN_TEST(test_a_brief_glitch_does_not_swipe);
    RUN_TEST(test_the_button_gesture_wins_over_a_swipe);
    RUN_TEST(test_a_button_gesture_passes_through_with_the_stick_at_rest);
    RUN_TEST(test_only_a_long_press_or_a_left_swipe_goes_back);
    return UNITY_END();
}
