#pragma once

#include <math.h>

// The speedometer of the home screen: a half circle from 0 % on the left over 50 % at the
// top to 100 % on the right, whose needle sweeps to a new value instead of jumping.

static constexpr int SPEEDOMETER_PERCENT_FULL = 100;

struct SpeedometerPoint {
    int x;
    int y;
};

// A point this far from the middle of the dial, in the direction of a percentage.
// Screen axes: x to the right, y down.
inline SpeedometerPoint buildSpeedometerPoint(int percent, int radius) {
    static constexpr float HALF_TURN = 3.14159265F;
    const float angle = HALF_TURN * (1.0F - static_cast<float>(percent) / SPEEDOMETER_PERCENT_FULL);
    return {static_cast<int>(lroundf(cosf(angle) * static_cast<float>(radius))),
            static_cast<int>(-lroundf(sinf(angle) * static_cast<float>(radius)))};
}

static constexpr unsigned long NEEDLE_SWEEP_MS = 700;

struct NeedleSweep {
    int fromPercent;
    int toPercent;
    unsigned long startedAtMs;
};

inline bool isNeedleSweeping(const NeedleSweep& sweep, unsigned long nowMs) {
    return sweep.fromPercent != sweep.toPercent && nowMs - sweep.startedAtMs < NEEDLE_SWEEP_MS;
}

// Fast at first and slowing down into its place, as a real needle does.
inline int computeNeedlePercent(const NeedleSweep& sweep, unsigned long nowMs) {
    if (!isNeedleSweeping(sweep, nowMs)) return sweep.toPercent;
    const float left = 1.0F - static_cast<float>(nowMs - sweep.startedAtMs) / static_cast<float>(NEEDLE_SWEEP_MS);
    return sweep.toPercent
        - static_cast<int>(lroundf(static_cast<float>(sweep.toPercent - sweep.fromPercent) * left * left * left));
}

// Starts from where the needle is now, so a change during a sweep does not make it jump.
inline NeedleSweep buildNeedleSweepTo(const NeedleSweep& sweep, int percent, unsigned long nowMs) {
    if (percent == sweep.toPercent) return sweep;
    return {computeNeedlePercent(sweep, nowMs), percent, nowMs};
}
