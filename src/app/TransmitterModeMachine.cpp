#include "TransmitterModeMachine.h"
#include "app/DashboardMode.h"
#include "app/DebugMode.h"
#include "app/DriveModeSelector.h"
#include "app/FirmwareUpdateMode.h"
#include "app/LinkMode.h"
#include "app/RebootMode.h"
#include "app/SafetyMode.h"
#include "app/SettingsResetMode.h"
#include "app/TransmitterMenu.h"
#include "app/VersionMode.h"
#include "app/WifiPingMode.h"
#include "comm/DataTypes.h"
#include "config/ControlConfig.h"
#include "config/DebugConfig.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"
#include "drivers/debug/DebugLogger.h"
#include "comm/VehicleCommandSender.h"
#include "ui/calibration/CalibrationFlow.h"
#include <Arduino.h>

static TransmitterOperatingMode currentMode = TransmitterOperatingMode::Dashboard;

static int readJoystickX() {
    return applyAxisInvert(readInput(STEERING_X_PIN), JOY_INVERT_X, ADC_MAX_RAW);
}

static int readJoystickY() {
    return applyAxisInvert(readInput(THROTTLE_Y_PIN), JOY_INVERT_Y, ADC_MAX_RAW);
}

// Enter a mode from the menu, running its one-time entry hook.
static void beginMode(TransmitterOperatingMode mode) {
    currentMode = mode;
    switch (mode) {
        case TransmitterOperatingMode::Debug: debugMode.begin(); break;
        case TransmitterOperatingMode::Calibration: calibrationFlow.begin(); break;
        case TransmitterOperatingMode::WifiPing: wifiPingMode.begin(); break;
        case TransmitterOperatingMode::Safety: safetyMode.begin(); break;
        case TransmitterOperatingMode::LinkMode: linkMode.begin(); break;
        case TransmitterOperatingMode::DriveModeSelect: driveModeSelector.begin(); break;
        case TransmitterOperatingMode::SettingsReset: settingsResetMode.begin(); break;
        case TransmitterOperatingMode::FirmwareUpdate: firmwareUpdateMode.begin(); break;
        case TransmitterOperatingMode::Version: versionMode.begin(); break;
        case TransmitterOperatingMode::Reboot: rebootMode.begin(); break;
        default: break;  // Dashboard and ModeSelect are never chosen from the menu
    }
}

static void enterModeSelect(TransmitterOperatingMode from) {
    currentMode = TransmitterOperatingMode::ModeSelect;
    openTransmitterMenu(from);
}

static void updateModeSelect(int joystickY, NavigationGesture gesture) {
    const TransmitterMenuResult result = updateTransmitterMenu(joystickY, gesture);
    if (result == TransmitterMenuResult::ModeChosen) {
        beginMode(chosenTransmitterMode());
    } else if (result == TransmitterMenuResult::Closed) {
        currentMode = TransmitterOperatingMode::Dashboard;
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
            firmwareUpdateMode.update(readJoystickY(), gesture); return firmwareUpdateMode.wantsExit();
        case TransmitterOperatingMode::Version:
            versionMode.update(gesture); return versionMode.wantsExit();
        case TransmitterOperatingMode::DriveModeSelect:
            driveModeSelector.update(readJoystickY(), gesture); return driveModeSelector.wantsExit();
        case TransmitterOperatingMode::Reboot:
            rebootMode.update(gesture); return rebootMode.wantsExit();
        default:
            return false;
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
            sendVehicleCommand(data);
            if (calibrationFlow.wantsExit()) enterModeSelect(TransmitterOperatingMode::Calibration);
            return;
        }

        default:
            if (updateSettingScreen(currentMode, gesture)) enterModeSelect(currentMode);
            return;
    }
}

bool isCarFirmwareUpdateUnderway() {
    return currentMode == TransmitterOperatingMode::FirmwareUpdate && firmwareUpdateMode.isCarUpdateUnderway();
}
