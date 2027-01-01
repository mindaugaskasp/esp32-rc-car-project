#include "GearingSelector.h"
#include "app/persistence/SettingsStore.h"
#include "ui/DriveTrainScreen.h"
#include <stdio.h>

GearingSelector gearingSelector;

int GearingSelector::getSavedValue() const {
    return getActiveSettings().driveTrain.pinionTeeth;
}

int GearingSelector::getSteppedValue(int value, int direction) const {
    return stepPinionTeeth(value, direction);
}

void GearingSelector::save(int value) {
    savePinionTeeth(value);
}

void GearingSelector::show(int chosenValue) const {
    char pinion[14];
    snprintf(pinion, sizeof(pinion), "Pinion %dT", chosenValue);
    DriveTrain driveTrain = getActiveSettings().driveTrain;
    driveTrain.pinionTeeth = chosenValue;
    driveTrainScreen.show(DriveTrainChoice{"GEARING", pinion, chosenValue == getSavedValue(), driveTrain,
                                           "Y:+/-1T Rtap:save R<:back"});
}
