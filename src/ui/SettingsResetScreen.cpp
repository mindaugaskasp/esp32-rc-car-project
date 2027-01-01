#include "SettingsResetScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"

SettingsResetScreen settingsResetScreen;

void SettingsResetScreen::showConfirm() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    drawScreenHeader(*driver, "RESET SETTINGS");
    driver->setFont(ScreenFont::Small);
    driver->drawText(0, 27, "Erase drive mode and");
    driver->drawText(0, 37, "stick feel. Back to");
    driver->drawText(0, 47, "firmware defaults.");
    driver->drawHorizontalLine(0, 52, ScreenDriver::W);
    driver->setFont(ScreenFont::Tiny);
    driver->drawText(0, 61, "R2x:erase  Rhold:cancel");
    driver->queueFrame();
}

void SettingsResetScreen::showDone() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    drawScreenHeader(*driver, "RESET SETTINGS");
    driver->setFont(ScreenFont::Small);
    driver->drawText(0, 30, "Defaults restored.");
    driver->drawText(0, 42, "Stored and in force.");
    driver->drawHorizontalLine(0, 52, ScreenDriver::W);
    driver->setFont(ScreenFont::Tiny);
    driver->drawText(0, 61, "Rhold:back");
    driver->queueFrame();
}
