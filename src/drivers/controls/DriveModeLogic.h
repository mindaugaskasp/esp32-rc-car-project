#pragma once
#include <stdint.h>
#include "config/ControlConfig.h"
#include "drivers/controls/InputConditioningLogic.h"

// The driver-selectable speed limit. Pure and header-only (no Arduino/hardware
// deps) so it is unit-tested natively; the values it reads live in
// config/DriveModeConfig.h.
//
// A drive mode is nothing but the throttle half of a response curve: the
// transmitter conditions the throttle axis with the mode's rate and floor before
// the command leaves the remote, so the car's firmware is untouched and both
// boards stay free of any new wire field. Steering is never limited.
//
// Declared slowest first — the enum order is the order the Drive Mode screen
// lists them in.
enum class DriveMode : uint8_t { Turtle, SuperSlow, Slow, Average, FullPower };

static constexpr int8_t DRIVE_MODE_COUNT = 5;
static_assert(static_cast<int8_t>(DriveMode::FullPower) + 1 == DRIVE_MODE_COUNT,
              "DRIVE_MODE_COUNT must match the DriveMode enum");

// What the throttle axis is conditioned with for the selected mode — see
// shapeDeflection() in InputConditioningLogic.h for both fields' meaning.
struct ThrottleLimit {
    int ratePerMille;
    int floorPerMille;
};

// Share of full power the mode allows, per-mille. Full Power is the whole scale,
// so it is the one mode that adds nothing to the tuned configuration.
inline int throttleCapForDriveMode(DriveMode mode) {
    switch (mode) {
        case DriveMode::Turtle: return DRIVE_MODE_TURTLE_RATE;
        case DriveMode::SuperSlow: return DRIVE_MODE_SUPER_SLOW_RATE;
        case DriveMode::Slow: return DRIVE_MODE_SLOW_RATE;
        case DriveMode::Average: return DRIVE_MODE_AVERAGE_RATE;
        case DriveMode::FullPower: return RESPONSE_FULL_SCALE;
    }
    return RESPONSE_FULL_SCALE;
}

// The cap scales the tuned rate rather than replacing it, so whatever the
// Throttle Feel calibration decided full power means on this car is what Full Power
// still gives — and what the limited modes take their share of. An unlimited mode
// carries no floor, leaving the default behavior byte-for-byte unchanged; only a
// limited one needs lifting clear of the ESC's neutral band.
inline ThrottleLimit throttleLimitForDriveMode(DriveMode mode, int tunedRatePerMille) {
    const int capPerMille = throttleCapForDriveMode(mode);
    if (capPerMille >= RESPONSE_FULL_SCALE) {
        return ThrottleLimit{tunedRatePerMille, RESPONSE_NO_FLOOR};
    }
    return ThrottleLimit{tunedRatePerMille * capPerMille / RESPONSE_FULL_SCALE,
                         DRIVE_MODE_THROTTLE_FLOOR};
}

inline int driveModeMaxThrottlePercent(DriveMode mode) {
    return throttleCapForDriveMode(mode) * 100 / RESPONSE_FULL_SCALE;
}

inline const char* driveModeName(DriveMode mode) {
    switch (mode) {
        case DriveMode::Turtle: return "Turtle";
        case DriveMode::SuperSlow: return "Super Slow";
        case DriveMode::Slow: return "Slow";
        case DriveMode::Average: return "Average";
        case DriveMode::FullPower: return "Full Power";
    }
    return "";
}

// Row index <-> mode, for the Drive Mode screen. An index outside the list falls
// back to the slowest mode, which is index 0.
inline DriveMode driveModeAtIndex(int8_t index) {
    if (index < 0 || index >= DRIVE_MODE_COUNT) return DriveMode::Turtle;
    return static_cast<DriveMode>(index);
}

inline int8_t indexOfDriveMode(DriveMode mode) {
    return static_cast<int8_t>(mode);
}
