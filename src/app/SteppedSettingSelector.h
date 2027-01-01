#pragma once
#include "app/SettingScreen.h"
#include "drivers/controls/HeldAxisRepeatLogic.h"

// A setting screen for one whole number. The left stick's Y axis steps it, a tap saves
// it and a long press leaves with the saved value unchanged. It transmits nothing; the
// loop's heartbeat keeps the car at neutral meanwhile.
class SteppedSettingSelector : public SettingScreen {
public:
    void begin() final;
    void update(int joystickY, NavigationGesture gesture) final;

protected:
    ~SteppedSettingSelector() = default;

private:
    virtual int getSavedValue() const = 0;
    virtual int getSteppedValue(int value, int direction) const = 0;
    virtual void save(int value) = 0;
    virtual void show(int chosenValue) const = 0;

    int _chosenValue = 0;
    HeldAxisRepeatState _stepState{};
};
