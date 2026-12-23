#include "CarFirmwareUpdate.h"
#include "config/CommandProtocolConfig.h"
#include "config/FirmwareUpdateConfig.h"
#include "config/WatchdogConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/esc/EscDriver.h"
#include "drivers/servo/ServoDriver.h"
#include "drivers/update/FirmwareUpdateDriver.h"
#include "drivers/update/FirmwareUpdateIndicator.h"
#include "drivers/watchdog/LoopWatchdog.h"
#include <Arduino.h>

// An upload blocks serviceFirmwareUpdate() for longer than the watchdog allows.
static void keepAliveDuringUpload(uint8_t /*percentComplete*/) {
    feedLoopWatchdog();
    indicateFirmwareUpdateState(FirmwareUpdateState::Receiving);
}

void runCarFirmwareUpdateUntilRestart() {
    setEscNeutral();
    setSteeringCommand(COMMAND_CENTER);
    setLoopWatchdogTimeout(FIRMWARE_UPDATE_WATCHDOG_SECONDS);
    startFirmwareUpdateAccessPoint(FIRMWARE_UPDATE_CAR_ACCESS_POINT, keepAliveDuringUpload);

    // The wait restarts whenever something happens (a computer joins, an upload
    // fails), so a failed upload can be retried but never strands the car here.
    unsigned long idleSinceMs = millis();
    FirmwareUpdateState previousState = FirmwareUpdateState::WaitingForUpload;
    while (true) {
        feedLoopWatchdog();
        const FirmwareUpdateState state = serviceFirmwareUpdate();
        indicateFirmwareUpdateState(state);
        if (state != previousState) idleSinceMs = millis();
        previousState = state;
        if (millis() - idleSinceMs > FIRMWARE_UPDATE_IDLE_TIMEOUT_MS) {
            debugLogger.log("[UPDATE] No upload completed; restarting into the current firmware");
            ESP.restart();
        }
        // delay() is safe: the control link is shut down, both actuators are held at
        // neutral, and this loop only ever ends in a restart.
        delay(FIRMWARE_UPDATE_SERVICE_INTERVAL_MS);
    }
}
