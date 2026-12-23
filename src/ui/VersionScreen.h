#pragma once
#include "comm/FirmwareVersionLogic.h"
#include <stdint.h>

enum class CarVersionStatus : uint8_t { NotHeard, OtherProtocol, Known };

// Which release each board runs. The car's comes from its telemetry, so it is only
// known once the car has been heard since the remote started.
class VersionScreen {
public:
    void show(const FirmwareVersion& remoteVersion, CarVersionStatus carStatus, const FirmwareVersion& carVersion);
};

extern VersionScreen versionScreen;
