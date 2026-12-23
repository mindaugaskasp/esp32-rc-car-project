#include "SettingsResetScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"

SettingsResetScreen settingsResetScreen;

void SettingsResetScreen::showConfirm() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    drawScreenHeader(*driver, "RESET SETTINGS");
    driver->font(ScreenFont::Small);
    driver->text(0, 27, "Erase drive mode and");
    driver->text(0, 37, "stick feel. Back to");
    driver->text(0, 47, "firmware defaults.");
    driver->hline(0, 52, ScreenDriver::W);
    driver->font(ScreenFont::Tiny);
    driver->text(0, 61, "R2x:erase  Rhold:cancel");
    driver->queueFrame();
}

void SettingsResetScreen::showDone() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    drawScreenHeader(*driver, "RESET SETTINGS");
    driver->font(ScreenFont::Small);
    driver->text(0, 30, "Defaults restored.");
    driver->text(0, 42, "Stored and in force.");
    driver->hline(0, 52, ScreenDriver::W);
    driver->font(ScreenFont::Tiny);
    driver->text(0, 61, "Rhold:back");
    driver->queueFrame();
}
