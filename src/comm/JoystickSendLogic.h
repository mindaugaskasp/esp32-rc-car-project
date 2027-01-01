#pragma once

#include "config/ControlConfig.h"
#include "drivers/controls/StickRestLogic.h"

// Decides WHEN a joystick sample is transmitted. What is transmitted is the
// conditioned command (see drivers/controls/InputConditioningLogic.h); this only
// governs airtime. Pure and header-only so the rules are unit-tested — a mistake
// here strands the car on a stale throttle.

// Spacing of the repeated stop frames, so one burst of interference cannot drop the
// whole run. Well inside the receiver's COMMAND_LOSS_TIMEOUT_MS.
#define JOY_SEND_REPEAT_MS 100

// Neutral frames sent after the stick comes home before repeating stops. The
// return-to-neutral is the one command that must not be dropped: the receiver keeps
// applying the last throttle it heard, so a single lost stop leaves the car driving
// until the watchdog. It gets the same redundancy a deflected stick already had.
#define JOY_NEUTRAL_REPEAT_FRAMES 3

struct JoystickSendState {
    int lastSentX{-1}; // negative = nothing sent yet
    int lastSentY{-1};
    unsigned long lastSendMs{0};
    int neutralFramesSent{0};
};

// A deflected stick goes out every tick, so the car follows it at the loop rate;
// gating on a change threshold made slow steering arrive in visible steps. At rest
// the stop goes out at once, then repeats on the cadence until the run is complete.
inline bool shouldSendJoystickSample(const JoystickSendState& state, int joystickX, int joystickY,
                                     unsigned long nowMs, const JoystickRest& rest) {
    if (state.lastSentX < 0 || state.lastSentY < 0) return true;
    if (!isJoystickAtRest(joystickX, joystickY, rest)) return true;
    if (!isJoystickAtRest(state.lastSentX, state.lastSentY, rest)) return true;
    if (state.neutralFramesSent >= JOY_NEUTRAL_REPEAT_FRAMES) return false;
    return nowMs - state.lastSendMs >= JOY_SEND_REPEAT_MS;
}

// Advances the state for a sample that was just transmitted.
inline JoystickSendState buildStateAfterJoystickSend(const JoystickSendState& state, int joystickX,
                                                     int joystickY, unsigned long nowMs,
                                                     const JoystickRest& rest) {
    JoystickSendState next{};
    next.lastSentX = joystickX;
    next.lastSentY = joystickY;
    next.lastSendMs = nowMs;
    next.neutralFramesSent = isJoystickAtRest(joystickX, joystickY, rest)
        ? state.neutralFramesSent + 1 : 0;
    return next;
}
