#pragma once
#include "config/ControlConfig.h"

// What turns the wheels: the motor's pinion and the car's battery. The driver names
// both on the remote, so the limited drive modes keep their road speed after a change
// of either (see getThrottleCapForDriveMode in DriveModeLogic.h).
struct DriveTrain {
    int pinionTeeth;
    int batteryCellCount;
};

// What the drive mode caps in config/DriveModeConfig.h were tuned on.
inline DriveTrain buildReferenceDriveTrain() {
    return DriveTrain{DRIVE_MODE_REFERENCE_PINION_TEETH, DRIVE_MODE_REFERENCE_CELL_COUNT};
}

inline int clampPinionTeeth(int pinionTeeth) {
    if (pinionTeeth < PINION_TEETH_MIN) return PINION_TEETH_MIN;
    if (pinionTeeth > PINION_TEETH_MAX) return PINION_TEETH_MAX;
    return pinionTeeth;
}

inline int clampCarBatteryCellCount(int cellCount) {
    if (cellCount < BATTERY_CAR_CELL_COUNT_MIN) return BATTERY_CAR_CELL_COUNT_MIN;
    if (cellCount > BATTERY_CAR_CELL_COUNT_MAX) return BATTERY_CAR_CELL_COUNT_MAX;
    return cellCount;
}

inline int stepPinionTeeth(int pinionTeeth, int direction) {
    return clampPinionTeeth(pinionTeeth + direction);
}

inline int stepCarBatteryCellCount(int cellCount, int direction) {
    return clampCarBatteryCellCount(cellCount + direction);
}

inline DriveTrain buildSanitizedDriveTrain(const DriveTrain& driveTrain) {
    return DriveTrain{clampPinionTeeth(driveTrain.pinionTeeth), clampCarBatteryCellCount(driveTrain.batteryCellCount)};
}

// The wheels turn in proportion to both the pinion's teeth and the battery's voltage.
inline int computeThrottleForSameRoadSpeed(int throttleOnReference, const DriveTrain& driveTrain) {
    const DriveTrain reference = buildReferenceDriveTrain();
    const DriveTrain fitted = buildSanitizedDriveTrain(driveTrain);
    return throttleOnReference * reference.pinionTeeth * reference.batteryCellCount
        / (fitted.pinionTeeth * fitted.batteryCellCount);
}
