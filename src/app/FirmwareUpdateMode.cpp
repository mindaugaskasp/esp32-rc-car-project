#include "FirmwareUpdateMode.h"
#include "comm/DataTypes.h"
#include "config/FirmwareUpdateConfig.h"
#include "drivers/controls/NavigationInput.h"
#include "comm/VehicleCommandSender.h"
#include "drivers/update/FirmwareUpdateDriver.h"
#include "drivers/update/FirmwareUpdateIndicator.h"
#include "drivers/watchdog/LoopWatchdog.h"
#include "ui/FirmwareUpdateScreen.h"
#include <Arduino.h>

FirmwareUpdateMode firmwareUpdateMode;

// Called for every block of about 1.4 kB. Sending a frame to the display takes longer
// than receiving a block, so the screen is redrawn only when the figure on it changes.
static void showUploadProgress(uint8_t percentComplete) {
    static int shownPercent = -1;
    feedLoopWatchdog();
    indicateFirmwareUpdateState(FirmwareUpdateState::Receiving);
    if (percentComplete == shownPercent) return;
    shownPercent = percentComplete;
    firmwareUpdateScreen.showRemoteReceiving(percentComplete);
}

static void showRemoteUpdateState(FirmwareUpdateState state) {
    if (state == FirmwareUpdateState::Failed) {
        firmwareUpdateScreen.showRemoteFailed();
        return;
    }
    firmwareUpdateScreen.showRemoteWaiting(state == FirmwareUpdateState::ComputerJoined);
}

// delay() is safe: the control link has been shut down, so there is nothing left to
// keep responsive, and this loop only ever ends in a restart.
[[noreturn]] static void runRemoteFirmwareUpdateUntilRestart() {
    startFirmwareUpdateAccessPoint(FIRMWARE_UPDATE_REMOTE_ACCESS_POINT, showUploadProgress);
    FirmwareUpdateState shownState = FirmwareUpdateState::WaitingForUpload;
    showRemoteUpdateState(shownState);
    while (true) {
        feedLoopWatchdog();
        const FirmwareUpdateState state = serviceFirmwareUpdate();
        if (state != shownState) showRemoteUpdateState(state);
        shownState = state;
        indicateFirmwareUpdateState(state);

        updateNavigationInput();
        if (currentNavigationGesture() == NavigationGesture::LongPress) ESP.restart();
        delay(FIRMWARE_UPDATE_SERVICE_INTERVAL_MS);
    }
}

void FirmwareUpdateMode::begin() {
    _remoteSelected = false;
    _cursorState = MenuCursorState{};
    _carUpdateRequested = false;
    _carRequestActive = false;
    _wantsExit = false;
    firmwareUpdateScreen.showChoice(_remoteSelected);
}

void FirmwareUpdateMode::moveSelection(int joystickY, unsigned long now) {
    const MenuCursorStep step = detectMenuCursorStep(_cursorState, joystickY, now);
    if (step == MenuCursorStep::None) return;
    const bool remoteSelected = step == MenuCursorStep::Next;
    if (remoteSelected == _remoteSelected) return;
    _remoteSelected = remoteSelected;
    firmwareUpdateScreen.showChoice(_remoteSelected);
}

void FirmwareUpdateMode::update(int joystickY, NavigationGesture gesture) {
    const unsigned long now = millis();
    if (gesture == NavigationGesture::LongPress) {
        _wantsExit = true;
        return;
    }
    if (_carUpdateRequested) {
        repeatCarRequest(now);
        return;
    }
    moveSelection(joystickY, now);
    if (gesture != NavigationGesture::DoubleTap) return;
    if (_remoteSelected) runRemoteFirmwareUpdateUntilRestart();
    _carUpdateRequested = true;
    _carRequestActive = true;
    _carRequestStartedAtMs = now;
    firmwareUpdateScreen.showCarRequested();
    repeatCarRequest(now);
}

void FirmwareUpdateMode::repeatCarRequest(unsigned long now) {
    if (!_carRequestActive) return;
    if (now - _carRequestStartedAtMs > FIRMWARE_UPDATE_REQUEST_BURST_MS) {
        _carRequestActive = false;
        return;
    }
    sendVehicleCommand(makeFirmwareUpdateRequest());
}

bool FirmwareUpdateMode::wantsExit() {
    const bool result = _wantsExit;
    _wantsExit = false;
    return result;
}
