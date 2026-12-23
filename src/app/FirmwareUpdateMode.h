#pragma once
#include "drivers/controls/NavigationGestureLogic.h"

// Wireless firmware update, started from the remote. A tap asks the car to open its
// update access point; a double tap turns the remote itself into one, which shuts
// its control link down and can only end in a restart. Mirrors SafetyMode's
// begin()/update()/wantsExit().
class FirmwareUpdateMode {
public:
    void begin();
    void update(NavigationGesture gesture);
    bool wantsExit();

private:
    bool _carRequestActive = false;
    unsigned long _carRequestStartedAtMs = 0;
    bool _wantsExit = false;
};

extern FirmwareUpdateMode firmwareUpdateMode;
