#include "DriveModeSelector.h"
#include "app/persistence/SettingsStore.h"
#include "ui/DriveModeScreen.h"
#include <Arduino.h>

DriveModeSelector driveModeSelector;

void DriveModeSelector::begin() {
    _cursor = indexOfDriveMode(activeSettings().driveMode);
    _cursorState = MenuCursorState{};
    _wantsExit = false;
    show();
}

void DriveModeSelector::update(int joystickY, NavigationGesture gesture) {
    const MenuCursorStep step = detectMenuCursorStep(_cursorState, joystickY, millis());
    if (step != MenuCursorStep::None) {
        _cursor = applyMenuCursorStep(_cursor, step, DRIVE_MODE_COUNT);
        show();
    }

    if (gesture == NavigationGesture::Tap) {
        saveDriveMode(driveModeAtIndex(_cursor));
        show();
    }
    if (gesture == NavigationGesture::LongPress) _wantsExit = true;
}

bool DriveModeSelector::wantsExit() {
    bool result = _wantsExit;
    _wantsExit = false;
    return result;
}

void DriveModeSelector::show() {
    driveModeScreen.show(activeSettings().driveMode, _cursor);
}
