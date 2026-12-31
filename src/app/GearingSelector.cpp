#include "GearingSelector.h"
#include "app/persistence/SettingsStore.h"
#include "ui/DriveTrainScreen.h"
#include <stdio.h>

GearingSelector gearingSelector;

int GearingSelector::savedValue() const {
    return activeSettings().driveTrain.pinionTeeth;
}

int GearingSelector::steppedValue(int value, int direction) const {
    return stepPinionTeeth(value, direction);
}

void GearingSelector::save(int value) {
    savePinionTeeth(value);
}

void GearingSelector::show(int chosenValue) const {
    char pinion[14];
    snprintf(pinion, sizeof(pinion), "Pinion %dT", chosenValue);
    DriveTrain driveTrain = activeSettings().driveTrain;
    driveTrain.pinionTeeth = chosenValue;
    driveTrainScreen.show(DriveTrainChoice{"GEARING", pinion, chosenValue == savedValue(), driveTrain,
                                           "Y:+/-1T Rtap:save R<:back"});
}
