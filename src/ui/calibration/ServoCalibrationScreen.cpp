#include "ServoCalibrationScreen.h"
#include "ui/calibration/ServoCalibrationLogic.h"
#include "app/persistence/SettingsStore.h"
#include "ui/ScreenUtils.h"
#include "config/CommandProtocolConfig.h"
#include "config/ControlConfig.h"
#include <Arduino.h>

static constexpr const char* WIZARD_TITLE = "SERVO ALIGNMENT";
static constexpr uint8_t WIZARD_STEP_COUNT = 5;

static int barValueWithinRange(int value, int lowest, int highest) {
    return static_cast<int>(static_cast<long>(value - lowest) * ADC_MAX_RAW / (highest - lowest));
}

void ServoCalibrationScreen::begin() {
    _state = State::AlignCenter;
    _calibration = activeSettings().servo;
    _stepState = HeldAxisRepeatState{};
    showActiveStep();
}

void ServoCalibrationScreen::stepActiveValue(int direction) {
    switch (_state) {
        case State::TrimCenter:
            _calibration.trimMicros = stepServoTrimMicros(_calibration.trimMicros, direction);
            break;
        case State::LeftLimit:
            _calibration.leftTravelMicros =
                stepServoTravelMicros(_calibration.leftTravelMicros, direction);
            break;
        case State::RightLimit:
            _calibration.rightTravelMicros =
                stepServoTravelMicros(_calibration.rightTravelMicros, direction);
            break;
        case State::AlignCenter:
        case State::Direction:
        case State::Complete:
            break;
    }
}

void ServoCalibrationScreen::advanceToNextStep() {
    _stepState = HeldAxisRepeatState{};
    switch (_state) {
        case State::AlignCenter: _state = State::TrimCenter; break;
        case State::TrimCenter: _state = State::Direction; break;
        case State::Direction: _state = State::LeftLimit; break;
        case State::LeftLimit: _state = State::RightLimit; break;
        case State::RightLimit:
            saveServoCalibration(_calibration);
            _state = State::Complete;
            break;
        case State::Complete: break;
    }
}

int ServoCalibrationScreen::heldSteeringCommand() const {
    if (_state == State::Direction || _state == State::LeftLimit) return COMMAND_MIN;
    if (_state == State::RightLimit) return COMMAND_MAX;
    return COMMAND_CENTER;
}

VehicleData ServoCalibrationScreen::update(int rawY, NavigationGesture gesture) {
    const unsigned long now = millis();
    if (_state != State::Complete) {
        stepActiveValue(detectHeldAxisStep(_stepState, rawY, now));
        if (_state == State::Direction && gesture == NavigationGesture::DoubleTap) {
            _calibration = withSteeringDirectionSwapped(_calibration);
        }
        previewServoCalibration(_calibration);
        if (gesture == NavigationGesture::Tap) advanceToNextStep();
    }
    showActiveStep();
    return makeCommand(heldSteeringCommand(), COMMAND_CENTER, static_cast<uint32_t>(now));
}

bool ServoCalibrationScreen::isComplete() const { return _state == State::Complete; }

void ServoCalibrationScreen::showActiveStep() const {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    char instruction[40];
    switch (_state) {
        case State::AlignCenter:
            drawCalibrationStep(*driver, WIZARD_TITLE, 1, WIZARD_STEP_COUNT,
                                "Wheels straight?\nRtap: proceed", -1);
            break;
        case State::TrimCenter:
            snprintf(instruction, sizeof(instruction), "Trim: %+d us\nY:adj  Rtap:next",
                     _calibration.trimMicros);
            drawCalibrationStep(*driver, WIZARD_TITLE, 2, WIZARD_STEP_COUNT, instruction,
                                barValueWithinRange(_calibration.trimMicros, SERVO_TRIM_MIN_MICROS,
                                                    SERVO_TRIM_MAX_MICROS));
            break;
        case State::Direction:
            snprintf(instruction, sizeof(instruction), "Points LEFT? %s\nR2x:swap  Rtap:next",
                     _calibration.isDirectionReversed ? "swapped" : "normal");
            drawCalibrationStep(*driver, WIZARD_TITLE, 3, WIZARD_STEP_COUNT, instruction, -1);
            break;
        case State::LeftLimit:
            showTravelLimit(*driver, 4, "Left", _calibration.leftTravelMicros, "next");
            break;
        case State::RightLimit:
            showTravelLimit(*driver, 5, "Right", _calibration.rightTravelMicros, "save");
            break;
        case State::Complete:
            showResult(*driver);
            break;
    }
}

void ServoCalibrationScreen::showTravelLimit(ScreenDriver& driver, uint8_t step, const char* side,
                                             int travelMicros, const char* tapAction) const {
    char instruction[40];
    snprintf(instruction, sizeof(instruction), "%s limit: %d us\nY:adj  Rtap:%s", side,
             travelMicros, tapAction);
    drawCalibrationStep(driver, WIZARD_TITLE, step, WIZARD_STEP_COUNT, instruction,
                        barValueWithinRange(travelMicros, SERVO_TRAVEL_MIN_MICROS,
                                            SERVO_TRAVEL_MAX_MICROS));
}

void ServoCalibrationScreen::showResult(ScreenDriver& driver) const {
    char trimLine[32];
    char travelLine[28];
    snprintf(trimLine, sizeof(trimLine), "Trim: %+d us, %s", _calibration.trimMicros,
             _calibration.isDirectionReversed ? "swapped" : "normal");
    snprintf(travelLine, sizeof(travelLine), "L:%d R:%d us", _calibration.leftTravelMicros,
             _calibration.rightTravelMicros);
    drawCalibrationResult(driver, "SERVO CAL SAVED", trimLine, travelLine, "Rhold:back");
}
