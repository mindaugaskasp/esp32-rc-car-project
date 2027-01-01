#pragma once
#include "drivers/display/ScreenDriver.h"
#include "ui/HomeStateLogic.h"

struct DashboardData {
    HomeState state;
    bool hasCarBatteryReading; // false without a link or without a voltage sensor on the car
    float carBatteryVoltage;
    float remoteBatteryVoltage;
    int carBatteryPercent; // estimated from voltage, see BatteryLogic.h
    int remoteBatteryPercent;
    bool carBatteryLow; // latched by DashboardMode (see BatteryLogic.h hysteresis)
    bool remoteBatteryLow;
    const char* driveModeName;
    int throttleLimitPercent; // where the speedometer's needle stands, also on its way
    int carSignalStrengthDbm; // the remote's signal at the car; 0 = not yet known
    uint8_t wifiChannel; // shown in place of the signal while the car is not linked
    int latencyMs; // -1 = not yet measured
    int lossPercent; // -1 = not yet available
    int jitterMs; // -1 = not yet available
    bool debugMode;
};

class Screen {
public:
    void begin();
    // Call at the end of each loop tick, after the tick's command has been sent.
    void sendQueuedFrameIfDue();
    // The home screen: both batteries, the car's state in the middle, the link below.
    void showDashboard(const DashboardData& data);
};

extern Screen screen;
