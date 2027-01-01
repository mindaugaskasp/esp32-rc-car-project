#pragma once
#include "drivers/controls/NavigationGestureLogic.h"

// A screen opened from the menu that takes each tick's input and eventually asks to
// go back to the menu. The mode machine drives every such screen through this.
class SettingScreen {
public:
    virtual void begin() = 0;
    virtual void update(int joystickY, NavigationGesture gesture) = 0;

    // True once per request, so the caller must act on it the tick it is read.
    bool takeExitRequest() {
        const bool requested = _exitRequested;
        _exitRequested = false;
        return requested;
    }

protected:
    ~SettingScreen() = default;
    void requestExit() { _exitRequested = true; }

private:
    bool _exitRequested = false;
};
