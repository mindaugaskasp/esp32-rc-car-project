#pragma once

#include "comm/DataTypes.h"
#include "drivers/controls/HeldAxisRepeatLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"

// Holds the throttle at a chosen level so the wheels can be watched hands-free.
// Y steps the level and keeps stepping while held, a tap stops the wheels, and
// CalibrationFlow's long press exits with a neutral command.
class ThrottleTestScreen {
public:
    void begin();
    VehicleData update(int rawY, NavigationGesture gesture);

private:
    int _levelPercent = 0;
    HeldAxisRepeatState _stepState{};

    int getLevelCommand() const;
    void show() const;
};
