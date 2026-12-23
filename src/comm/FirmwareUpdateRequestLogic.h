#pragma once
#include "comm/ArmingLogic.h"
#include "comm/DataTypes.h"

// The car leaves the control link for update mode only on a request that also holds
// the throttle at neutral, so no frame can both drive the car and take it offline.
inline bool isFirmwareUpdateRequest(const VehicleData& command) {
    return command.request == static_cast<uint8_t>(CommandRequest::EnterFirmwareUpdate)
        && isNeutralThrottleCommand(command.escSpeed);
}
