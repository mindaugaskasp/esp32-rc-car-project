#pragma once

#include "config/ScreenCareConfig.h"
#include <stdint.h>

// The course of a screen cleaning: announced, running, over. A touch cuts it short, and
// it is over only once the remote has been let go: the push that ended it must not drive
// the car from the home screen.

enum class ScreenCleanPhase : uint8_t { Announced, Cleaning, CutShort, Over };

struct ScreenCleanState {
    ScreenCleanPhase phase;
    unsigned long startedAtMs;
    unsigned long cleaningMs;
    bool hasBeenLetGo; // the touch that opened it from the menu does not end it
};

static constexpr unsigned long SCREEN_CLEAN_MILLIS_PER_MINUTE = 60000;

inline ScreenCleanState buildStartedScreenClean(unsigned long nowMs, int minutes) {
    return {ScreenCleanPhase::Announced, nowMs, static_cast<unsigned long>(minutes) * SCREEN_CLEAN_MILLIS_PER_MINUTE, false};
}

inline ScreenCleanPhase getNextScreenCleanPhase(const ScreenCleanState& state, bool isTouched, unsigned long nowMs) {
    if (state.phase == ScreenCleanPhase::Over) return ScreenCleanPhase::Over;
    if (state.phase == ScreenCleanPhase::CutShort) return isTouched ? ScreenCleanPhase::CutShort : ScreenCleanPhase::Over;
    if (isTouched && state.hasBeenLetGo) return ScreenCleanPhase::CutShort;
    const unsigned long elapsedMs = nowMs - state.startedAtMs;
    if (elapsedMs < SCREEN_CLEAN_NOTICE_MS) return ScreenCleanPhase::Announced;
    return elapsedMs < SCREEN_CLEAN_NOTICE_MS + state.cleaningMs ? ScreenCleanPhase::Cleaning : ScreenCleanPhase::Over;
}
