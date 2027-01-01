#pragma once
#include "config/CommandProtocolConfig.h"
#include "drivers/controls/DriveModeLogic.h"
#include "drivers/controls/InputConditioningLogic.h"
#include "drivers/controls/HeldAxisRepeatLogic.h"

static constexpr int THROTTLE_TEST_STEP_PERCENT = 10;
static constexpr int THROTTLE_TEST_MAX_PERCENT = 100;
static constexpr int PERCENT_FULL_SCALE = 100;

// Stick up steps forward, matching the direction it drives.
inline int stepThrottleTestPercent(int levelPercent, int heldAxisStep) {
    int stepped = levelPercent + heldAxisStep * THROTTLE_TEST_STEP_PERCENT;
    if (stepped > THROTTLE_TEST_MAX_PERCENT) stepped = THROTTLE_TEST_MAX_PERCENT;
    if (stepped < -THROTTLE_TEST_MAX_PERCENT) stepped = -THROTTLE_TEST_MAX_PERCENT;
    return stepped;
}

// The level stands in for a stick held at that deflection and is shaped as driving
// shapes it, so the wheels show what the active drive mode and Throttle Feel deliver.
inline int computeThrottleTestCommand(int levelPercent, int expoPerMille, const ThrottleLimit& limit) {
    const bool reverse = levelPercent < 0;
    const int magnitude = (reverse ? -levelPercent : levelPercent) * RESPONSE_FULL_SCALE / PERCENT_FULL_SCALE;
    const int shaped = computeShapedDeflection(magnitude, RESPONSE_FULL_SCALE, expoPerMille,
                                               limit.ratePerMille, limit.floorPerMille);
    const int commandSpan = reverse ? (COMMAND_CENTER - COMMAND_MIN) : (COMMAND_MAX - COMMAND_CENTER);
    const int offset = static_cast<int>(static_cast<long>(shaped) * commandSpan / RESPONSE_FULL_SCALE);
    return reverse ? COMMAND_CENTER - offset : COMMAND_CENTER + offset;
}
