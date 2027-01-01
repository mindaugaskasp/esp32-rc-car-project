#include "ScreenCleanScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

ScreenCleanScreen screenCleanScreen;

void ScreenCleanScreen::showNotice(int minutes) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    char duration[32];
    snprintf(duration, sizeof(duration), "remote for %d %s.", minutes, minutes == 1 ? "minute" : "minutes");
    driver->clear();
    drawScreenHeader(*driver, "SCREEN CLEANING");
    driver->setFont(ScreenFont::Small);
    driver->drawText(0, 27, "Screen cleaning will be");
    driver->drawText(0, 37, "performed. Do not touch");
    driver->drawText(0, 47, duration);
    drawScreenFooter(*driver, "Touch to skip", nullptr);
    driver->queueFrame();
}

void ScreenCleanScreen::setInverted(bool isInverted) {
    ScreenDriver* driver = getScreenDriver();
    if (driver) driver->setInverted(isInverted);
}
