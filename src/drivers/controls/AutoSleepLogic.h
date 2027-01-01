#pragma once

#include "config/SleepConfig.h"

// The driver's choice of whether a remote left alone goes to sleep, and after how long.

struct AutoSleep {
    bool isOn;
    int idleSeconds;
};

inline AutoSleep buildDefaultAutoSleep() {
    return {SLEEP_ON_BY_DEFAULT, SLEEP_IDLE_SECONDS_DEFAULT};
}

inline int clampSleepIdleSeconds(int idleSeconds) {
    if (idleSeconds < SLEEP_IDLE_SECONDS_MIN) return SLEEP_IDLE_SECONDS_MIN;
    if (idleSeconds > SLEEP_IDLE_SECONDS_MAX) return SLEEP_IDLE_SECONDS_MAX;
    return idleSeconds;
}

// direction: 1 for longer, -1 for shorter, 0 for no step.
inline int stepSleepIdleSeconds(int idleSeconds, int direction) {
    return clampSleepIdleSeconds(idleSeconds + direction * SLEEP_IDLE_SECONDS_STEP);
}

inline AutoSleep buildSanitizedAutoSleep(const AutoSleep& autoSleep) {
    return {autoSleep.isOn, clampSleepIdleSeconds(autoSleep.idleSeconds)};
}
