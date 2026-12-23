#pragma once
#include "drivers/controls/NavigationGestureLogic.h"

// Wireless firmware update, started from the remote. A tap switches between the car
// and the remote; a double tap puts the chosen board into update mode. Neither can
// be undone from here — the car drops its control link, the remote restarts — so,
// like Reset Settings, it takes the double tap: a plain tap is what opened the screen. Mirrors SafetyMode's
// begin()/update()/wantsExit().
class FirmwareUpdateMode {
public:
    void begin();
    void update(NavigationGesture gesture);
    bool wantsExit();

private:
    bool _remoteSelected = false;
    bool _carRequestActive = false;
    unsigned long _carRequestStartedAtMs = 0;
    bool _wantsExit = false;
};

extern FirmwareUpdateMode firmwareUpdateMode;
