#include "SettingsResetMode.h"
#include "app/persistence/SettingsStore.h"
#include "ui/SettingsResetScreen.h"

SettingsResetMode settingsResetMode;

void SettingsResetMode::begin() {
    _resetDone = false;
    settingsResetScreen.showConfirm();
}

void SettingsResetMode::update(int, NavigationGesture gesture) {
    if (gesture == NavigationGesture::LongPress) {
        requestExit();
        return;
    }
    if (gesture != NavigationGesture::DoubleTap || _resetDone) return;

    resetSettingsToDefaults();
    _resetDone = true;
    settingsResetScreen.showDone();
}
