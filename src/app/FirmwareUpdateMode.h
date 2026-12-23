#pragma once
#include <stdint.h>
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

    // True once the car has gone quiet in answer to the request, until the screen is
    // left. The caller stops transmitting for that time, so the upload has the air to
    // itself whichever channel this remote was on.
    bool isCarUpdateUnderway() const { return _carUpdateStage == CarUpdateStage::Underway; }

private:
    void moveSelection(int joystickY, unsigned long now);
    void requestCarUpdate(unsigned long now);
    void advanceCarRequest(unsigned long now);

    enum class CarUpdateStage : uint8_t { NotRequested, Requesting, Underway, Unanswered };

    bool _remoteSelected = false;
    MenuCursorState _cursorState{};
    CarUpdateStage _carUpdateStage = CarUpdateStage::NotRequested;
    bool _carWasLinkedAtRequest = false;
    unsigned long _carRequestStartedAtMs = 0;
    bool _wantsExit = false;
};

extern FirmwareUpdateMode firmwareUpdateMode;
