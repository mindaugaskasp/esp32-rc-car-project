#include "TransmitterModeMachine.h"
#include "app/DashboardMode.h"
#include "app/DebugMode.h"
#include "app/DriveModeSelector.h"
#include "app/FirmwareUpdateMode.h"
#include "app/LinkMode.h"
#include "app/SafetyMode.h"
#include "app/SettingsResetMode.h"
#include "app/WifiPingMode.h"
#include "comm/DataTypes.h"
#include "config/ControlConfig.h"
#include "config/DebugConfig.h"
#include "config/WifiConfig.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"
#include "drivers/controls/DebugModeSwitch.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/radio/EspNowDriver.h"
#include "ui/ModeSelectMenu.h"
#include "ui/Screen.h"
#include "ui/calibration/CalibrationFlow.h"
#include <Arduino.h>
#include <stdio.h>

enum class TransmitterOperatingMode : uint8_t {
    Dashboard, Debug, ModeSelect, Calibration, WifiPing,
    Safety, LinkMode, DriveModeSelect, SettingsReset, FirmwareUpdate, Reboot
};

// Seconds shown on the "Rebooting in N..." countdown before ESP.restart().
static constexpr int REBOOT_COUNTDOWN_SECONDS = 3;
static constexpr unsigned long MILLIS_PER_SECOND = 1000;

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
    {"Reboot", TransmitterOperatingMode::Reboot, false},
};
static constexpr int8_t MENU_COUNT = sizeof(MENU) / sizeof(MENU[0]);

// The menu is rebuilt each time it opens so debug-only rows (Debug Info) appear
// only while the physical DEBUG switch is on. These hold the currently visible
// subset; ModeSelectMenu retains a pointer to visibleNames, so it must outlive
// the menu — file-scope static satisfies that.
static const char* visibleNames[MENU_COUNT];
static TransmitterOperatingMode visibleModes[MENU_COUNT];
static int8_t visibleCount = 0;

static TransmitterOperatingMode currentMode = TransmitterOperatingMode::Dashboard;

static int readJoystickX() {
    return applyAxisInvert(readInput(STEERING_X_PIN), JOY_INVERT_X, ADC_MAX_RAW);
}

static int readJoystickY() {
    return applyAxisInvert(readInput(THROTTLE_Y_PIN), JOY_INVERT_Y, ADC_MAX_RAW);
}

static int8_t cursorForMode(TransmitterOperatingMode mode) {
    for (int8_t index = 0; index < visibleCount; index++) {
        if (visibleModes[index] == mode) return index;
    }
    return 0;
}

static void rebuildVisibleMenu() {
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

// Restart the ESP32 in place. The receiver's resync loop re-listens for our channel
// advertisement on link loss, so the car reconnects without a power cycle. delay()
// is fine here — this is a terminal action counting down to ESP.restart(), which
// never returns.
static void rebootAfterCountdown() {
    for (int secondsRemaining = REBOOT_COUNTDOWN_SECONDS; secondsRemaining >= 1; secondsRemaining--) {
        char message[24];
        snprintf(message, sizeof(message), "Rebooting in %d...", secondsRemaining);
        screen.showStartup(message);
        delay(MILLIS_PER_SECOND);
    }
    ESP.restart();
}

// Enter a mode from the menu, running its one-time entry hook.
static void beginMode(TransmitterOperatingMode mode) {
    currentMode = mode;
    switch (mode) {
        case TransmitterOperatingMode::Dashboard: dashboardMode.show(); break;
        case TransmitterOperatingMode::Debug: debugMode.begin(); break;
        case TransmitterOperatingMode::Calibration: calibrationFlow.begin(); break;
        case TransmitterOperatingMode::WifiPing: wifiPingMode.begin(); break;
        case TransmitterOperatingMode::Safety: safetyMode.begin(); break;
        case TransmitterOperatingMode::LinkMode: linkMode.begin(); break;
        case TransmitterOperatingMode::DriveModeSelect: driveModeSelector.begin(); break;
        case TransmitterOperatingMode::SettingsReset: settingsResetMode.begin(); break;
        case TransmitterOperatingMode::FirmwareUpdate: firmwareUpdateMode.begin(); break;
        case TransmitterOperatingMode::Reboot: rebootAfterCountdown(); break;
        default: break;  // ModeSelect is entered via enterModeSelect(), not here
    }
}

static void enterModeSelect(TransmitterOperatingMode from) {
    currentMode = TransmitterOperatingMode::ModeSelect;
    rebuildVisibleMenu();  // re-read the DEBUG switch so the Debug row shows only while it is on
    modeSelectMenu.setCursor(cursorForMode(from));
    modeSelectMenu.show();
}

static void updateModeSelect(int joystickY, NavigationGesture gesture) {
    const ModeSelectMenu::Result result = modeSelectMenu.update(joystickY, gesture);
    if (result == ModeSelectMenu::Result::Selected) {
        beginMode(visibleModes[modeSelectMenu.getCursor()]);
    } else if (result == ModeSelectMenu::Result::Exit) {
        currentMode = TransmitterOperatingMode::Dashboard;  // a long press exits home to the dashboard
        dashboardMode.show();
    }
}

// Every setting screen has the same shape — take the tick's gesture, then say
// whether it wants to leave — so they share one branch instead of five lines each.
// Returns true when the screen is done and the mode menu should reopen.
static bool updateSettingScreen(TransmitterOperatingMode mode, NavigationGesture gesture) {
    switch (mode) {
        case TransmitterOperatingMode::WifiPing:
            wifiPingMode.update(gesture); return wifiPingMode.wantsExit();
        case TransmitterOperatingMode::Safety:
            safetyMode.update(gesture); return safetyMode.wantsExit();
        case TransmitterOperatingMode::LinkMode:
            linkMode.update(gesture); return linkMode.wantsExit();
        case TransmitterOperatingMode::SettingsReset:
            settingsResetMode.update(gesture); return settingsResetMode.wantsExit();
        case TransmitterOperatingMode::FirmwareUpdate:
            firmwareUpdateMode.update(gesture); return firmwareUpdateMode.wantsExit();
        case TransmitterOperatingMode::DriveModeSelect:
            driveModeSelector.update(readJoystickY(), gesture); return driveModeSelector.wantsExit();
        default:
            return false;  // Reboot never resides; beginMode() restarts on selection
    }
}

void updateTransmitterMode(NavigationGesture gesture) {
    // Diagnostic only (DEBUG_RAW_STICKS_EVERY_TICK): both axes every tick, ahead of
    // any mode's own reading, so a transient shows even in a mode that ignores one.
    if (DEBUG_RAW_STICKS_EVERY_TICK) debugLogger.logRawSticks(readJoystickX(), readJoystickY());

    switch (currentMode) {
        case TransmitterOperatingMode::Dashboard:
            if (dashboardMode.update(readJoystickX(), readJoystickY(), gesture)) {
                enterModeSelect(TransmitterOperatingMode::Dashboard);
            }
            return;

        case TransmitterOperatingMode::Debug:
            if (debugMode.update(readJoystickX(), readJoystickY(), gesture)) {
                enterModeSelect(TransmitterOperatingMode::Debug);
            }
            return;

        case TransmitterOperatingMode::ModeSelect:
            updateModeSelect(readJoystickY(), gesture);
            return;

        case TransmitterOperatingMode::Calibration: {
            const VehicleData data = calibrationFlow.update(readJoystickX(), readJoystickY(), gesture);
            sendData(data, RECEIVER_MAC);
            if (calibrationFlow.wantsExit()) enterModeSelect(TransmitterOperatingMode::Calibration);
            return;
        }

        default:
            if (updateSettingScreen(currentMode, gesture)) enterModeSelect(currentMode);
            return;
    }
}
