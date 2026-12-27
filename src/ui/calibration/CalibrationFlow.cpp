#include "CalibrationFlow.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include "config/ControlConfig.h"
#include "app/persistence/SettingsStore.h"
#include <Arduino.h>

CalibrationFlow calibrationFlow;

const char* const CalibrationFlow::LISTED_ITEM_NAMES[LISTED_ITEM_COUNT] = {
    "Joystick Axis",
    "Servo Alignment",
    "Steering Feel",
    "Throttle Test",
};

void CalibrationFlow::beginThrottleFeel() {
    _openedFromList = false;
    _wantsExit = false;
    launch(Item::ThrottleFeel);
}

void CalibrationFlow::begin() {
    _openedFromList = true;
    _state = State::Menu;
    _cursor = 0;
    _wantsExit = false;
    _cursorState = MenuCursorState{};
    _swipeState = StickSwipeState{};
    showMenu();
}

bool CalibrationFlow::wantsExit() {
    if (_wantsExit) { _wantsExit = false; return true; }
    return false;
}

// Also the cancel path, so a trim previewed but never confirmed leaves the wheels.
void CalibrationFlow::returnToMenu() {
    endServoCalibrationPreview();
    if (!_openedFromList) {
        _wantsExit = true;
        return;
    }
    _state = State::Menu;
    _cursorState = MenuCursorState{};
    _swipeState = StickSwipeState{};
    showMenu();
}

VehicleData CalibrationFlow::update(int rawX, int rawY, NavigationGesture gesture) {
    const VehicleData neutral = makeNeutralCommand();
    switch (_state) {
        case State::Menu: return updateMenu(rawX, rawY, gesture);
        case State::Running: return updateRunning(rawX, rawY, gesture);
        case State::ResultPause:
            // Hold on the result so the user can note the values; any press returns
            // to the menu, since there is nothing else to do on this screen.
            if (gesture == NavigationGesture::Tap || gesture == NavigationGesture::LongPress) {
                returnToMenu();
                return neutral;
            }
            dispatchUpdate(ADC_MIDPOINT_RAW, ADC_MIDPOINT_RAW, NavigationGesture::None); // keeps the result scrolling
            return neutral;
    }
    return neutral;
}

VehicleData CalibrationFlow::updateMenu(int rawX, int rawY, NavigationGesture buttonGesture) {
    const NavigationGesture gesture = gestureWithStickSwipes(_swipeState, buttonGesture, rawX, millis());
    const MenuCursorStep step = detectMenuCursorStep(_cursorState, rawY, millis());
    if (step != MenuCursorStep::None) {
        _cursor = applyMenuCursorStep(_cursor, step, LISTED_ITEM_COUNT);
        showMenu();
    }

    if (gesture == NavigationGesture::SwipeRight) launch(static_cast<Item>(_cursor));
    if (isBackGesture(gesture)) _wantsExit = true;

    return makeNeutralCommand();
}

VehicleData CalibrationFlow::updateRunning(int rawX, int rawY, NavigationGesture gesture) {
    // A long press cancels the running calibration. Swallowing it here is what
    // leaves the tap and double tap free for the wizard's own steps.
    if (gesture == NavigationGesture::LongPress) {
        returnToMenu();
        return makeNeutralCommand();
    }

    VehicleData data = dispatchUpdate(rawX, rawY, gesture);

    if (dispatchIsComplete()) _state = State::ResultPause;

    return data;
}

void CalibrationFlow::launch(Item item) {
    _active = item;
    _state = State::Running;
    _cursorState = MenuCursorState{};
    switch (item) {
        case Item::JoystickAxis: _joystick.begin(); break;
        case Item::ServoAlignment: _servoAlign.begin(); break;
        case Item::SteeringFeel: _responseTuning.begin(TuningAxis::Steering); break;
        case Item::ThrottleTest: _throttleTest.begin(); break;
        case Item::ThrottleFeel: _responseTuning.begin(TuningAxis::Throttle); break;
    }
}

VehicleData CalibrationFlow::dispatchUpdate(int rawX, int rawY, NavigationGesture gesture) {
    switch (_active) {
        case Item::JoystickAxis: return _joystick.update(rawX, rawY, gesture);
        case Item::ServoAlignment: return _servoAlign.update(rawY, gesture);
        case Item::SteeringFeel:
        case Item::ThrottleFeel: return _responseTuning.update(rawX, rawY, gesture);
        case Item::ThrottleTest: return _throttleTest.update(rawY, gesture);
    }
    return makeNeutralCommand();
}

bool CalibrationFlow::dispatchIsComplete() {
    switch (_active) {
        case Item::JoystickAxis: return _joystick.isComplete();
        case Item::ServoAlignment: return _servoAlign.isComplete();
        case Item::SteeringFeel:
        case Item::ThrottleFeel: return _responseTuning.isComplete();
        case Item::ThrottleTest: break;
    }
    return false;
}

void CalibrationFlow::showMenu() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    const char* above = (_cursor > 0) ? LISTED_ITEM_NAMES[_cursor - 1] : nullptr;
    const char* below = (_cursor < LISTED_ITEM_COUNT - 1) ? LISTED_ITEM_NAMES[_cursor + 1] : nullptr;

    char selected[26];
    snprintf(selected, sizeof(selected), "> %s", LISTED_ITEM_NAMES[_cursor]);

    drawCalibrationMenu(*driver, above, selected, below);
}
