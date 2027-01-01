#include "ConfigsScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

ConfigsScreen configsScreen;

static constexpr int FIRST_ROW_BASELINE = 22;
static constexpr int ROW_PITCH = 8;

void ConfigsScreen::show(const ConfigRow (&rows)[CONFIG_ROW_COUNT], int firstNumber, int listLength) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    char position[16];
    snprintf(position, sizeof(position), "%d-%d/%d", firstNumber, firstNumber + CONFIG_ROW_COUNT - 1, listLength);
    driver->clear();
    drawScreenHeader(*driver, "CONFIGS");
    drawScreenHeaderCorner(*driver, position);
    driver->setFont(ScreenFont::Small);
    for (int row = 0; row < CONFIG_ROW_COUNT; row++) {
        const int baseline = FIRST_ROW_BASELINE + row * ROW_PITCH;
        driver->drawText(0, baseline, rows[row].label);
        drawTextRightAligned(*driver, baseline, rows[row].value);
    }
    drawScreenFooter(*driver, "Y:scroll R<:back", nullptr);
    driver->queueFrame();
}
