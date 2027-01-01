#include "SafetyScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"

SafetyScreen safetyScreen;

void SafetyScreen::show() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    driver->clear();
    drawScreenHeader(*driver, "SAFETY STOP");

    driver->setFont(ScreenFont::Large);
    driver->drawText(12, 37, "MOTOR STOPPED");

    driver->setFont(ScreenFont::Small);
    driver->drawText(0, 52, "Forcing ESC neutral");

    driver->drawHorizontalLine(0, 55, ScreenDriver::W);
    driver->setFont(ScreenFont::Tiny);
    driver->drawText(0, 63, "Rhold:exit  sticks ignored");

    driver->queueFrame();
}
