#include <unity.h>
#include "app/ScreenCleanLogic.h"

static ScreenCleanState state;
static const bool TOUCHED = true;
static const bool LET_GO = false;
static const unsigned long MINUTE_MS = SCREEN_CLEAN_MILLIS_PER_MINUTE;

void setUp() { state = buildStartedScreenClean(1000, 1); }
void tearDown() {}

// Advances as the mode does and returns the phase reached.
static ScreenCleanPhase phaseAt(unsigned long sinceStartMs, bool isTouched) {
    if (!isTouched) state.hasBeenLetGo = true;
    state.phase = getNextScreenCleanPhase(state, isTouched, 1000 + sinceStartMs);
    return state.phase;
}

void test_it_is_announced_then_runs_its_time() {
    TEST_ASSERT_TRUE(phaseAt(SCREEN_CLEAN_NOTICE_MS - 1, LET_GO) == ScreenCleanPhase::Announced);
    TEST_ASSERT_TRUE(phaseAt(SCREEN_CLEAN_NOTICE_MS, LET_GO) == ScreenCleanPhase::Cleaning);
    TEST_ASSERT_TRUE(phaseAt(SCREEN_CLEAN_NOTICE_MS + MINUTE_MS - 1, LET_GO) == ScreenCleanPhase::Cleaning);
    TEST_ASSERT_TRUE(phaseAt(SCREEN_CLEAN_NOTICE_MS + MINUTE_MS, LET_GO) == ScreenCleanPhase::Over);
}

void test_the_push_that_ends_it_must_be_let_go_first() {
    phaseAt(SCREEN_CLEAN_NOTICE_MS, LET_GO);
    TEST_ASSERT_TRUE(phaseAt(10000, TOUCHED) == ScreenCleanPhase::CutShort);
    TEST_ASSERT_TRUE(phaseAt(SCREEN_CLEAN_NOTICE_MS + 2 * MINUTE_MS, TOUCHED) == ScreenCleanPhase::CutShort);
    TEST_ASSERT_TRUE(phaseAt(SCREEN_CLEAN_NOTICE_MS + 2 * MINUTE_MS + 20, LET_GO) == ScreenCleanPhase::Over);
}

void test_the_notice_can_be_skipped_too() {
    phaseAt(100, LET_GO);
    TEST_ASSERT_TRUE(phaseAt(200, TOUCHED) == ScreenCleanPhase::CutShort);
}

void test_the_touch_that_opened_it_does_not_end_it() {
    TEST_ASSERT_TRUE(phaseAt(0, TOUCHED) == ScreenCleanPhase::Announced);
    TEST_ASSERT_TRUE(phaseAt(300, LET_GO) == ScreenCleanPhase::Announced);
    TEST_ASSERT_TRUE(phaseAt(600, TOUCHED) == ScreenCleanPhase::CutShort);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_it_is_announced_then_runs_its_time);
    RUN_TEST(test_the_push_that_ends_it_must_be_let_go_first);
    RUN_TEST(test_the_notice_can_be_skipped_too);
    RUN_TEST(test_the_touch_that_opened_it_does_not_end_it);
    return UNITY_END();
}
