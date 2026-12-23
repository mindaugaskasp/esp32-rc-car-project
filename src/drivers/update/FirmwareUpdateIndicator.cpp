#include "FirmwareUpdateIndicator.h"
#include "config/FirmwareUpdateConfig.h"
#include "config/LinkHealthConfig.h"
#include "drivers/debug/StatusLedDriver.h"

void indicateFirmwareUpdateState(FirmwareUpdateState state) {
    switch (state) {
        case FirmwareUpdateState::WaitingForUpload:
            blinkStatusLedOnChange(StatusColor::Blue, STATUS_BLINK_PERIOD_MS);
            break;
        case FirmwareUpdateState::ComputerJoined:
            blinkStatusLedOnChange(StatusColor::Cyan, STATUS_BLINK_PERIOD_MS);
            break;
        case FirmwareUpdateState::Receiving:
            blinkStatusLedOnChange(StatusColor::Cyan, FIRMWARE_UPDATE_RECEIVING_BLINK_PERIOD_MS);
            break;
        case FirmwareUpdateState::Failed:
            blinkStatusLedOnChange(StatusColor::Red, STATUS_BLINK_PERIOD_MS);
            break;
    }
    updateStatusLed();
}
