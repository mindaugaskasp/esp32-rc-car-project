#include "DriveModeScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

DriveModeScreen driveModeScreen;

// Row geometry shared with the mode menu so both lists sit on the same baselines.
static constexpr int ROW_FIRST_BASELINE = 26;
static constexpr int ROW_HEIGHT = 11;
static constexpr int FOOTER_RULE_Y = 52;
static constexpr int FOOTER_BASELINE = 60;

void DriveModeScreen::show(DriveMode activeMode, int8_t cursorIndex) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    driver->clear();
    drawScreenHeader(*driver, "DRIVE MODE");

    driver->font(ScreenFont::Small);
    for (int8_t index = 0; index < DRIVE_MODE_COUNT; index++) {
        const DriveMode mode = driveModeAtIndex(index);
        char row[26];
        snprintf(row, sizeof(row), "%c %s %d%%%s", index == cursorIndex ? '>' : ' ',
                 driveModeName(mode), driveModeMaxThrottlePercent(mode),
                 mode == activeMode ? " *" : "");
        driver->text(0, ROW_FIRST_BASELINE + index * ROW_HEIGHT, row);
    }

    driver->hline(0, FOOTER_RULE_Y, ScreenDriver::W);
    driver->font(ScreenFont::Tiny);
    driver->text(0, FOOTER_BASELINE, "Y:nav Rtap:set Rhold:exit");

    driver->flush();
}
