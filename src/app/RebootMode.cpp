#include "RebootMode.h"
#include "app/RebootCountdownLogic.h"
#include "app/persistence/RecordKeeper.h"
#include "ui/BootScreen.h"
#include <Arduino.h>
#include <stdio.h>

RebootMode rebootMode;

static constexpr int PERCENT_FULL = 100;

void RebootMode::showSecondsRemaining(int secondsRemaining) {
    char activity[24];
    snprintf(activity, sizeof(activity), "Rebooting in %d...", secondsRemaining);
    _shownSecondsRemaining = secondsRemaining;
    bootScreen.queue(activity, secondsRemaining * PERCENT_FULL / REBOOT_COUNTDOWN_SECONDS, "R2x:cancel");
}

void RebootMode::begin() {
    _startedAtMs = millis();
    showSecondsRemaining(REBOOT_COUNTDOWN_SECONDS);
}

void RebootMode::update(int, NavigationGesture gesture) {
    if (gesture == NavigationGesture::DoubleTap || gesture == NavigationGesture::LongPress) {
        requestExit();
        return;
    }
    const int secondsRemaining = computeRebootSecondsRemaining(millis() - _startedAtMs);
    if (secondsRemaining == 0) {
        saveRecords();
        ESP.restart();
    }
    if (secondsRemaining != _shownSecondsRemaining) showSecondsRemaining(secondsRemaining);
}
