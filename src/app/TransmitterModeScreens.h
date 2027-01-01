#pragma once

#include "app/SettingScreen.h"
#include "app/TransmitterMenu.h"
#include "ui/calibration/CalibrationFlow.h"

// Which screen or calibration a mode runs, or null for a mode that runs none.
SettingScreen* getSettingScreenFor(TransmitterOperatingMode mode);
const Calibration* getCalibrationFor(TransmitterOperatingMode mode);
