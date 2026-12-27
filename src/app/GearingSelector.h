#pragma once
#include "app/SettingScreen.h"
#include "drivers/controls/HeldAxisRepeatLogic.h"

// Gearing setting screen mode: tells the remote which pinion is on the motor, so the
// limited drive modes keep their road speed after a pinion change. The left stick's Y
// axis steps the tooth count, a tap saves it and a long press leaves with the saved
// pinion unchanged. It transmits nothing; the loop's heartbeat keeps the car at
// neutral meanwhile.
class GearingSelector final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    void show();

    int _pinionTeeth = 0;
    HeldAxisRepeatState _stepState{};
};

extern GearingSelector gearingSelector;
