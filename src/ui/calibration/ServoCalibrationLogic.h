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
inline ServoCalibration withSteeringDirectionSwapped(const ServoCalibration& calibration) {
    return ServoCalibration{calibration.trimMicros, calibration.rightTravelMicros,
                            calibration.leftTravelMicros, !calibration.isDirectionReversed};
}

inline int stepServoTravelMicros(int travelMicros, int direction) {
    return clampServoTravelMicros(travelMicros + direction * SERVO_CALIBRATION_STEP_MICROS);
}
