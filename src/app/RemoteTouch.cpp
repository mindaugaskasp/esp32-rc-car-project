#include "RemoteTouch.h"
#include "drivers/controls/NavigationInput.h"
#include "drivers/controls/StickInput.h"

bool isRemoteTouched(const JoystickRest& rest) {
    return !isJoystickAtRest(readSteeringStick(), readThrottleStick(), rest)
        || isNavigationButtonPressed() || isDriveModeButtonPressed();
}
