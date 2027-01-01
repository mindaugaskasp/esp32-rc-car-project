#include "CalibrationFlow.h"
#include "app/persistence/SettingsStore.h"
#include "config/ControlConfig.h"
#include <Arduino.h>

CalibrationFlow calibrationFlow;

void CalibrationFlow::begin(Calibration calibration) {
    _active = calibration;
    _state = State::Running;
    _wantsExit = false;
    switch (calibration) {
        case Calibration::Sticks: _joystick.begin(); break;
        case Calibration::ServoAlignment: _servoAlign.begin(); break;
        case Calibration::SteeringFeel: _responseTuning.begin(TuningAxis::Steering, TuningTopic::Feel); break;
        case Calibration::ThrottleTest: _throttleTest.begin(); break;
        case Calibration::ThrottleFeel: _responseTuning.begin(TuningAxis::Throttle, TuningTopic::Feel); break;
        case Calibration::SteeringCurve: _responseTuning.begin(TuningAxis::Steering, TuningTopic::Curve); break;
        case Calibration::ThrottleCurve: _responseTuning.begin(TuningAxis::Throttle, TuningTopic::Curve); break;
    }
}

bool CalibrationFlow::takeExitRequest() {
    const bool requested = _wantsExit;
    _wantsExit = false;
    return requested;
}

// Also the cancel path, so a trim previewed but never confirmed leaves the wheels.
void CalibrationFlow::leave() {
    endServoCalibrationPreview();
    _wantsExit = true;
}

VehicleData CalibrationFlow::update(int rawX, int rawY, NavigationGesture gesture) {
    if (_state == State::Running) return updateRunning(rawX, rawY, gesture);
    // Hold on the result so the user can note the values; any press returns to the
    // menu, since there is nothing else to do on this screen.
    if (gesture == NavigationGesture::Tap || gesture == NavigationGesture::LongPress) {
        leave();
    } else {
        dispatchUpdate(ADC_MIDPOINT_RAW, ADC_MIDPOINT_RAW, NavigationGesture::None); // keeps the result scrolling
    }
    return buildNeutralCommand();
}

VehicleData CalibrationFlow::updateRunning(int rawX, int rawY, NavigationGesture gesture) {
    // A long press cancels the running calibration. Swallowing it here is what
    // leaves the tap and double tap free for the wizard's own steps.
    if (gesture == NavigationGesture::LongPress) {
        leave();
        return buildNeutralCommand();
    }

    const VehicleData data = dispatchUpdate(rawX, rawY, gesture);
    if (isActiveCalibrationComplete()) _state = State::ResultPause;
    return data;
}

VehicleData CalibrationFlow::dispatchUpdate(int rawX, int rawY, NavigationGesture gesture) {
    switch (_active) {
        case Calibration::Sticks: return _joystick.update(rawX, rawY, gesture);
        case Calibration::ServoAlignment: return _servoAlign.update(rawY, gesture);
        case Calibration::SteeringFeel:
        case Calibration::SteeringCurve:
        case Calibration::ThrottleCurve:
        case Calibration::ThrottleFeel: return _responseTuning.update(rawX, rawY, gesture);
        case Calibration::ThrottleTest: return _throttleTest.update(rawY, gesture);
    }
    return buildNeutralCommand();
}

bool CalibrationFlow::isActiveCalibrationComplete() {
    switch (_active) {
        case Calibration::Sticks: return _joystick.isComplete();
        case Calibration::ServoAlignment: return _servoAlign.isComplete();
        case Calibration::SteeringFeel:
        case Calibration::SteeringCurve:
        case Calibration::ThrottleCurve:
        case Calibration::ThrottleFeel: return _responseTuning.isComplete();
        case Calibration::ThrottleTest: break;
    }
    return false;
}
