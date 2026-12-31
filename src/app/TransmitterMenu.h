#pragma once
#include <stdint.h>
#include "drivers/controls/NavigationGestureLogic.h"

enum class TransmitterOperatingMode : uint8_t {
    Dashboard, Debug, ModeSelect, Calibration, WifiPing,
    Safety, LinkMode, DriveModeSelect, SettingsReset, FirmwareUpdate, Version, Reboot,
    ThrottleFeel, Gearing, CarBattery
};

// The mode menu: a top page and the Motor, Radio and System pages under it. Rows show their
// current value, and rows that act on the car cannot be selected until it is linked.

// Opens the page that lists `from` with the cursor on it, so backing out of a mode
// returns to where it was chosen; the top page for a mode that is not listed.
void openTransmitterMenu(TransmitterOperatingMode from);

enum class TransmitterMenuResult : uint8_t { StillOpen, ModeChosen, Closed };

// Call every tick the menu is open, with stick swipes included in the gesture. On ModeChosen, chosenTransmitterMode() is the
// mode to enter; on Closed the user backed out of the top page.
TransmitterMenuResult updateTransmitterMenu(int joystickY, NavigationGesture gesture);
TransmitterOperatingMode chosenTransmitterMode();
