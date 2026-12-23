#pragma once

#include <stdint.h>

// Which axis a ResponseTuningScreen instance tunes. Throttle drives the ESC with the
// left (throttle) stick; Steering drives the servo with the right stick. In both,
// the OTHER stick adjusts the selected parameter, so the tuned actuator can be
// driven and shaped at the same time.
enum class TuningAxis : uint8_t { Throttle, Steering };

// The three values the tuner cycles through, in the order a tap advances them.
enum class TuningParameter : uint8_t { Deadzone, Expo, Rate };

static constexpr uint8_t TUNING_PARAMETER_COUNT = 3;

inline const char* tuningAxisTitle(TuningAxis axis) {
    return axis == TuningAxis::Throttle ? "THROTTLE FEEL" : "STEERING FEEL";
}

inline const char* tuningParameterName(TuningParameter parameter) {
    switch (parameter) {
        case TuningParameter::Deadzone: return "Deadzone";
        case TuningParameter::Expo: return "Expo";
        case TuningParameter::Rate: return "Rate";
    }
    return "";
}

inline TuningParameter nextTuningParameter(TuningParameter parameter) {
    return static_cast<TuningParameter>(
        (static_cast<uint8_t>(parameter) + 1) % TUNING_PARAMETER_COUNT);
}

// 1-based position, for the "Step N of 3" the calibration step screen shows.
inline uint8_t tuningParameterStep(TuningParameter parameter) {
    return static_cast<uint8_t>(static_cast<uint8_t>(parameter) + 1);
}
