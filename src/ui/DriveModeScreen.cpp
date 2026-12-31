#include "DriveModeScreen.h"
#include "drivers/controls/MenuCursorLogic.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

DriveModeScreen driveModeScreen;

// Row geometry shared with the mode menu so both lists sit on the same baselines.
static constexpr int ROW_FIRST_BASELINE = 26;
static constexpr int ROW_HEIGHT = 11;
static constexpr int8_t VISIBLE_ROW_COUNT = 3;
static constexpr int FOOTER_RULE_Y = 52;
static constexpr int FOOTER_BASELINE = 60;

void DriveModeScreen::show(DriveMode activeMode, int8_t cursorIndex, const DriveTrain& driveTrain) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    driver->clear();
    drawScreenHeader(*driver, "DRIVE MODE");

    driver->font(ScreenFont::Small);
    const int8_t firstRow = firstVisibleMenuRow(cursorIndex, DRIVE_MODE_COUNT, VISIBLE_ROW_COUNT);
    for (int8_t row = 0; row < VISIBLE_ROW_COUNT && firstRow + row < DRIVE_MODE_COUNT; row++) {
        const int8_t index = static_cast<int8_t>(firstRow + row);
        const DriveMode mode = driveModeAtIndex(index);
        char rowText[26];
        snprintf(rowText, sizeof(rowText), "%c %s %d%%%s", index == cursorIndex ? '>' : ' ',
                 driveModeName(mode), driveModeMaxThrottlePercent(mode, driveTrain),
                 mode == activeMode ? " *" : "");
        driver->text(0, ROW_FIRST_BASELINE + row * ROW_HEIGHT, rowText);
    }

    driver->hline(0, FOOTER_RULE_Y, ScreenDriver::W);
    driver->font(ScreenFont::Tiny);
    driver->text(0, FOOTER_BASELINE, "Y:move Rtap:set R<:back");

    driver->queueFrame();
}
