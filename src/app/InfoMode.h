#pragma once
#include "app/SettingScreen.h"
#include "ui/InfoScreen.h"

// Shows what the remote remembers of its use, a page at a time.
class InfoMode final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    void show();

    static constexpr unsigned long REPAINT_INTERVAL_MS = 1000;
    InfoPage _page = InfoPage::OnTime;
    unsigned long _shownAtMs = 0;
};

extern InfoMode infoMode;
