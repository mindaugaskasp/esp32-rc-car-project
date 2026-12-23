#include "SafetyScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"

SafetyScreen safetyScreen;

void SafetyScreen::show() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    driver->clear();
    drawScreenHeader(*driver, "SAFETY STOP");

    driver->font(ScreenFont::Large);
    driver->text(12, 37, "MOTOR STOPPED");

    driver->font(ScreenFont::Small);
    driver->text(0, 52, "Forcing ESC neutral");

    driver->hline(0, 55, ScreenDriver::W);
    driver->font(ScreenFont::Tiny);
    driver->text(0, 63, "Rhold:exit  sticks ignored");

    driver->queueFrame();
}
