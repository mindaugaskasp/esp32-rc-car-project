#include "ServoCalibrationScreen.h"
#include "ui/calibration/ServoCalibrationLogic.h"
#include "app/persistence/SettingsStore.h"
#include "ui/ScreenUtils.h"
#include "config/CommandProtocolConfig.h"
#include "config/ControlConfig.h"
#include <Arduino.h>

static constexpr const char* WIZARD_TITLE = "SERVO ALIGNMENT";
static constexpr uint8_t WIZARD_STEP_COUNT = 5;

static int computeBarValue(int value, int lowest, int highest) {
    return static_cast<int>(static_cast<long>(value - lowest) * ADC_MAX_RAW / (highest - lowest));
}

void ServoCalibrationScreen::begin() {
    _state = State::AlignCenter;
    _calibration = getActiveSettings().servo;
    _stepState = HeldAxisRepeatState{};
    _isPictureOutdated = true;
}

void ServoCalibrationScreen::stepActiveValue(int direction) {
    switch (_state) {
        case State::TrimCenter:
            _calibration.trimMicros = stepServoTrimMicros(_calibration.trimMicros, direction);
            break;
        case State::LeftLimit:
            _calibration.leftTravelMicros = stepServoTravelMicros(
                _calibration.leftTravelMicros, direction, computeLargestTravelMicros(_calibration, /*isLeft=*/true));
            break;
        case State::RightLimit:
            _calibration.rightTravelMicros = stepServoTravelMicros(
                _calibration.rightTravelMicros, direction, computeLargestTravelMicros(_calibration, /*isLeft=*/false));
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

int ServoCalibrationScreen::getHeldSteeringCommand() const {
    if (_state == State::Direction || _state == State::LeftLimit) return COMMAND_MIN;
    if (_state == State::RightLimit) return COMMAND_MAX;
    return COMMAND_CENTER;
}

VehicleData ServoCalibrationScreen::update(int rawY, NavigationGesture gesture) {
    if (_state == State::Complete) {
        showActiveStep();
        return buildNeutralCommand();
    }
    const int step = detectHeldAxisStep(_stepState, rawY, millis());
    stepActiveValue(step);
    if (_state == State::Direction && gesture == NavigationGesture::DoubleTap) {
        _calibration = buildSwappedSteeringCalibration(_calibration);
    }
    previewServoCalibration(_calibration);
    if (gesture == NavigationGesture::Tap) advanceToNextStep();
    if (step != HELD_AXIS_NONE || gesture != NavigationGesture::None) _isPictureOutdated = true;
    sendPictureIfOutdated();
    return buildCommand(getHeldSteeringCommand(), COMMAND_CENTER);
}

// The whole picture at once, right before the command that moves the servo, so the number
// and the wheels change together. Holding the loop for the 27 ms this takes is safe here:
// the throttle stays neutral, and it is a small part of COMMAND_LOSS_TIMEOUT_MS.
void ServoCalibrationScreen::sendPictureIfOutdated() {
    ScreenDriver* driver = getScreenDriver();
    if (!_isPictureOutdated || !driver || !driver->isReadyForFrame()) return;
    _isPictureOutdated = false;
    showActiveStep();
    driver->sendFrameNow();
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
                                computeBarValue(_calibration.trimMicros, SERVO_TRIM_MIN_MICROS,
                                                SERVO_TRIM_MAX_MICROS));
            break;
        case State::Direction:
            drawCalibrationStep(*driver, WIZARD_TITLE, 3, WIZARD_STEP_COUNT,
                                "Wheels turned LEFT?\nRtap:yes R2x:no, swap", -1);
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
    snprintf(instruction, sizeof(instruction), "%s travel: %d us\nY:adj  Rtap:%s", side,
             travelMicros, tapAction);
    drawCalibrationStep(driver, WIZARD_TITLE, step, WIZARD_STEP_COUNT, instruction,
                        computeBarValue(travelMicros, SERVO_TRAVEL_MIN_MICROS,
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
