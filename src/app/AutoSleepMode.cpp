#include "AutoSleepMode.h"
#include "app/persistence/SettingsStore.h"
#include "ui/AutoSleepScreen.h"

AutoSleepMode autoSleepMode;

void AutoSleepMode::begin() {
    autoSleepScreen.showSwitch(getActiveSettings().autoSleep);
}

void AutoSleepMode::update(int, NavigationGesture gesture) {
    if (gesture == NavigationGesture::LongPress) requestExit();
    if (gesture != NavigationGesture::Tap) return;
    saveAutoSleep(!getActiveSettings().autoSleep.isOn);
    autoSleepScreen.showSwitch(getActiveSettings().autoSleep);
}
