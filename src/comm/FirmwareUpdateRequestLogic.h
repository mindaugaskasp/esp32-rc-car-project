#pragma once
#include "comm/ArmingLogic.h"
#include "comm/DataTypes.h"
#include "config/FirmwareUpdateConfig.h"

// The remote repeats the request for its whole burst, so the hold can only be met by
// a remote that means it — never by one stray or forged frame.
static_assert(FIRMWARE_UPDATE_REQUEST_BURST_MS >= 2 * FIRMWARE_UPDATE_REQUEST_HOLD_MS,
              "the request burst must outlast the hold the car demands, with margin for lost frames");

// The car leaves the control link for update mode only on a request that also holds
// the throttle at neutral, so no frame can both drive the car and take it offline.
inline bool isFirmwareUpdateRequest(const VehicleData& command) {
    return command.request == static_cast<uint8_t>(CommandRequest::EnterFirmwareUpdate)
        && isNeutralThrottleCommand(command.escSpeed);
}

struct FirmwareUpdateRequestRun {
    bool isRunning;
    unsigned long startedAtMs;
};

// Feed every command in arrival order. True once requests have arrived without an
// ordinary command between them for FIRMWARE_UPDATE_REQUEST_HOLD_MS.
inline bool isFirmwareUpdateRequestHeld(FirmwareUpdateRequestRun& run, const VehicleData& command,
                                        unsigned long nowMs) {
    if (!isFirmwareUpdateRequest(command)) {
        run.isRunning = false;
        return false;
    }
    if (!run.isRunning) {
        run.isRunning = true;
        run.startedAtMs = nowMs;
    }
    return nowMs - run.startedAtMs >= FIRMWARE_UPDATE_REQUEST_HOLD_MS;
}
