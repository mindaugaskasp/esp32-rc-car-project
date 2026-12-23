#include "ResponseTuningScreen.h"
#include "ui/ScreenUtils.h"
#include "drivers/controls/InputConditioningLogic.h"
#include "drivers/debug/DebugLogger.h"
#include "config/ControlConfig.h"
#include "app/persistence/SettingsStore.h"
#include <Arduino.h>

void ResponseTuningScreen::begin(TuningAxis axis) {
    _axis = axis;
    _state = State::Adjusting;
    _selected = TuningParameter::Deadzone;
    // Start from what is in force, not from the compiled defaults, so tuning picks
    // up where the last session left off instead of silently discarding it.
    const AxisTuning& tuning = _axis == TuningAxis::Throttle ? activeSettings().throttle
                                                             : activeSettings().steering;
    _deadzone = tuning.deadzoneRaw;
    _expo = tuning.expoPerMille;
    _rate = tuning.ratePerMille;
    _lastAdjustMs = 0;
    showAdjusting(driveCenter());
}

VehicleData ResponseTuningScreen::update(int rawX, int rawY, NavigationGesture gesture) {
    unsigned long now = millis();

    if (_state == State::Confirmed) {
        showConfirmed();
        return buildCommand(driveCenter(), static_cast<uint32_t>(now));
    }

    if (gesture == NavigationGesture::Tap) _selected = nextTuningParameter(_selected);
    if (gesture == NavigationGesture::DoubleTap) {
        confirm();
        return buildCommand(driveCenter(), static_cast<uint32_t>(now));
    }

    applyAdjust(adjustAxisRaw(rawX, rawY), now);

    int conditioned = conditionedCommand(driveAxisRaw(rawX, rawY));
    showAdjusting(conditioned);
    return buildCommand(conditioned, static_cast<uint32_t>(now));
}

bool ResponseTuningScreen::isComplete() const { return _state == State::Confirmed; }

int ResponseTuningScreen::driveAxisRaw(int rawX, int rawY) const {
    return _axis == TuningAxis::Throttle ? rawY : rawX;
}

int ResponseTuningScreen::adjustAxisRaw(int rawX, int rawY) const {
    return _axis == TuningAxis::Throttle ? rawX : rawY;
}

int ResponseTuningScreen::driveCenter() const {
    return _axis == TuningAxis::Throttle ? activeSettings().throttle.centerRaw
                                        : activeSettings().steering.centerRaw;
}

int ResponseTuningScreen::adjustCenter() const {
    return _axis == TuningAxis::Throttle ? activeSettings().steering.centerRaw
                                        : activeSettings().throttle.centerRaw;
}

// Tunes the configured curve itself, so it deliberately carries no drive-mode floor:
// what is felt here is what Full Power gives once these values reach JoystickConfig.h.
int ResponseTuningScreen::conditionedCommand(int driveRaw) const {
    if (_axis == TuningAxis::Throttle) {
        return conditionAxis(driveRaw, THROTTLE_CENTER_RAW, THROTTLE_JOY_MIN, THROTTLE_JOY_MAX,
                             _deadzone, _expo, _rate, RESPONSE_NO_FLOOR);
    }
    return conditionAxis(driveRaw, STEERING_CENTER_RAW, STEERING_JOY_MIN, STEERING_JOY_MAX,
                         _deadzone, _expo, _rate, RESPONSE_NO_FLOOR);
}

// The tuned axis carries the conditioned command; the other axis is held at its
// rest point so only the actuator under test moves.
VehicleData ResponseTuningScreen::buildCommand(int conditionedDrive, uint32_t now) const {
    if (_axis == TuningAxis::Throttle) {
        return VehicleData{COMMAND_CENTER, conditionedDrive, now, 0};
    }
    return VehicleData{conditionedDrive, COMMAND_CENTER, now, 0};
}

void ResponseTuningScreen::applyAdjust(int adjustRaw, unsigned long now) {
    int deflection = adjustRaw - adjustCenter();
    if (abs(deflection) < ADJUST_THRESHOLD_RAW) return;
    if (now - _lastAdjustMs < ADJUST_INTERVAL_MS) return;
    _lastAdjustMs = now;

    int direction = deflection > 0 ? 1 : -1;
    switch (_selected) {
        case TuningParameter::Deadzone:
            _deadzone = constrain(_deadzone + direction * DEADZONE_STEP, JOY_DEADZONE_MIN, JOY_DEADZONE_MAX);
            break;
        case TuningParameter::Expo:
            _expo = constrain(_expo + direction * CURVE_STEP, 0, RESPONSE_FULL_SCALE);
            break;
        case TuningParameter::Rate:
            _rate = constrain(_rate + direction * CURVE_STEP, 0, RESPONSE_FULL_SCALE);
            break;
    }
}

void ResponseTuningScreen::confirm() {
    _state = State::Confirmed;
    const AxisTuning& current = _axis == TuningAxis::Throttle ? activeSettings().throttle
                                                             : activeSettings().steering;
    const AxisTuning tuned{current.centerRaw, current.minRaw, current.maxRaw,
                           _deadzone, _expo, _rate};
    if (_axis == TuningAxis::Throttle) {
        saveThrottleTuning(tuned);
    } else {
        saveSteeringTuning(tuned);
    }
    printResults();
    showConfirmed();
}

void ResponseTuningScreen::showAdjusting(int conditionedDrive) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    char line1[24];
    snprintf(line1, sizeof(line1), "%s: %d", tuningParameterName(_selected), selectedValue());

    char line2[48];
    snprintf(line2, sizeof(line2), "DZ%d Ex%d Rt%d %c:adj R2x:save",
             _deadzone, _expo, _rate, _axis == TuningAxis::Throttle ? 'X' : 'Y');

    char instruction[74];
    snprintf(instruction, sizeof(instruction), "%s\n%s", line1, line2);
    drawCalibrationStep(*driver, tuningAxisTitle(_axis), tuningParameterStep(_selected), 3, instruction, conditionedDrive);
}

void ResponseTuningScreen::showConfirmed() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    char line1[24];
    char line2[24];
    if (_axis == TuningAxis::Throttle) {
        snprintf(line1, sizeof(line1), "Expo %d Rate %d", _expo, _rate);
        snprintf(line2, sizeof(line2), "DEADZONE_Y %d", _deadzone);
    } else {
        snprintf(line1, sizeof(line1), "Expo %d Rate %d", _expo, _rate);
        snprintf(line2, sizeof(line2), "DEADZONE_X %d", _deadzone);
    }
    drawCalibrationResult(*driver, tuningAxisTitle(_axis), line1, line2, "Saved. Rhold:back");
}

void ResponseTuningScreen::printResults() const {
    if (_axis == TuningAxis::Throttle) {
        debugLogger.log("[FEEL] Throttle saved. Equivalent JoystickConfig.h defaults:");
        debugLogger.logf("[FEEL]   #define THROTTLE_EXPO %d", _expo);
        debugLogger.logf("[FEEL]   #define THROTTLE_RATE %d", _rate);
        debugLogger.logf("[FEEL]   #define JOY_DEADZONE_Y %d", _deadzone);
    } else {
        debugLogger.log("[FEEL] Steering saved. Equivalent JoystickConfig.h defaults:");
        debugLogger.logf("[FEEL]   #define STEERING_EXPO %d", _expo);
        debugLogger.logf("[FEEL]   #define STEERING_RATE %d", _rate);
        debugLogger.logf("[FEEL]   #define JOY_DEADZONE_X %d", _deadzone);
    }
}

int ResponseTuningScreen::selectedValue() const {
    switch (_selected) {
        case TuningParameter::Deadzone: return _deadzone;
        case TuningParameter::Expo: return _expo;
        case TuningParameter::Rate: return _rate;
    }
    return 0;
}

