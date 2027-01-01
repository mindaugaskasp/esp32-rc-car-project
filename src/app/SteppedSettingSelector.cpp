#include "SteppedSettingSelector.h"
#include <Arduino.h>

void SteppedSettingSelector::begin() {
    _chosenValue = getSavedValue();
    _stepState = HeldAxisRepeatState{};
    show(_chosenValue);
}

void SteppedSettingSelector::update(int joystickY, NavigationGesture gesture) {
    const int stepped = getSteppedValue(_chosenValue, detectHeldAxisStep(_stepState, joystickY, millis()));
    const bool saves = gesture == NavigationGesture::Tap;
    if (saves) save(stepped);
    if (saves || stepped != _chosenValue) {
        _chosenValue = stepped;
        show(_chosenValue);
    }
    if (gesture == NavigationGesture::LongPress) requestExit();
}
