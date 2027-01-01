#pragma once

#include <stdint.h>
#include "config/ControlConfig.h"
#include "drivers/controls/AutoSleepLogic.h"
#include "drivers/controls/DriveModeLogic.h"
#include "drivers/controls/DriveTrainLogic.h"
#include "drivers/controls/InputConditioningLogic.h"
#include "drivers/servo/ServoLogic.h"

// The settings a driver changes from the remote's menus and that survive a power
// cycle. Pure and header-only so the defaults and the validation are unit-tested;
// app/persistence/SettingsStore.h is what actually persists them.
//
// Everything here is the TRANSMITTER's alone. Commands leave the remote normalised
// onto the fixed wire scale (config/CommandProtocolConfig.h), so the car never needs
// to know which sticks are fitted or where they rest — which is what lets the rest
// points and travel endpoints live here rather than in both boards' compiled config.
//
// The servo trim and travel are the car's actuator calibration, but the car has no
// menu and no storage, so they live here too and ride on every command frame.

struct AxisTuning {
    int centerRaw;    // this stick's measured rest point
    int minRaw;       // travel endpoints, as swept during calibration
    int maxRaw;
    int deadzoneRaw;
    int expoPerMille;
    int ratePerMille;
};

struct RuntimeSettings {
    DriveMode driveMode;
    AxisTuning steering;
    AxisTuning throttle;
    ServoCalibration servo;
    DriveTrain driveTrain;
    AutoSleep autoSleep;
};

// The firmware's compiled-in configuration: what a board with empty storage is
// seeded with on first boot, and what a reset returns to.
inline RuntimeSettings buildDefaultRuntimeSettings() {
    return RuntimeSettings{
        DriveMode::FullPower,
        AxisTuning{STEERING_CENTER_RAW, STEERING_JOY_MIN, STEERING_JOY_MAX,
                   JOY_DEADZONE_X, STEERING_EXPO, STEERING_RATE},
        AxisTuning{THROTTLE_CENTER_RAW, THROTTLE_JOY_MIN, THROTTLE_JOY_MAX,
                   JOY_DEADZONE_Y, THROTTLE_EXPO, THROTTLE_RATE},
        buildDefaultServoCalibration(),
        buildReferenceDriveTrain(),
        buildDefaultAutoSleep(),
    };
}

inline int clampSetting(int value, int lowest, int highest) {
    if (value < lowest) return lowest;
    if (value > highest) return highest;
    return value;
}

inline bool isValidAxisTuning(const AxisTuning& tuning) {
    return tuning.minRaw >= 0 && tuning.maxRaw <= ADC_MAX_RAW
        && tuning.centerRaw > tuning.minRaw && tuning.centerRaw < tuning.maxRaw
        && tuning.deadzoneRaw >= JOY_DEADZONE_MIN && tuning.deadzoneRaw <= JOY_DEADZONE_MAX
        && tuning.expoPerMille >= -RESPONSE_FULL_SCALE && tuning.expoPerMille <= RESPONSE_FULL_SCALE
        && tuning.ratePerMille >= 0 && tuning.ratePerMille <= RESPONSE_FULL_SCALE;
}

// Storage can hand back anything — a value written by an older firmware, a partly
// written record, or corruption. Clamping rather than rejecting keeps a usable
// remote in every case; a stick that will not reach full travel beats one that
// refuses to start.
inline AxisTuning buildSanitizedAxisTuning(const AxisTuning& tuning) {
    const int minRaw = clampSetting(tuning.minRaw, 0, ADC_MAX_RAW);
    const int maxRaw = clampSetting(tuning.maxRaw, 0, ADC_MAX_RAW);
    // A centre outside its own travel would make one side of the axis unreachable,
    // so the travel is widened to contain it rather than the centre moved — the
    // measured rest point is the more trustworthy of the two.
    const int centerRaw = clampSetting(tuning.centerRaw, 1, ADC_MAX_RAW - 1);
    return AxisTuning{
        centerRaw,
        minRaw < centerRaw ? minRaw : 0,
        maxRaw > centerRaw ? maxRaw : ADC_MAX_RAW,
        clampSetting(tuning.deadzoneRaw, JOY_DEADZONE_MIN, JOY_DEADZONE_MAX),
        clampSetting(tuning.expoPerMille, -RESPONSE_FULL_SCALE, RESPONSE_FULL_SCALE),
        clampSetting(tuning.ratePerMille, 0, RESPONSE_FULL_SCALE),
    };
}

inline bool isValidDriveMode(int rawDriveMode) {
    return rawDriveMode >= 0 && rawDriveMode < DRIVE_MODE_COUNT;
}

inline RuntimeSettings buildSanitizedRuntimeSettings(const RuntimeSettings& settings) {
    return RuntimeSettings{
        settings.driveMode,
        buildSanitizedAxisTuning(settings.steering),
        buildSanitizedAxisTuning(settings.throttle),
        buildSanitizedServoCalibration(settings.servo),
        buildSanitizedDriveTrain(settings.driveTrain),
        buildSanitizedAutoSleep(settings.autoSleep),
    };
}
