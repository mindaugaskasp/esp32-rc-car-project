#pragma once

#include "drivers/controls/NavigationGestureLogic.h"
#include "drivers/controls/RuntimeSettingsLogic.h"

// Puts a remote that nobody has touched for a while to sleep, as Auto Sleep and Sleep
// After in the System menu are set. The car then hears nothing, so its own failsafe holds
// the motor at neutral. Moving or clicking a stick restarts the remote, which rejoins
// the car as after Reboot.
//
// Call once per loop tick, after the active mode. Does not return once the remote sleeps.
//
// maySleep: false while the active mode needs the remote awake, which counts as use.
void updateIdleSleep(NavigationGesture gesture, bool maySleep, const RuntimeSettings& settings);
