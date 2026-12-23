#pragma once

#include "drivers/display/ScreenDriver.h"

struct DashboardData {
    float carBatteryVoltage;
    float remoteBatteryVoltage;
    bool carBatteryLow; // latched by DashboardMode (see BatteryLogic.h hysteresis)
    bool remoteBatteryLow;
    const char* driveModeName;
    int carSignalStrengthDbm; // the remote's signal at the car; 0 = not yet known
    bool carArmed; // false while the car holds the ESC at neutral awaiting a centred throttle
    int latencyMs; // -1 = not yet measured
    int lossPercent; // -1 = not yet available
    int jitterMs; // -1 = not yet available
    bool debugMode; // true while the physical DEBUG switch is on — dashboard shows a DEBUG MODE badge
};

class Screen {
public:
    void begin();
    // Sends immediately: every caller is about to block.
    void showStartup(const char* message);
    // Call at the end of each loop tick, after the tick's command has been sent.
    void sendQueuedFrameIfDue();
    void showConnectionEstablished();
    void showDashboard(const DashboardData& data);
};

extern Screen screen;
