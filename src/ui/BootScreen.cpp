#include "BootScreen.h"
#include "comm/FirmwareVersion.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"

BootScreen bootScreen;

static constexpr int ACTIVITY_BASELINE = 28;
static constexpr int BAR_Y = 36;
static constexpr int BAR_HEIGHT = 8;
static constexpr int BAR_INSET = 2;
static constexpr int PERCENT_FULL = 100;

static int clampedPercent(int percent) {
    if (percent < 0) return 0;
    return percent > PERCENT_FULL ? PERCENT_FULL : percent;
}

static bool drawBootScreen(const char* activity, int percentComplete, const char* hint) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return false;
    char versionText[FIRMWARE_VERSION_TEXT_SIZE];
    formatFirmwareVersion(builtFirmwareVersion(), versionText, sizeof(versionText));

    driver->clear();
    drawScreenHeader(*driver, "RC Remote");
    drawScreenHeaderCorner(*driver, versionText);
    driver->font(ScreenFont::Small);
    driver->text(0, ACTIVITY_BASELINE, activity);
    driver->frame(0, BAR_Y, ScreenDriver::W, BAR_HEIGHT);
    const int fullWidth = ScreenDriver::W - 2 * BAR_INSET;
    driver->box(BAR_INSET, BAR_Y + BAR_INSET, fullWidth * clampedPercent(percentComplete) / PERCENT_FULL,
                BAR_HEIGHT - 2 * BAR_INSET);
    drawScreenFooter(*driver, nullptr, hint);
    return true;
}

void BootScreen::show(const char* activity, int percentComplete, const char* hint) {
    if (drawBootScreen(activity, percentComplete, hint)) getScreenDriver()->sendFrameNow();
}

void BootScreen::queue(const char* activity, int percentComplete, const char* hint) {
    if (drawBootScreen(activity, percentComplete, hint)) getScreenDriver()->queueFrame();
}
