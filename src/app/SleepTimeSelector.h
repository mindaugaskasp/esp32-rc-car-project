#pragma once
#include "app/SteppedSettingSelector.h"

// Sets how long the remote waits without use before it goes to sleep.
class SleepTimeSelector final : public SteppedSettingSelector {
    int getSavedValue() const override;
    int getSteppedValue(int value, int direction) const override;
    void save(int value) override;
    void show(int chosenValue) const override;
};

extern SleepTimeSelector sleepTimeSelector;
