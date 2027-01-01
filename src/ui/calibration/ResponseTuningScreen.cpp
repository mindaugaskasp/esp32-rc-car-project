#include "ResponseTuningScreen.h"
#include "ui/ScreenUtils.h"
#include "ui/calibration/ResponseCurveView.h"
#include "drivers/controls/InputConditioningLogic.h"
#include "drivers/debug/DebugLogger.h"
#include "config/ControlConfig.h"
#include "app/persistence/SettingsStore.h"
#include <Arduino.h>

void ResponseTuningScreen::begin(TuningAxis axis, TuningTopic topic) {
    _axis = axis;
    _topic = topic;
    _state = State::Adjusting;
    _selected = getFirstTuningParameter(topic);
    // Start from what is in force, not from the compiled defaults, so tuning picks
    // up where the last session left off instead of silently discarding it.
    _tuning = _axis == TuningAxis::Throttle ? getActiveSettings().throttle : getActiveSettings().steering;
    _lastAdjustMs = 0;
    showAdjusting(_tuning.centerRaw);
}

VehicleData ResponseTuningScreen::update(int rawX, int rawY, NavigationGesture gesture) {
    const unsigned long now = millis();

    if (_state == State::Confirmed) {
        showConfirmed();
        return buildNeutralCommand();
    }

    if (gesture == NavigationGesture::Tap) _selected = getNextTuningParameter(_selected);
    if (gesture == NavigationGesture::DoubleTap) {
        confirm();
        return buildNeutralCommand();
    }

    applyAdjust(getAdjustAxisRaw(rawX, rawY), now);

    const int driveRaw = getDriveAxisRaw(rawX, rawY);
    showAdjusting(driveRaw);
    return buildDriveCommand(computeTunedCommand(_tuning, driveRaw));
}

bool ResponseTuningScreen::isComplete() const { return _state == State::Confirmed; }

int ResponseTuningScreen::getDriveAxisRaw(int rawX, int rawY) const {
    return _axis == TuningAxis::Throttle ? rawY : rawX;
}

int ResponseTuningScreen::getAdjustAxisRaw(int rawX, int rawY) const {
    return _axis == TuningAxis::Throttle ? rawX : rawY;
}

int ResponseTuningScreen::getAdjustCenter() const {
    return _axis == TuningAxis::Throttle ? getActiveSettings().steering.centerRaw
                                        : getActiveSettings().throttle.centerRaw;
}

// The tuned axis carries the conditioned command; the other axis is held at its
// rest point so only the actuator under test moves.
VehicleData ResponseTuningScreen::buildDriveCommand(int conditionedDrive) const {
    if (_axis == TuningAxis::Throttle) {
        return buildCommand(COMMAND_CENTER, conditionedDrive);
    }
    return buildCommand(conditionedDrive, COMMAND_CENTER);
}

void ResponseTuningScreen::applyAdjust(int adjustRaw, unsigned long now) {
    const int deflection = adjustRaw - getAdjustCenter();
    if (abs(deflection) < ADJUST_THRESHOLD_RAW) return;
    if (now - _lastAdjustMs < ADJUST_INTERVAL_MS) return;
    _lastAdjustMs = now;

    const int direction = deflection > 0 ? 1 : -1;
    switch (_selected) {
        case TuningParameter::Deadzone: _tuning.deadzoneRaw += direction * DEADZONE_STEP; break;
        case TuningParameter::Expo: _tuning.expoPerMille += direction * CURVE_STEP; break;
        case TuningParameter::Rate: _tuning.ratePerMille += direction * CURVE_STEP; break;
    }
    _tuning = buildSanitizedAxisTuning(_tuning);
}

void ResponseTuningScreen::confirm() {
    _state = State::Confirmed;
    if (_axis == TuningAxis::Throttle) {
        saveThrottleTuning(_tuning);
    } else {
        saveSteeringTuning(_tuning);
    }
    printResults();
    showConfirmed();
}

static constexpr int VALUE_BASELINE = 26;
static constexpr int PURPOSE_BASELINE = 36;
static constexpr int EFFECT_BASELINE = 45;
static constexpr int OUTPUT_BAR_Y = 49;
static constexpr int OUTPUT_BAR_HEIGHT = 5;
static constexpr size_t LINE_CAPACITY = 27; // characters of the small font across the panel, and the terminator

// How much the stick gives right now, whichever way it is pushed.
static void drawOutputBar(ScreenDriver& driver, int command) {
    const int fillWidth = abs(command - COMMAND_CENTER) * ScreenDriver::W / (COMMAND_MAX - COMMAND_CENTER);
    driver.drawFrame(0, OUTPUT_BAR_Y, ScreenDriver::W, OUTPUT_BAR_HEIGHT);
    if (fillWidth > 0) driver.drawBox(0, OUTPUT_BAR_Y, fillWidth, OUTPUT_BAR_HEIGHT);
}

void ResponseTuningScreen::drawFeel(ScreenDriver& driver, int command) const {
    char value[LINE_CAPACITY];
    char effect[LINE_CAPACITY];
    char step[8];
    formatTuningValue(_selected, _tuning, value, sizeof(value));
    formatTuningEffect(_selected, _tuning, effect, sizeof(effect));
    snprintf(step, sizeof(step), "%d/%d", getTuningParameterStep(_selected), FEEL_PARAMETER_COUNT);
    drawScreenHeaderCorner(driver, step);
    driver.setFont(ScreenFont::Medium);
    driver.drawText(0, VALUE_BASELINE, value);
    driver.setFont(ScreenFont::Small);
    driver.drawText(0, PURPOSE_BASELINE, getTuningParameterPurpose(_selected));
    driver.drawText(0, EFFECT_BASELINE, effect);
    drawOutputBar(driver, command);
}

void ResponseTuningScreen::showAdjusting(int driveRaw) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver || !driver->isReadyForFrame()) return;
    driver->clear();
    drawScreenHeader(*driver, getTuningTitle(_axis, _topic));
    if (_topic == TuningTopic::Curve) {
        drawResponseCurve(*driver, _tuning, driveRaw);
    } else {
        drawFeel(*driver, computeTunedCommand(_tuning, driveRaw));
    }
    char hint[32];
    snprintf(hint, sizeof(hint), "%c:adj %sR2x:save", _axis == TuningAxis::Throttle ? 'X' : 'Y',
             _topic == TuningTopic::Feel ? "Rtap:next " : "");
    drawScreenFooter(*driver, hint, nullptr);
    driver->queueFrame();
}

void ResponseTuningScreen::showConfirmed() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    char lines[TUNING_PARAMETER_COUNT][LINE_CAPACITY];
    for (uint8_t index = 0; index < TUNING_PARAMETER_COUNT; index++) {
        formatTuningValue(static_cast<TuningParameter>(index), _tuning, lines[index], sizeof(lines[index]));
    }
    char curve[2 * LINE_CAPACITY];
    snprintf(curve, sizeof(curve), "%s, %s", lines[1], lines[2]);
    drawCalibrationResult(*driver, getTuningTitle(_axis, _topic), curve, lines[0], "Saved. Rhold:back");
}

void ResponseTuningScreen::printResults() const {
    if (_axis == TuningAxis::Throttle) {
        debugLogger.log("[FEEL] Throttle saved. Equivalent JoystickConfig.h defaults:");
        debugLogger.logf("[FEEL]   #define THROTTLE_EXPO %d", _tuning.expoPerMille);
        debugLogger.logf("[FEEL]   #define THROTTLE_RATE %d", _tuning.ratePerMille);
        debugLogger.logf("[FEEL]   #define JOY_DEADZONE_Y %d", _tuning.deadzoneRaw);
    } else {
        debugLogger.log("[FEEL] Steering saved. Equivalent JoystickConfig.h defaults:");
        debugLogger.logf("[FEEL]   #define STEERING_EXPO %d", _tuning.expoPerMille);
        debugLogger.logf("[FEEL]   #define STEERING_RATE %d", _tuning.ratePerMille);
        debugLogger.logf("[FEEL]   #define JOY_DEADZONE_X %d", _tuning.deadzoneRaw);
    }
}
