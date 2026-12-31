#include "TransmitterModeMachine.h"
#include "app/CarBatterySelector.h"
#include "app/DashboardMode.h"
#include "app/DebugMode.h"
#include "app/DriveModeSelector.h"
#include "app/FirmwareUpdateMode.h"
#include "app/GearingSelector.h"
#include "app/LinkMode.h"
#include "app/RebootMode.h"
#include "app/SafetyMode.h"
#include "app/SettingScreen.h"
#include "app/SettingsResetMode.h"
#include "app/TransmitterMenu.h"
#include "app/VersionMode.h"
#include "app/WifiPingMode.h"
#include "comm/DataTypes.h"
#include "config/ControlConfig.h"
#include "config/DebugConfig.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"
#include "drivers/controls/StickSwipeLogic.h"
#include "drivers/debug/DebugLogger.h"
#include "comm/VehicleCommandSender.h"
#include "ui/calibration/CalibrationFlow.h"
#include <Arduino.h>

static TransmitterOperatingMode currentMode = TransmitterOperatingMode::Dashboard;
static StickSwipeState swipeState{};

static int readJoystickX() {
    return applyAxisInvert(readInput(STEERING_X_PIN), JOY_INVERT_X, ADC_MAX_RAW);
}

static int readJoystickY() {
    return applyAxisInvert(readInput(THROTTLE_Y_PIN), JOY_INVERT_Y, ADC_MAX_RAW);
}

static SettingScreen* settingScreenFor(TransmitterOperatingMode mode) {
    switch (mode) {
        case TransmitterOperatingMode::WifiPing: return &wifiPingMode;
        case TransmitterOperatingMode::Safety: return &safetyMode;
        case TransmitterOperatingMode::LinkMode: return &linkMode;
        case TransmitterOperatingMode::DriveModeSelect: return &driveModeSelector;
        case TransmitterOperatingMode::Gearing: return &gearingSelector;
        case TransmitterOperatingMode::CarBattery: return &carBatterySelector;
        case TransmitterOperatingMode::SettingsReset: return &settingsResetMode;
        case TransmitterOperatingMode::FirmwareUpdate: return &firmwareUpdateMode;
        case TransmitterOperatingMode::Version: return &versionMode;
        case TransmitterOperatingMode::Reboot: return &rebootMode;
        default: return nullptr;
    }
}

// Enter a mode from the menu, running its one-time entry hook. Dashboard and
// ModeSelect are never chosen from the menu.
static void beginMode(TransmitterOperatingMode mode) {
    currentMode = mode;
    swipeState = StickSwipeState{};
    SettingScreen* const screen = settingScreenFor(mode);
    if (screen) {
        screen->begin();
    } else if (mode == TransmitterOperatingMode::Debug) {
        debugMode.begin();
    } else if (mode == TransmitterOperatingMode::Calibration) {
        calibrationFlow.begin();
    } else if (mode == TransmitterOperatingMode::ThrottleFeel) {
        calibrationFlow.beginThrottleFeel();
    }
}

static void enterModeSelect(TransmitterOperatingMode from) {
    currentMode = TransmitterOperatingMode::ModeSelect;
    swipeState = StickSwipeState{};
    openTransmitterMenu(from);
}

// For the menu and the screens under it, where the right stick steers nothing.
static NavigationGesture gestureWithSwipes(NavigationGesture buttonGesture) {
    return gestureWithStickSwipes(swipeState, buttonGesture, readJoystickX(), millis());
}

static void updateModeSelect(int joystickY, NavigationGesture buttonGesture) {
    const TransmitterMenuResult result = updateTransmitterMenu(joystickY, gestureWithSwipes(buttonGesture));
    if (result == TransmitterMenuResult::ModeChosen) {
        beginMode(chosenTransmitterMode());
    } else if (result == TransmitterMenuResult::Closed) {
        currentMode = TransmitterOperatingMode::Dashboard;
        dashboardMode.show();
    }
}

// Setting screens only know the long press as their way back, so a left swipe is
// handed to them as one. Safety Stop promises that the sticks do nothing, and a
// bumped stick must not end it.
static void updateSettingScreen(SettingScreen& screen, NavigationGesture buttonGesture) {
    const bool sticksAreIgnored = currentMode == TransmitterOperatingMode::Safety;
    const NavigationGesture gesture = sticksAreIgnored ? buttonGesture : gestureWithSwipes(buttonGesture);
    screen.update(readJoystickY(), isBackGesture(gesture) ? NavigationGesture::LongPress : gesture);
    if (screen.wantsExit()) enterModeSelect(currentMode);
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

        case TransmitterOperatingMode::Calibration:
        case TransmitterOperatingMode::ThrottleFeel: {
            const VehicleData data = calibrationFlow.update(readJoystickX(), readJoystickY(), gesture);
            sendVehicleCommand(data);
            if (calibrationFlow.wantsExit()) enterModeSelect(currentMode);
            return;
        }

        default: {
            SettingScreen* const screen = settingScreenFor(currentMode);
            if (screen) updateSettingScreen(*screen, gesture);
            return;
        }
    }
}

bool isCarFirmwareUpdateUnderway() {
    return currentMode == TransmitterOperatingMode::FirmwareUpdate && firmwareUpdateMode.isCarUpdateUnderway();
}
