#pragma once
#include "app/SettingScreen.h"
#include "ui/VersionScreen.h"

// Shows the firmware release of both boards. Read-only; a long press leaves.
class VersionMode final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    void show();

    CarVersionStatus _shownCarStatus = CarVersionStatus::NotHeard;
    FirmwareVersion _shownCarVersion{};
};

extern VersionMode versionMode;
