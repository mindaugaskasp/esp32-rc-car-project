#pragma once
#include "comm/DataTypes.h"

class DebugScreen {
public:
    // pageTag is a short "index/total" indicator (e.g. "1/2") drawn in the header.
    void showJoystickData(int joystickX, int joystickY, const char* pageTag);
    // The remote's own view of the downlink goes beside what the car reports.
    void showTelemetry(const TelemetryData& telemetry, int remoteSignalStrengthDbm,
                       uint32_t lostReportCount, const char* pageTag);
    void showPacketTrace(bool enabled, const char* pageTag);
};

extern DebugScreen debugScreen;
