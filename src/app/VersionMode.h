#pragma once
#include "drivers/controls/NavigationGestureLogic.h"
#include "ui/VersionScreen.h"

// Shows the firmware release of both boards. Read-only; a long press leaves. Mirrors
// SettingsResetMode's begin()/update()/wantsExit().
class VersionMode {
public:
    void begin();
    void update(NavigationGesture gesture);
    bool wantsExit();

private:
    void show();

    CarVersionStatus _shownCarStatus = CarVersionStatus::NotHeard;
    FirmwareVersion _shownCarVersion{};
    bool _wantsExit = false;
};

extern VersionMode versionMode;
