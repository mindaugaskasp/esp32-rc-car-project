#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "drivers/controls/InputConditioningLogic.h"
#include "drivers/controls/RuntimeSettingsLogic.h"

// Which axis a ResponseTuningScreen instance tunes. Throttle drives the ESC with the
// left (throttle) stick; Steering drives the servo with the right stick. In both,
// the OTHER stick adjusts the selected parameter, so the tuned actuator can be
// driven and shaped at the same time.
enum class TuningAxis : uint8_t { Throttle, Steering };

enum class TuningParameter : uint8_t { Deadzone, Rate, Expo };

// What a tuning screen adjusts: Feel cycles through Deadzone and Rate, Curve shows the
// response curve and bends it with Expo.
enum class TuningTopic : uint8_t { Feel, Curve };

static constexpr uint8_t FEEL_PARAMETER_COUNT = 2;
static constexpr uint8_t TUNING_PARAMETER_COUNT = 3;

inline TuningParameter getFirstTuningParameter(TuningTopic topic) {
    return topic == TuningTopic::Curve ? TuningParameter::Expo : TuningParameter::Deadzone;
}

inline TuningParameter getNextTuningParameter(TuningParameter parameter) {
    switch (parameter) {
        case TuningParameter::Deadzone: return TuningParameter::Rate;
        case TuningParameter::Rate: return TuningParameter::Deadzone;
        case TuningParameter::Expo: break;
    }
    return TuningParameter::Expo;
}

inline const char* getTuningTitle(TuningAxis axis, TuningTopic topic) {
    if (topic == TuningTopic::Curve) return axis == TuningAxis::Throttle ? "THROTTLE CURVE" : "STEERING CURVE";
    return axis == TuningAxis::Throttle ? "THROTTLE FEEL" : "STEERING FEEL";
}

inline const char* getTuningParameterName(TuningParameter parameter) {
    switch (parameter) {
        case TuningParameter::Deadzone: return "Deadzone";
        case TuningParameter::Expo: return "Expo";
        case TuningParameter::Rate: return "Rate";
    }
    return "";
}

// 1-based position, for the "2/2" in the Feel screen's corner.
inline uint8_t getTuningParameterStep(TuningParameter parameter) {
    return static_cast<uint8_t>(static_cast<uint8_t>(parameter) + 1);
}

// The command a raw stick reading gives with this tuning. It carries no drive-mode cap,
// so what is felt while tuning is what Full Power gives.
inline int computeTunedCommand(const AxisTuning& tuning, int raw) {
    return computeConditionedAxis(raw, tuning.centerRaw, tuning.minRaw, tuning.maxRaw, tuning.deadzoneRaw,
                                  tuning.expoPerMille, tuning.ratePerMille, RESPONSE_NO_FLOOR);
}

static constexpr int TUNING_PERCENT_FULL = 100;
static constexpr int TUNING_PER_MILLE_PER_PERCENT = RESPONSE_FULL_SCALE / TUNING_PERCENT_FULL;

inline int computeRoundedPercent(int part, int whole) {
    return (part * TUNING_PERCENT_FULL + whole / 2) / whole;
}

// How much of full output a command is, whichever way it points.
inline int computeOutputPercentOf(int command) {
    const int deflection = command > COMMAND_CENTER ? command - COMMAND_CENTER : COMMAND_CENTER - command;
    return computeRoundedPercent(deflection, COMMAND_MAX - COMMAND_CENTER);
}

// How far the stick is pushed, whichever way.
inline int computeStickPercentOf(const AxisTuning& tuning, int raw) {
    const bool isPositive = raw > tuning.centerRaw;
    const int span = isPositive ? tuning.maxRaw - tuning.centerRaw : tuning.centerRaw - tuning.minRaw;
    const int percent = computeRoundedPercent(isPositive ? raw - tuning.centerRaw : tuning.centerRaw - raw, span);
    return percent > TUNING_PERCENT_FULL ? TUNING_PERCENT_FULL : percent;
}

// How much of full output the stick gives when pushed this far.
inline int computeOutputPercentAt(const AxisTuning& tuning, int stickPercent) {
    const int raw = tuning.centerRaw + (tuning.maxRaw - tuning.centerRaw) * stickPercent / TUNING_PERCENT_FULL;
    return computeOutputPercentOf(computeTunedCommand(tuning, raw));
}

inline const char* getCurveShapeName(int expoPerMille) {
    if (expoPerMille == 0) return "Straight";
    return expoPerMille > 0 ? "Gentle near center" : "Sharp near center";
}

inline const char* getTuningParameterPurpose(TuningParameter parameter) {
    switch (parameter) {
        case TuningParameter::Deadzone: return "Ignores small moves";
        case TuningParameter::Expo: return "Bends the curve";
        case TuningParameter::Rate: return "Most the stick can give";
    }
    return "";
}

inline void formatTuningValue(TuningParameter parameter, const AxisTuning& tuning, char* text, size_t textSize) {
    const char* const name = getTuningParameterName(parameter);
    switch (parameter) {
        case TuningParameter::Deadzone: snprintf(text, textSize, "%s %d", name, tuning.deadzoneRaw); break;
        case TuningParameter::Expo: snprintf(text, textSize, "%s %d%%", name, tuning.expoPerMille / TUNING_PER_MILLE_PER_PERCENT); break;
        case TuningParameter::Rate: snprintf(text, textSize, "%s %d%%", name, tuning.ratePerMille / TUNING_PER_MILLE_PER_PERCENT); break;
    }
}

// What the chosen value does, in numbers the driver can feel.
inline void formatTuningEffect(TuningParameter parameter, const AxisTuning& tuning, char* text, size_t textSize) {
    switch (parameter) {
        case TuningParameter::Deadzone:
            snprintf(text, textSize, "First %d%% of the stick", computeRoundedPercent(tuning.deadzoneRaw, tuning.maxRaw - tuning.centerRaw));
            break;
        case TuningParameter::Expo:
            snprintf(text, textSize, "Half stick gives %d%%", computeOutputPercentAt(tuning, TUNING_PERCENT_FULL / 2));
            break;
        case TuningParameter::Rate:
            snprintf(text, textSize, "Full stick gives %d%%", computeOutputPercentAt(tuning, TUNING_PERCENT_FULL));
            break;
    }
}
