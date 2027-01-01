#pragma once
#include "drivers/controls/InputConditioningLogic.h"

// Config-agnostic fixture: a symmetric axis so both sides have span 2000.
static const int CENTER = 2000;
static const int MIN_RAW = 0;
static const int MAX_RAW = 4000;
static const int DEADZONE = 100;
static const int SPAN = 2000;

// computeConditionedAxis() returns a command on the fixed wire scale, not in this fixture's
// raw units, so expectations are expressed as a fraction of the command half-span.
// Derived from COMMAND_* rather than hardcoded, so the suite survives a change to
// the protocol's scale.
inline int commandAbove(long numerator, long denominator) {
    return COMMAND_CENTER
         + static_cast<int>(static_cast<long>(COMMAND_MAX - COMMAND_CENTER) * numerator / denominator);
}

inline int commandBelow(long numerator, long denominator) {
    return COMMAND_CENTER
         - static_cast<int>(static_cast<long>(COMMAND_CENTER - COMMAND_MIN) * numerator / denominator);
}

inline int linearAxis(int raw) {
    return computeConditionedAxis(raw, CENTER, MIN_RAW, MAX_RAW, DEADZONE, 0, RESPONSE_FULL_SCALE, RESPONSE_NO_FLOOR);
}
