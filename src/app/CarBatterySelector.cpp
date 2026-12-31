#include "CarBatterySelector.h"
#include "app/persistence/SettingsStore.h"
#include "ui/DriveTrainScreen.h"
#include <stdio.h>

CarBatterySelector carBatterySelector;

int CarBatterySelector::savedValue() const {
    return activeSettings().driveTrain.batteryCellCount;
}

int CarBatterySelector::steppedValue(int value, int direction) const {
    return stepCarBatteryCellCount(value, direction);
}

void CarBatterySelector::save(int value) {
    saveCarBatteryCellCount(value);
}

void CarBatterySelector::show(int chosenValue) const {
    char battery[14];
    snprintf(battery, sizeof(battery), "LiPo %dS", chosenValue);
    DriveTrain driveTrain = activeSettings().driveTrain;
    driveTrain.batteryCellCount = chosenValue;
    driveTrainScreen.show(DriveTrainChoice{"CAR BATTERY", battery, chosenValue == savedValue(), driveTrain,
                                           "Y:+/-1S Rtap:save R<:back"});
}
