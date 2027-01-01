#include "LinkModeScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"

LinkModeScreen linkModeScreen;

void LinkModeScreen::show(LinkPhyMode applied, bool switching) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    driver->clear();
    drawScreenHeader(*driver, "LINK MODE");

    driver->setFont(ScreenFont::Large);
    driver->drawText(4, 37, applied == LinkPhyMode::LongRange ? "LONG RANGE" : "STANDARD");

    driver->setFont(ScreenFont::Small);
    if (switching) {
        driver->drawText(0, 52, "Switching...");
    } else {
        driver->drawText(0, 52, applied == LinkPhyMode::LongRange ? "Extended range" : "Normal range");
    }

    driver->drawHorizontalLine(0, 55, ScreenDriver::W);
    driver->setFont(ScreenFont::Tiny);
    driver->drawText(0, 63, "Rtap:toggle  Rhold:exit");

    driver->queueFrame();
}
