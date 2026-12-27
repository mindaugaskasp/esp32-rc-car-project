#pragma once

#include "comm/DataTypes.h"
#include "drivers/controls/MenuCursorLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"
#include "drivers/controls/StickSwipeLogic.h"
#include "JoystickCalibrationScreen.h"
#include "ServoCalibrationScreen.h"
#include "ResponseTuningScreen.h"
#include "ThrottleTestScreen.h"

// Top-level calibration orchestrator.
// Shows a scrollable menu of all calibration modes.
// Y-tap up/down navigates; a tap launches the selected item; a long press backs out.
// A long press also cancels a running calibration, so every wizard keeps the tap
// and double tap for its own steps.
class CalibrationFlow {
public:
    void begin();
    // Runs Throttle Feel on its own, for the Motor menu page: finishing or cancelling
    // it asks to exit instead of showing the calibration list.
    void beginThrottleFeel();
    VehicleData update(int rawX, int rawY, NavigationGesture gesture);
    // Returns true (once) when the user long-presses at the menu root to exit.
    bool wantsExit();

private:
    // ResultPause holds the finished calibration's result on-screen until the user
    // presses the button, so they can read/note the reported values before returning.
    enum class State : uint8_t { Menu, Running, ResultPause };
    State _state = State::Menu;
    // The listed items first, in list order; Throttle Feel is not in the list.
    enum class Item : int8_t { JoystickAxis, ServoAlignment, SteeringFeel, ThrottleTest, ThrottleFeel };
    static constexpr int8_t LISTED_ITEM_COUNT = 4;
    static const char* const LISTED_ITEM_NAMES[LISTED_ITEM_COUNT];

    int8_t _cursor = 0;
    Item _active = Item::JoystickAxis;
    bool _openedFromList = true;

    JoystickCalibrationScreen _joystick;
    ServoCalibrationScreen _servoAlign;
    ResponseTuningScreen _responseTuning; // shared by the Throttle Feel & Steering Feel items
    ThrottleTestScreen _throttleTest;

    MenuCursorState _cursorState{};
    StickSwipeState _swipeState{};

    VehicleData updateMenu(int rawX, int rawY, NavigationGesture buttonGesture);
    VehicleData updateRunning(int rawX, int rawY, NavigationGesture gesture);
    void returnToMenu();
    void launch(Item item);
    VehicleData dispatchUpdate(int rawX, int rawY, NavigationGesture gesture);
    bool dispatchIsComplete();
    void showMenu();

    bool _wantsExit = false;
};

extern CalibrationFlow calibrationFlow;
