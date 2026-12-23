#pragma once

// Confirmation and result screens for erasing stored settings. Destructive, so the
// confirm gesture is a double tap rather than the tap that would normally act —
// the same press that opened the screen must not also wipe it.
class SettingsResetScreen {
public:
    void showConfirm();
    void showDone();
};

extern SettingsResetScreen settingsResetScreen;
