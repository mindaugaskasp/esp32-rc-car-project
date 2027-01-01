#pragma once
#include "app/SettingScreen.h"

// Switches sleep after a while without use (app/IdleSleep.h) on or off. A tap switches it
// and saves at once.
class AutoSleepMode final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;
};

extern AutoSleepMode autoSleepMode;
