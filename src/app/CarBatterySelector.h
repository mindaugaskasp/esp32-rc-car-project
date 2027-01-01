#pragma once
#include "app/SteppedSettingSelector.h"

// Tells the remote how many cells the car's battery has, for its charge percentage, its
// low-voltage warning and the road speed of the limited drive modes.
class CarBatterySelector final : public SteppedSettingSelector {
    int getSavedValue() const override;
    int getSteppedValue(int value, int direction) const override;
    void save(int value) override;
    void show(int chosenValue) const override;
};

extern CarBatterySelector carBatterySelector;
