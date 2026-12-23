#pragma once
#include "config/CommandProtocolConfig.h"
#include "config/ControlConfig.h"

// Where straight ahead sits, how far the linkage may travel to each side, and which
// way the servo turns. Tuned in Servo Alignment, stored on the remote and carried by
// every command frame. Left and right are the driver's: the side the wheels turn to
// for a left or right stick, whichever pulse direction that takes.
struct ServoCalibration {
    int trimMicros;
    int leftTravelMicros;
    int rightTravelMicros;
    bool isDirectionReversed;
};

inline ServoCalibration defaultServoCalibration() {
    return ServoCalibration{SERVO_DEFAULT_TRIM_MICROS, SERVO_DEFAULT_TRAVEL_MICROS,
                            SERVO_DEFAULT_TRAVEL_MICROS, SERVO_DEFAULT_DIRECTION_REVERSED};
}

inline int clampServoPulseMicros(int micros) {
    if (micros < SERVO_PULSE_MIN_MICROS) return SERVO_PULSE_MIN_MICROS;
    if (micros > SERVO_PULSE_MAX_MICROS) return SERVO_PULSE_MAX_MICROS;
    return micros;
}

inline int clampServoTrimMicros(int trimMicros) {
    if (trimMicros < SERVO_TRIM_MIN_MICROS) return SERVO_TRIM_MIN_MICROS;
    if (trimMicros > SERVO_TRIM_MAX_MICROS) return SERVO_TRIM_MAX_MICROS;
    return trimMicros;
}

inline int clampServoTravelMicros(int travelMicros) {
    if (travelMicros < SERVO_TRAVEL_MIN_MICROS) return SERVO_TRAVEL_MIN_MICROS;
    if (travelMicros > SERVO_TRAVEL_MAX_MICROS) return SERVO_TRAVEL_MAX_MICROS;
    return travelMicros;
}

// Storage and the radio can both hand back anything; clamping keeps the car
// steerable in every case.
inline ServoCalibration sanitizedServoCalibration(const ServoCalibration& calibration) {
    return ServoCalibration{clampServoTrimMicros(calibration.trimMicros),
                            clampServoTravelMicros(calibration.leftTravelMicros),
                            clampServoTravelMicros(calibration.rightTravelMicros),
                            calibration.isDirectionReversed};
}

inline int computeServoCenterMicros(int trimMicros) {
    return clampServoPulseMicros(SERVO_NEUTRAL_MICROS + trimMicros);
}

// Servo PWM pulse width (µs) for a conditioned steering command. The transmitter has
// already removed the deadzone, applied the expo/rate curve AND normalised onto the
// fixed wire scale, so this is a pure linear map onto each side's calibrated travel
// about the trimmed center. Travel follows the trim, so the linkage stops stay where
// they were measured relative to straight wherever straight lands.
inline int computeServoMicros(int command, const ServoCalibration& calibration) {
    if (command < COMMAND_MIN) command = COMMAND_MIN;
    if (command > COMMAND_MAX) command = COMMAND_MAX;

    const int center = computeServoCenterMicros(calibration.trimMicros);
    const int rightwardPulseSign = calibration.isDirectionReversed ? -1 : 1;

    int offsetMicros = 0;
    if (command < COMMAND_CENTER) {
        offsetMicros = -static_cast<int>(static_cast<long>(COMMAND_CENTER - command)
                       * calibration.leftTravelMicros / (COMMAND_CENTER - COMMAND_MIN));
    } else if (command > COMMAND_CENTER) {
        offsetMicros = static_cast<int>(static_cast<long>(command - COMMAND_CENTER)
                       * calibration.rightTravelMicros / (COMMAND_MAX - COMMAND_CENTER));
    }
    return clampServoPulseMicros(center + rightwardPulseSign * offsetMicros);
}

// The link-up wiggle must never drive the linkage into its stops, so it is held
// inside the narrower of the two calibrated sides.
inline int computeServoTwitchOffsetMicros(const ServoCalibration& calibration) {
    int offsetMicros = SERVO_TWITCH_OFFSET_MICROS;
    if (calibration.leftTravelMicros < offsetMicros) offsetMicros = calibration.leftTravelMicros;
    if (calibration.rightTravelMicros < offsetMicros) offsetMicros = calibration.rightTravelMicros;
    return offsetMicros;
}
