#pragma once
#include "drivers/controls/DriveTrainLogic.h"

struct DriveTrainChoice {
    const char* title;
    const char* text;
    bool isSaved;
    DriveTrain driveTrain;
    const char* footer;
};

// The setting screens for what drives the wheels: the part being chosen, whether it is
// the saved one, and what it does to the slowest drive mode's cap.
class DriveTrainScreen {
public:
    void show(const DriveTrainChoice& choice);
};

extern DriveTrainScreen driveTrainScreen;
