#pragma once
#include "drivers/controls/MenuCursorLogic.h"
#include "app/SettingScreen.h"

// Drive Mode selection mode: picks the speed limit the transmitter shapes every
// throttle command with. The left stick's Y axis moves the cursor, a tap puts the
// highlighted mode in force, and a long press leaves with the mode unchanged. The
// selection stays on the screen after a tap so the moved marker confirms it took.
//
// The mode itself lives in the settings store, which persists it and is what
// JoystickSender reads; this class owns nothing but the cursor. A tap writes it, so
// the choice survives a power cycle. It transmits nothing — the Y axis is driving
// the cursor here, and the loop's heartbeat keeps the car at neutral meanwhile.
class DriveModeSelector final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    void show() const;

    int8_t _cursor = 0;
    MenuCursorState _cursorState{};
};

extern DriveModeSelector driveModeSelector;
