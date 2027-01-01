#pragma once
#include "drivers/servo/ServoLogic.h"

// Per-step change while tuning the servo trim or a travel limit. Must exceed
// SERVO_DEADBAND_MICROS (ServoConfig.h), or the receiver swallows single steps and
// the servo never moves.
static constexpr int SERVO_CALIBRATION_STEP_MICROS = 10;

inline int stepServoTrimMicros(int trimMicros, int direction) {
    return clampServoTrimMicros(trimMicros + direction * SERVO_CALIBRATION_STEP_MICROS);
}

// The travel limits belong to the linkage's two physical stops, so when the direction
// flips they change sides with it: the stop that was reached steering left is now
// reached steering right.
inline ServoCalibration buildSwappedSteeringCalibration(const ServoCalibration& calibration) {
    return ServoCalibration{calibration.trimMicros, calibration.rightTravelMicros,
                            calibration.leftTravelMicros, !calibration.isDirectionReversed};
}

// The travel at which the pulse reaches the servo's limit. Beyond it the number would go
// on counting while the servo stands still. Less than the full range as soon as the trim
// is not zero.
inline int computeLargestTravelMicros(const ServoCalibration& calibration, bool isLeft) {
    const int centerMicros = computeServoCenterMicros(calibration.trimMicros);
    const bool isPulseShortened = isLeft != calibration.isDirectionReversed;
    return clampServoTravelMicros(isPulseShortened ? centerMicros - SERVO_PULSE_MIN_MICROS
                                                   : SERVO_PULSE_MAX_MICROS - centerMicros);
}

inline int stepServoTravelMicros(int travelMicros, int direction, int largestTravelMicros) {
    const int stepped = clampServoTravelMicros(travelMicros + direction * SERVO_CALIBRATION_STEP_MICROS);
    return stepped > largestTravelMicros ? largestTravelMicros : stepped;
}
