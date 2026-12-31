#pragma once
#include <stdint.h>
#include "drivers/controls/DriveModeLogic.h"

// Drive Mode setting screen: lists every mode with the share of full throttle it
// allows on the fitted pinion, marks the one in force and highlights the row the cursor is on. All three
// modes fit on the panel at once, so nothing scrolls. Redrawn by DriveModeSelector
// whenever the cursor or the selection moves, so it is passed both rather than
// reading either itself.
class DriveModeScreen {
public:
    void show(DriveMode activeMode, int8_t cursorIndex, const DriveTrain& driveTrain);
};

extern DriveModeScreen driveModeScreen;
