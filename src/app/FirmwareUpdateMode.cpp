#include "FirmwareUpdateMode.h"
#include "comm/DataTypes.h"
#include "config/FirmwareUpdateConfig.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include "drivers/controls/NavigationInput.h"
#include "drivers/debug/StatusLedDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/update/FirmwareUpdateDriver.h"
#include "ui/FirmwareUpdateScreen.h"
#include <Arduino.h>

FirmwareUpdateMode firmwareUpdateMode;

static void showUploadProgress(uint8_t percentComplete) {
    firmwareUpdateScreen.showRemoteReceiving(percentComplete);
}

// delay() is safe: the control link has been shut down, so there is nothing left to
// keep responsive, and this loop only ever ends in a restart.
[[noreturn]] static void runRemoteFirmwareUpdateUntilRestart() {
    startFirmwareUpdateAccessPoint(FIRMWARE_UPDATE_REMOTE_ACCESS_POINT, showUploadProgress);
    blinkStatusLed(StatusColor::Blue, STATUS_BLINK_PERIOD_MS);
    firmwareUpdateScreen.showRemoteWaiting();

    FirmwareUpdateState shownState = FirmwareUpdateState::WaitingForUpload;
    while (true) {
        const FirmwareUpdateState state = serviceFirmwareUpdate();
        if (state == FirmwareUpdateState::Failed && shownState != state) {
            firmwareUpdateScreen.showRemoteFailed();
        }
        shownState = state;

        updateNavigationInput();
        if (currentNavigationGesture() == NavigationGesture::LongPress) ESP.restart();
        updateStatusLed();
        delay(FIRMWARE_UPDATE_SERVICE_INTERVAL_MS);
    }
}

void FirmwareUpdateMode::begin() {
    _carRequestActive = false;
    _wantsExit = false;
    firmwareUpdateScreen.showChoice();
}

void FirmwareUpdateMode::update(NavigationGesture gesture) {
    const unsigned long now = millis();
    if (gesture == NavigationGesture::LongPress) {
        _wantsExit = true;
        return;
    }
    if (gesture == NavigationGesture::DoubleTap) runRemoteFirmwareUpdateUntilRestart();
    if (gesture == NavigationGesture::Tap) {
        _carRequestActive = true;
        _carRequestStartedAtMs = now;
        firmwareUpdateScreen.showCarRequested();
    }
    if (!_carRequestActive) return;
    if (now - _carRequestStartedAtMs > FIRMWARE_UPDATE_REQUEST_BURST_MS) {
        _carRequestActive = false;
        return;
    }
    sendData(makeFirmwareUpdateRequest(static_cast<uint32_t>(now)), RECEIVER_MAC);
}

bool FirmwareUpdateMode::wantsExit() {
    const bool result = _wantsExit;
    _wantsExit = false;
    return result;
}
