#include "TransmitterMenu.h"
#include "drivers/controls/DebugModeSwitch.h"
#include "ui/ModeSelectMenu.h"

// Single source of truth for the mode menu: display label <-> mode. The menu rows,
// the menu cursor, and the selection dispatch all derive from this table, so
// adding or reordering a selectable mode is a one-line change here.
struct MenuEntry { const char* name; TransmitterOperatingMode mode; bool debugOnly; };
static constexpr MenuEntry MENU[] = {
    {"Dashboard", TransmitterOperatingMode::Dashboard, false},
    {"Drive Mode", TransmitterOperatingMode::DriveModeSelect, false},
    {"Safety Stop", TransmitterOperatingMode::Safety, false},
    {"Debug Info", TransmitterOperatingMode::Debug, true},
    {"Calibration", TransmitterOperatingMode::Calibration, false},
    {"WiFi Ping", TransmitterOperatingMode::WifiPing, false},
    {"Long Range", TransmitterOperatingMode::LinkMode, false},
    {"Reset Settings", TransmitterOperatingMode::SettingsReset, false},
    {"Firmware Update", TransmitterOperatingMode::FirmwareUpdate, false},
    {"Version", TransmitterOperatingMode::Version, false},
    {"Reboot", TransmitterOperatingMode::Reboot, false},
};
static constexpr int8_t MENU_COUNT = sizeof(MENU) / sizeof(MENU[0]);

// ModeSelectMenu retains a pointer to visibleNames, so it must outlive the menu —
// file-scope static satisfies that.
static const char* visibleNames[MENU_COUNT];
static TransmitterOperatingMode visibleModes[MENU_COUNT];
static int8_t visibleCount = 0;

void rebuildTransmitterMenu() {
    const bool debugActive = isDebugModeActive();
    visibleCount = 0;
    for (int8_t index = 0; index < MENU_COUNT; index++) {
        if (MENU[index].debugOnly && !debugActive) continue;
        visibleNames[visibleCount] = MENU[index].name;
        visibleModes[visibleCount] = MENU[index].mode;
        visibleCount++;
    }
    modeSelectMenu.setEntries(visibleNames, visibleCount);
}

int8_t transmitterMenuRowOf(TransmitterOperatingMode mode) {
    for (int8_t index = 0; index < visibleCount; index++) {
        if (visibleModes[index] == mode) return index;
    }
    return 0;
}

TransmitterOperatingMode transmitterModeAtMenuRow(int8_t row) {
    if (row < 0 || row >= visibleCount) return TransmitterOperatingMode::Dashboard;
    return visibleModes[row];
}
