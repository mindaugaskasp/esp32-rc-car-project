#pragma once
#include "drivers/controls/MenuCursorLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"

// Wireless firmware update, started from the remote. The left stick's Y axis moves
// between the car and the remote, as in every other list; a double tap puts the
// chosen board into update mode. Neither can be undone from here — the car drops its
// control link, the remote restarts — so, like Reset Settings, it takes the double
// tap: a plain tap is what opened the screen. Mirrors DriveModeSelector's
// begin()/update()/wantsExit().
class FirmwareUpdateMode {
public:
    void begin();
    void update(int joystickY, NavigationGesture gesture);
    bool wantsExit();

    // True from the end of the request burst until the screen is left. The car's
    // access point may share a channel with this remote, so the caller stops
    // transmitting for that time and the upload has the channel to itself.
    bool isCarUpdateUnderway() const { return _carUpdateRequested && !_carRequestActive; }

private:
    void moveSelection(int joystickY, unsigned long now);
    void repeatCarRequest(unsigned long now);

    bool _remoteSelected = false;
    MenuCursorState _cursorState{};
    bool _carUpdateRequested = false;
    bool _carRequestActive = false;
    unsigned long _carRequestStartedAtMs = 0;
    bool _wantsExit = false;
};

extern FirmwareUpdateMode firmwareUpdateMode;
