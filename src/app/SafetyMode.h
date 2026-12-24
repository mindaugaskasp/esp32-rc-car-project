#pragma once
#include <stdint.h>
#include "app/SettingScreen.h"

// Emergency-stop mode. While active it continuously transmits a safe-neutral
// command so the receiver holds the ESC at neutral, overriding any creep from a
// slightly-off stick rest point or a stuck/malfunctioning input. The joystick is
// ignored — this mode never drives the car.
class SafetyMode final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    static constexpr unsigned long SEND_INTERVAL_MS = 20; // ~50Hz neutral hold
    unsigned long _lastSendTime = 0;
};

extern SafetyMode safetyMode;
