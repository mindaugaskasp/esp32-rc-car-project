#include "GearingSelector.h"
#include "app/persistence/SettingsStore.h"
#include "ui/GearingScreen.h"
#include <Arduino.h>

GearingSelector gearingSelector;

void GearingSelector::begin() {
    _pinionTeeth = activeSettings().pinionTeeth;
    _stepState = HeldAxisRepeatState{};
    show();
}

void GearingSelector::update(int joystickY, NavigationGesture gesture) {
    const int steppedTeeth = stepPinionTeeth(_pinionTeeth, detectHeldAxisStep(_stepState, joystickY, millis()));
    const bool saves = gesture == NavigationGesture::Tap;
    if (saves) savePinionTeeth(steppedTeeth);
    if (saves || steppedTeeth != _pinionTeeth) {
        _pinionTeeth = steppedTeeth;
        show();
    }
    if (gesture == NavigationGesture::LongPress) requestExit();
}

void GearingSelector::show() {
    gearingScreen.show(_pinionTeeth, activeSettings().pinionTeeth);
}
