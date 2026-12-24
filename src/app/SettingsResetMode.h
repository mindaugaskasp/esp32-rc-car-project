#pragma once
#include <stdint.h>
#include "app/SettingScreen.h"

// Restores every stored setting to the firmware's compiled-in defaults. Erasing is
// irreversible, so it takes a double tap to confirm: a plain tap is what selected
// this row, and that press must never be enough to wipe the settings. A long press
// leaves without touching storage.
class SettingsResetMode final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    bool _resetDone = false;
};

extern SettingsResetMode settingsResetMode;
