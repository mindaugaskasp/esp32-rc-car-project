#include "SettingsResetMode.h"
#include "app/persistence/SettingsStore.h"
#include "ui/SettingsResetScreen.h"

SettingsResetMode settingsResetMode;

void SettingsResetMode::begin() {
    _resetDone = false;
    _wantsExit = false;
    settingsResetScreen.showConfirm();
}

void SettingsResetMode::update(NavigationGesture gesture) {
    if (gesture == NavigationGesture::LongPress) {
        _wantsExit = true;
        return;
    }
    if (gesture != NavigationGesture::DoubleTap || _resetDone) return;

    resetSettingsToDefaults();
    _resetDone = true;
    settingsResetScreen.showDone();
}

bool SettingsResetMode::wantsExit() {
    bool result = _wantsExit;
    _wantsExit = false;
    return result;
}
