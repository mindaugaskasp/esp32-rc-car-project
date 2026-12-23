#pragma once
#include <stdint.h>

enum class TransmitterOperatingMode : uint8_t {
    Dashboard, Debug, ModeSelect, Calibration, WifiPing,
    Safety, LinkMode, DriveModeSelect, SettingsReset, FirmwareUpdate, Version, Reboot
};

// The mode menu's rows: which modes are listed, in what order, and under what name.
// Rebuilt each time the menu opens, so debug-only rows appear only while the DEBUG
// switch is on.
void rebuildTransmitterMenu();

// Row of a mode in the menu as last rebuilt; the first row when it is not listed.
int8_t transmitterMenuRowOf(TransmitterOperatingMode mode);

TransmitterOperatingMode transmitterModeAtMenuRow(int8_t row);
