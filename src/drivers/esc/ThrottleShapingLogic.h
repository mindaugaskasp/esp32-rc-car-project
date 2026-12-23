#pragma once
#include "drivers/esc/EscLogic.h"

// Shaping applied to the ESC pulse on the car, after the command has been mapped to
// microseconds: the forward-to-reverse sequence the ESC demands, a start kick, then a
// ramp. Pulses
// below ESC_NEUTRAL_MICROS are the ESC's brake/reverse side whatever THROTTLE_INVERT
// says, because the mirror is applied before this point.

enum class AutoReversePhase : uint8_t { Idle, Braking, Releasing };

struct AutoReverseState {
    // True from power-up: an unnecessary brake-and-release costs half a second once,
    // while wrongly assuming reverse is ready would leave the car braking for as long
    // as the stick is held.
    bool nextReverseOnlyBrakes = true;
    AutoReversePhase phase = AutoReversePhase::Idle;
    unsigned long phaseStartedAtMs = 0;
};

// The pulse to aim for, given what the driver is asking for. See
// ESC_AUTO_REVERSE_BRAKE_MS for the sequence.
inline int autoReverseMicros(AutoReverseState& state, int requestedMicros, unsigned long nowMs) {
    if (requestedMicros > ESC_NEUTRAL_MICROS) {
        state = AutoReverseState{};
        return requestedMicros;
    }
    if (requestedMicros == ESC_NEUTRAL_MICROS) {
        state.phase = AutoReversePhase::Idle;
        return requestedMicros;
    }
    if (!state.nextReverseOnlyBrakes) return requestedMicros;

    const unsigned long phaseElapsedMs = nowMs - state.phaseStartedAtMs;
    if (state.phase == AutoReversePhase::Idle) {
        state.phase = AutoReversePhase::Braking;
        state.phaseStartedAtMs = nowMs;
        return requestedMicros;
    }
    if (state.phase == AutoReversePhase::Braking) {
        if (phaseElapsedMs < ESC_AUTO_REVERSE_BRAKE_MS) return requestedMicros;
        state.phase = AutoReversePhase::Releasing;
        state.phaseStartedAtMs = nowMs;
        return ESC_NEUTRAL_MICROS;
    }
    if (phaseElapsedMs < ESC_AUTO_REVERSE_NEUTRAL_MS) return ESC_NEUTRAL_MICROS;
    state.nextReverseOnlyBrakes = false;
    state.phase = AutoReversePhase::Idle;
    return requestedMicros;
}

static constexpr int ESC_START_KICK_MICROS = (ESC_MAX_MICROS - ESC_NEUTRAL_MICROS) * ESC_START_KICK_PER_MILLE / 1000;

struct StartKickState {
    bool leavingNeutral = true;
    bool kicking = false;
    unsigned long kickStartedAtMs = 0;
};

// The target with the start kick applied; see ESC_START_KICK_PER_MILLE. A pulse the
// ESC will take as a brake is not a start and gets no kick.
inline int startKickMicros(StartKickState& state, int targetMicros, bool targetIsBrake, unsigned long nowMs) {
    if (targetMicros == ESC_NEUTRAL_MICROS) {
        state = StartKickState{};
        return targetMicros;
    }
    if (targetIsBrake) {
        state.leavingNeutral = false;
        state.kicking = false;
        return targetMicros;
    }
    if (state.leavingNeutral) {
        state.leavingNeutral = false;
        state.kicking = true;
        state.kickStartedAtMs = nowMs;
    }
    if (!state.kicking) return targetMicros;
    if (nowMs - state.kickStartedAtMs >= ESC_START_KICK_MS) {
        state.kicking = false;
        return targetMicros;
    }

    const bool forward = targetMicros > ESC_NEUTRAL_MICROS;
    const int kickMicros = forward ? ESC_NEUTRAL_MICROS + ESC_START_KICK_MICROS
                                   : ESC_NEUTRAL_MICROS - ESC_START_KICK_MICROS;
    const bool targetIsStronger = forward ? targetMicros > kickMicros : targetMicros < kickMicros;
    return targetIsStronger ? targetMicros : kickMicros;
}

// One step of the ramp: the pulse to write now, on the way from the pulse last
// written to the target. Only movement away from neutral is limited, and a change of
// side starts from neutral, so releasing and braking are never delayed.
inline int rampedEscMicros(int currentMicros, int targetMicros, unsigned long elapsedMs) {
    const int targetOffset = targetMicros - ESC_NEUTRAL_MICROS;
    int currentOffset = currentMicros - ESC_NEUTRAL_MICROS;
    const bool changedSide = (currentOffset > 0 && targetOffset < 0) || (currentOffset < 0 && targetOffset > 0);
    if (changedSide) currentOffset = 0;

    const int targetDistance = targetOffset < 0 ? -targetOffset : targetOffset;
    const int currentDistance = currentOffset < 0 ? -currentOffset : currentOffset;
    if (targetDistance <= currentDistance) return targetMicros;

    const unsigned long allowedStep = elapsedMs * ESC_RAMP_MICROS_PER_MS;
    const unsigned long remaining = static_cast<unsigned long>(targetDistance - currentDistance);
    if (allowedStep >= remaining) return targetMicros;
    const int nextDistance = currentDistance + static_cast<int>(allowedStep);
    return ESC_NEUTRAL_MICROS + (targetOffset < 0 ? -nextDistance : nextDistance);
}
