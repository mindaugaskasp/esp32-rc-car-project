#pragma once
#include "app/ScreenCleanLogic.h"
#include "app/SettingScreen.h"

// Announces a screen cleaning and runs it: the home screen inverted, until its time is up
// or the remote is touched. It transmits nothing; the loop's heartbeat keeps the car at
// neutral meanwhile.
class ScreenCleanMode final : public SettingScreen {
public:
    void begin() override; // from the menu
    void beginForSession(); // after switching on
    void update(int joystickY, NavigationGesture gesture) override;

    bool isForSession() const { return _isForSession; }

private:
    void start(int minutes, bool isForSession);
    void enterPhase(ScreenCleanPhase phase);

    ScreenCleanState _state{};
    bool _isForSession = false;
};

extern ScreenCleanMode screenCleanMode;
