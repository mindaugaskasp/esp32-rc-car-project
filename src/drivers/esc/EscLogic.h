#pragma once
#include <stdint.h>
#include "config/CommandProtocolConfig.h"
#include "config/ControlConfig.h"

// ESC PWM pulse width constants (microseconds)
static constexpr int ESC_MIN_MICROS = 1100;
static constexpr int ESC_NEUTRAL_MICROS = 1500;
static constexpr int ESC_MAX_MICROS = 1900;

// ESC PWM pulse width (µs) for a conditioned throttle command. The transmitter has
// already removed the deadzone, applied the expo/rate curve AND normalised the
// result onto the fixed wire scale, so this is a pure linear endpoint map around
// COMMAND_CENTER: below → reverse/brake, above → forward, centre → neutral. It is
// deliberately independent of which sticks the remote has fitted. Integer math
// mirrors Arduino map()/constrain() (no Arduino.h); inputs outside [0, 4095] clamp.
// THROTTLE_INVERT mirrors the output around neutral (Y-up = forward).
inline int computeEscMicros(int command) {
    if (command < COMMAND_MIN) command = COMMAND_MIN;
    if (command > COMMAND_MAX) command = COMMAND_MAX;

    int targetSpeed = ESC_NEUTRAL_MICROS;
    if (command < COMMAND_CENTER) {
        // Equivalent to: map(command, COMMAND_MIN, COMMAND_CENTER, ESC_MIN_MICROS, ESC_NEUTRAL_MICROS)
        targetSpeed = static_cast<int>(static_cast<long>(command - COMMAND_MIN) * (ESC_NEUTRAL_MICROS - ESC_MIN_MICROS)
                      / (COMMAND_CENTER - COMMAND_MIN)) + ESC_MIN_MICROS;
    } else if (command > COMMAND_CENTER) {
        // Equivalent to: map(command, COMMAND_CENTER, COMMAND_MAX, ESC_NEUTRAL_MICROS, ESC_MAX_MICROS)
        targetSpeed = static_cast<int>(static_cast<long>(command - COMMAND_CENTER) * (ESC_MAX_MICROS - ESC_NEUTRAL_MICROS)
                      / (COMMAND_MAX - COMMAND_CENTER)) + ESC_NEUTRAL_MICROS;
    }

    if (targetSpeed < ESC_MIN_MICROS) targetSpeed = ESC_MIN_MICROS;
    if (targetSpeed > ESC_MAX_MICROS) targetSpeed = ESC_MAX_MICROS;

#if THROTTLE_INVERT
    // Mirror around neutral: min<->max swap, neutral stays at 1500
    targetSpeed = ESC_MIN_MICROS + ESC_MAX_MICROS - targetSpeed;
#endif

    return targetSpeed;
}

// Whether a newly requested pulse differs enough from the one in force to act on. A
// return to exact neutral always does: dropping it would leave the ESC a few
// microseconds off neutral with the stick released.
inline bool isEscRequestChangeSignificant(int requestedMicros, int previousRequestedMicros) {
    if (requestedMicros == previousRequestedMicros) return false;
    if (requestedMicros == ESC_NEUTRAL_MICROS) return true;
    const int change = requestedMicros - previousRequestedMicros;
    return (change < 0 ? -change : change) >= ESC_DEADBAND_MICROS;
}
