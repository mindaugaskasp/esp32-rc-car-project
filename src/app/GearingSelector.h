#pragma once
#include "app/SteppedSettingSelector.h"

// Tells the remote which pinion is on the motor, so the limited drive modes keep their
// road speed after a pinion change.
class GearingSelector final : public SteppedSettingSelector {
    int getSavedValue() const override;
    int getSteppedValue(int value, int direction) const override;
    void save(int value) override;
    void show(int chosenValue) const override;
};

extern GearingSelector gearingSelector;
