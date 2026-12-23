#pragma once
#include "config/DriveModeConfig.h"
#include "drivers/esc/EscLogic.h"

// Shaping applied to the ESC pulse on the car, after the command has been mapped to
// microseconds: the forward-to-reverse sequence the ESC demands, a start kick, then a
// ramp. Pulses below ESC_NEUTRAL_MICROS are the ESC's brake/reverse side whatever
// THROTTLE_INVERT says, because the mirror is applied before this point.

static_assert((ESC_MAX_MICROS - ESC_NEUTRAL_MICROS) * DRIVE_MODE_THROTTLE_FLOOR / 1000 >= ESC_NEUTRAL_BAND_MICROS,
              "the slowest command a limited drive mode sends must land outside the band "
              "the car treats as neutral");

inline int escOffsetFromNeutral(int micros) {
    return micros < ESC_NEUTRAL_MICROS ? ESC_NEUTRAL_MICROS - micros : micros - ESC_NEUTRAL_MICROS;
}

inline bool isOutsideEscNeutralBand(int micros) {
    return escOffsetFromNeutral(micros) >= ESC_NEUTRAL_BAND_MICROS;
}

// How much longer the car would have to coast before it is taken as standing still.
// See ESC_COAST_TO_STANDSTILL_MS_PER_MICRO.
struct StandstillEstimate {
    unsigned long coastMsUntilStandstill = 0;
};

inline bool isAtStandstill(const StandstillEstimate& estimate) {
    return estimate.coastMsUntilStandstill == 0;
}

inline void creditStoppingTime(StandstillEstimate& estimate, unsigned long coastEquivalentMs) {
    estimate.coastMsUntilStandstill = estimate.coastMsUntilStandstill > coastEquivalentMs
        ? estimate.coastMsUntilStandstill - coastEquivalentMs : 0;
}

// A lighter pulse than the car was last driven at lets it slow at the coasting rate
// until it has come down to the speed that pulse holds.
inline void noteDriving(StandstillEstimate& estimate, int drivePulseMicros, unsigned long elapsedMs) {
    creditStoppingTime(estimate, elapsedMs);
    const unsigned long coastMsFromThisPulse =
        static_cast<unsigned long>(escOffsetFromNeutral(drivePulseMicros)) * ESC_COAST_TO_STANDSTILL_MS_PER_MICRO;
    if (coastMsFromThisPulse > estimate.coastMsUntilStandstill) {
        estimate.coastMsUntilStandstill = coastMsFromThisPulse;
    }
}

inline void noteBraking(StandstillEstimate& estimate, unsigned long elapsedMs) {
    creditStoppingTime(estimate, elapsedMs * ESC_BRAKE_STOPPING_FACTOR);
}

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
// ESC_AUTO_REVERSE_MIN_BRAKE_MS for the sequence. A pulse inside the neutral band
// neither arms the sequence nor counts as braking, because the ESC does not see it.
inline int autoReverseMicros(AutoReverseState& state, int requestedMicros, bool carAtStandstill,
                             unsigned long nowMs) {
    if (!isOutsideEscNeutralBand(requestedMicros)) {
        state.phase = AutoReversePhase::Idle;
        return requestedMicros;
    }
    if (requestedMicros > ESC_NEUTRAL_MICROS) {
        state = AutoReverseState{};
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
        const bool brakeRegistered = phaseElapsedMs >= ESC_AUTO_REVERSE_MIN_BRAKE_MS;
        if (!brakeRegistered || !carAtStandstill) return requestedMicros;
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
    bool driving = false;
    bool kicking = false;
    unsigned long kickStartedAtMs = 0;
};

// The target with the start kick applied; see ESC_START_KICK_PER_MILLE. A pulse the
// ESC will take as a brake is not a start and gets no kick.
inline int startKickMicros(StartKickState& state, int targetMicros, bool targetIsBrake, bool carAtStandstill,
                           unsigned long nowMs) {
    if (targetIsBrake || !isOutsideEscNeutralBand(targetMicros)) {
        state = StartKickState{};
        return targetMicros;
    }
    if (!state.driving) {
        state.driving = true;
        state.kicking = carAtStandstill;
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
// side starts from neutral, so releasing is never delayed.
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

// Everything the shaping remembers between passes. It outlives a failsafe: the ESC's
// own forward/brake/reverse state and the car's momentum do not reset when the link
// drops.
struct ThrottleShapingState {
    StandstillEstimate standstill;
    AutoReverseState autoReverse;
    StartKickState startKick;
    unsigned long lastShapedAtMs = 0;
};

// One pass of the whole chain: the pulse to write now for what the driver is asking.
inline int shapedEscMicros(ThrottleShapingState& state, int requestedMicros, int currentMicros,
                           unsigned long nowMs) {
    const unsigned long elapsedMs = nowMs - state.lastShapedAtMs;
    state.lastShapedAtMs = nowMs;

    const bool wasAtStandstill = isAtStandstill(state.standstill);
    const int sequencedMicros = autoReverseMicros(state.autoReverse, requestedMicros, wasAtStandstill, nowMs);
    const bool isBrake = sequencedMicros < ESC_NEUTRAL_MICROS && isOutsideEscNeutralBand(sequencedMicros)
        && state.autoReverse.nextReverseOnlyBrakes;

    if (isBrake) {
        noteBraking(state.standstill, elapsedMs);
    } else if (isOutsideEscNeutralBand(sequencedMicros)) {
        noteDriving(state.standstill, sequencedMicros, elapsedMs);
    } else {
        creditStoppingTime(state.standstill, elapsedMs);
    }

    const int targetMicros = startKickMicros(state.startKick, sequencedMicros, isBrake, wasAtStandstill, nowMs);
    if (isBrake) return targetMicros;
    return rampedEscMicros(currentMicros, targetMicros, elapsedMs);
}
