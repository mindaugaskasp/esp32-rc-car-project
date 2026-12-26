#include "CalibrationFlow.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include "config/ControlConfig.h"
#include "app/persistence/SettingsStore.h"
#include <Arduino.h>

CalibrationFlow calibrationFlow;

const char* const CalibrationFlow::ITEM_NAMES[ITEM_COUNT] = {
    "Joystick Axis",
    "Servo Alignment",
    "Throttle Feel",
    "Steering Feel",
    "Throttle Test",
};

void CalibrationFlow::begin() {
    _state = State::Menu;
    _cursor = 0;
    _active = -1;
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
    _state = State::Menu;
    _active = -1;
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
        _cursor = applyMenuCursorStep(_cursor, step, ITEM_COUNT);
        showMenu();
    }

    if (gesture == NavigationGesture::SwipeRight) {
        _active = _cursor;
        _state = State::Running;
        launchActive();
        _cursorState = MenuCursorState{};
    }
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

void CalibrationFlow::launchActive() {
    switch (_active) {
        case 0: _joystick.begin(); break;
        case 1: _servoAlign.begin(); break;
        case 2: _responseTuning.begin(TuningAxis::Throttle); break;
        case 3: _responseTuning.begin(TuningAxis::Steering); break;
        case 4: _throttleTest.begin(); break;
    }
}

VehicleData CalibrationFlow::dispatchUpdate(int rawX, int rawY, NavigationGesture gesture) {
    switch (_active) {
        case 0: return _joystick.update(rawX, rawY, gesture);
        case 1: return _servoAlign.update(rawY, gesture);
        case 2:
        case 3: return _responseTuning.update(rawX, rawY, gesture);
        case 4: return _throttleTest.update(rawY, gesture);
    }
    return makeNeutralCommand();
}

bool CalibrationFlow::dispatchIsComplete() {
    switch (_active) {
        case 0: return _joystick.isComplete();
        case 1: return _servoAlign.isComplete();
        case 2:
        case 3: return _responseTuning.isComplete();
    }
    return false;
}

void CalibrationFlow::showMenu() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    const char* above = (_cursor > 0) ? ITEM_NAMES[_cursor - 1] : nullptr;
    const char* below = (_cursor < ITEM_COUNT - 1) ? ITEM_NAMES[_cursor + 1] : nullptr;

    char selected[26];
    snprintf(selected, sizeof(selected), "> %s", ITEM_NAMES[_cursor]);

    drawCalibrationMenu(*driver, above, selected, below);
}
