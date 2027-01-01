#include "TransmitterModeMachine.h"
#include "app/DashboardMode.h"
#include "app/DebugMode.h"
#include "app/FirmwareUpdateMode.h"
#include "app/ScreenCleanMode.h"
#include "app/TransmitterMenu.h"
#include "app/TransmitterModeScreens.h"
#include "app/persistence/SettingsStore.h"
#include "app/persistence/UsageLog.h"
#include "comm/DataTypes.h"
#include "config/DebugConfig.h"
#include "drivers/controls/StickInput.h"
#include "drivers/controls/StickSwipeLogic.h"
#include "drivers/debug/DebugLogger.h"
#include "comm/VehicleCommandSender.h"
#include <Arduino.h>

static TransmitterOperatingMode currentMode = TransmitterOperatingMode::Dashboard;
static StickSwipeState swipeState{};
static ThrottleGate throttleGate{true};

// For the modes in which the left stick drives the car.
static int readDrivingThrottle() {
    return applyThrottleGate(throttleGate, readThrottleStick(), buildJoystickRest(getActiveSettings()).throttle);
}

// Enter a mode from the menu, running its one-time entry hook. Dashboard and
// ModeSelect are never chosen from the menu.
static void beginMode(TransmitterOperatingMode mode) {
    currentMode = mode;
    swipeState = StickSwipeState{};
    throttleGate.isWaitingForRelease = true;
    SettingScreen* const screen = getSettingScreenFor(mode);
    const Calibration* const calibration = getCalibrationFor(mode);
    if (screen) {
        screen->begin();
    } else if (calibration) {
        calibrationFlow.begin(*calibration);
    } else if (mode == TransmitterOperatingMode::Debug) {
        debugMode.begin();
    }
}

static void enterDashboard() {
    currentMode = TransmitterOperatingMode::Dashboard;
    throttleGate.isWaitingForRelease = true;
    dashboardMode.show();
}

static void enterModeSelect(TransmitterOperatingMode from) {
    currentMode = TransmitterOperatingMode::ModeSelect;
    swipeState = StickSwipeState{};
    openTransmitterMenu(from);
}

// For the menu and the screens under it, where the right stick steers nothing.
static NavigationGesture detectGestureWithSwipes(NavigationGesture buttonGesture) {
    return detectGestureWithStickSwipes(swipeState, buttonGesture, readSteeringStick(), millis());
}

static void updateModeSelect(int joystickY, NavigationGesture buttonGesture) {
    const TransmitterMenuResult result = updateTransmitterMenu(joystickY, detectGestureWithSwipes(buttonGesture));
    if (result == TransmitterMenuResult::ModeChosen) {
        beginMode(getChosenTransmitterMode());
    } else if (result == TransmitterMenuResult::Closed) {
        enterDashboard();
    }
}

// Setting screens only know the long press as their way back, so a left swipe is
// handed to them as one. Safety Stop promises that the sticks do nothing, and a
// bumped stick must not end it.
static void updateSettingScreen(SettingScreen& screen, NavigationGesture buttonGesture) {
    const bool sticksAreIgnored = currentMode == TransmitterOperatingMode::Safety;
    const NavigationGesture gesture = sticksAreIgnored ? buttonGesture : detectGestureWithSwipes(buttonGesture);
    screen.update(readThrottleStick(), isBackGesture(gesture) ? NavigationGesture::LongPress : gesture);
    if (!screen.takeExitRequest()) return;
    if (currentMode == TransmitterOperatingMode::ScreenClean && screenCleanMode.isForSession()) {
        enterDashboard();
    } else {
        enterModeSelect(currentMode);
    }
}

// Stick Calibration measures the rest point, so nothing may depend on the stored one.
static void updateCalibration(NavigationGesture gesture) {
    const int throttle = currentMode == TransmitterOperatingMode::StickCalibration ? readThrottleStick() : readDrivingThrottle();
    sendVehicleCommand(calibrationFlow.update(readSteeringStick(), throttle, gesture));
    if (calibrationFlow.takeExitRequest()) enterModeSelect(currentMode);
}

void enterFirstTransmitterMode() {
    if (isScreenCleanedThisSession()) {
        enterDashboard();
        return;
    }
    currentMode = TransmitterOperatingMode::ScreenClean;
    screenCleanMode.beginForSession();
}

void updateTransmitterMode(NavigationGesture gesture) {
    // Diagnostic only (DEBUG_RAW_STICKS_EVERY_TICK): both axes every tick, ahead of
    // any mode's own reading, so a transient shows even in a mode that ignores one.
    if (DEBUG_RAW_STICKS_EVERY_TICK) debugLogger.logRawSticks(readSteeringStick(), readThrottleStick());

    switch (currentMode) {
        case TransmitterOperatingMode::Dashboard:
            if (dashboardMode.update(readSteeringStick(), readDrivingThrottle(), gesture)) {
                enterModeSelect(TransmitterOperatingMode::Dashboard);
            }
            return;

        case TransmitterOperatingMode::Debug:
            if (debugMode.update(readSteeringStick(), readDrivingThrottle(), gesture)) {
                enterModeSelect(TransmitterOperatingMode::Debug);
            }
            return;

        case TransmitterOperatingMode::ModeSelect:
            updateModeSelect(readThrottleStick(), gesture);
            return;

        default: {
            SettingScreen* const screen = getSettingScreenFor(currentMode);
            if (screen) updateSettingScreen(*screen, gesture);
            if (getCalibrationFor(currentMode)) updateCalibration(gesture);
            return;
        }
    }
}

bool isCarFirmwareUpdateUnderway() {
    return currentMode == TransmitterOperatingMode::FirmwareUpdate && firmwareUpdateMode.isCarUpdateUnderway();
}

bool mayRemoteSleep() {
    switch (currentMode) {
        case TransmitterOperatingMode::FirmwareUpdate:
        case TransmitterOperatingMode::Safety:
        case TransmitterOperatingMode::ScreenClean:
        case TransmitterOperatingMode::ThrottleTest:
            return false;
        default:
            return true;
    }
}

bool isCarBeingDriven() {
    return currentMode == TransmitterOperatingMode::Dashboard && dashboardMode.isDriving();
}
