#pragma once
#include "app/SettingScreen.h"
#include "drivers/controls/MenuCursorLogic.h"

// Lists every stored setting with the value in force. It changes nothing.
class ConfigsMode final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    void show() const;

    int8_t _firstField = 0;
    MenuCursorState _cursorState{};
};

extern ConfigsMode configsMode;
