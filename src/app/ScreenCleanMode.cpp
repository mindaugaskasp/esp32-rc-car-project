#include "ScreenCleanMode.h"
#include "app/DashboardMode.h"
#include "app/RemoteTouch.h"
#include "app/persistence/SettingsStore.h"
#include "app/persistence/UsageLog.h"
#include "drivers/controls/NavigationInput.h"
#include "ui/ScreenCleanScreen.h"
#include <Arduino.h>

ScreenCleanMode screenCleanMode;

void ScreenCleanMode::start(int minutes, bool isForSession) {
    _isForSession = isForSession;
    _state = buildStartedScreenClean(millis(), minutes);
    screenCleanScreen.showNotice(minutes);
}

void ScreenCleanMode::begin() {
    start(SCREEN_MANUAL_CLEAN_MINUTES, /*isForSession=*/false);
}

void ScreenCleanMode::beginForSession() {
    setScreenCleaned();
    start(SCREEN_SESSION_CLEAN_MINUTES, /*isForSession=*/true);
}

void ScreenCleanMode::enterPhase(ScreenCleanPhase phase) {
    _state.phase = phase;
    screenCleanScreen.setInverted(phase == ScreenCleanPhase::Cleaning);
    if (phase == ScreenCleanPhase::Over) {
        dropPendingGesture(); // the click that ended it would open the menu from the home screen
        requestExit();
    } else {
        dashboardMode.show();
    }
}

void ScreenCleanMode::update(int, NavigationGesture) {
    const bool isTouched = isRemoteTouched(buildTouchRest(buildJoystickRest(getActiveSettings())));
    if (!isTouched) _state.hasBeenLetGo = true;
    const ScreenCleanPhase phase = getNextScreenCleanPhase(_state, isTouched, millis());
    if (phase != _state.phase) {
        enterPhase(phase);
    } else if (phase != ScreenCleanPhase::Announced) {
        dashboardMode.refresh(); // the picture that burned in is the one to invert
    }
}
