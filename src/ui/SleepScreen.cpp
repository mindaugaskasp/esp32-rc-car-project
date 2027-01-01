#include "SleepScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"

SleepScreen sleepScreen;

void SleepScreen::show() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    drawScreenHeader(*driver, "SLEEPING");
    driver->setFont(ScreenFont::Small);
    driver->drawText(0, 32, "Move or click a stick");
    driver->drawText(0, 43, "to wake it.");
    driver->sendFrameNow();
}

void SleepScreen::turnOff() {
    ScreenDriver* driver = getScreenDriver();
    if (driver) driver->turnOff();
}
