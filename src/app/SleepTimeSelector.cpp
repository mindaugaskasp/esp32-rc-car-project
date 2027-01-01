#include "SleepTimeSelector.h"
#include "app/persistence/SettingsStore.h"
#include "ui/AutoSleepScreen.h"

SleepTimeSelector sleepTimeSelector;

int SleepTimeSelector::getSavedValue() const {
    return getActiveSettings().autoSleep.idleSeconds;
}

int SleepTimeSelector::getSteppedValue(int value, int direction) const {
    return stepSleepIdleSeconds(value, direction);
}

void SleepTimeSelector::save(int value) {
    saveSleepIdleSeconds(value);
}

void SleepTimeSelector::show(int chosenValue) const {
    autoSleepScreen.showTime(chosenValue, chosenValue == getSavedValue(), getActiveSettings().autoSleep.isOn);
}
