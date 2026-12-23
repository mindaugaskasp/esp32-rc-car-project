#pragma once
#include <stdint.h>
#include "drivers/controls/NavigationGestureLogic.h"

// Restores every stored setting to the firmware's compiled-in defaults. Erasing is
// irreversible, so it takes a double tap to confirm: a plain tap is what selected
// this row, and that press must never be enough to wipe the settings. A long press
// leaves without touching storage. Mirrors SafetyMode's begin()/update()/wantsExit().
class SettingsResetMode {
public:
    void begin();
    void update(NavigationGesture gesture);
    bool wantsExit();

private:
    bool _resetDone = false;
    bool _wantsExit = false;
};

extern SettingsResetMode settingsResetMode;
