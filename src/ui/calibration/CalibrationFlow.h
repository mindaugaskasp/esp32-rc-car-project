#pragma once

#include "comm/DataTypes.h"
#include "drivers/controls/NavigationGestureLogic.h"
#include "JoystickCalibrationScreen.h"
#include "ServoCalibrationScreen.h"
#include "ResponseTuningScreen.h"
#include "ThrottleTestScreen.h"

enum class Calibration : uint8_t { Sticks, ServoAlignment, SteeringFeel, ThrottleTest, ThrottleFeel, SteeringCurve, ThrottleCurve };

// Runs one calibration, chosen from the menu, and holds its result on the screen until a
// click. A long press cancels it, so every wizard keeps the
// tap and double tap for its own steps.
class CalibrationFlow {
public:
    void begin(Calibration calibration);
    VehicleData update(int rawX, int rawY, NavigationGesture gesture);
    // True once when it was cancelled or its result was read.
    bool takeExitRequest();

private:
    VehicleData updateRunning(int rawX, int rawY, NavigationGesture gesture);
    VehicleData dispatchUpdate(int rawX, int rawY, NavigationGesture gesture);
    bool isActiveCalibrationComplete();
    void leave();

    enum class State : uint8_t { Running, ResultPause };
    State _state = State::Running;
    Calibration _active = Calibration::Sticks;
    bool _wantsExit = false;

    JoystickCalibrationScreen _joystick;
    ServoCalibrationScreen _servoAlign;
    ResponseTuningScreen _responseTuning; // shared by the Feel and Curve screens of both axes
    ThrottleTestScreen _throttleTest;
};

extern CalibrationFlow calibrationFlow;
