#include "ThrottleTestScreen.h"
#include "ui/calibration/ThrottleTestLogic.h"
#include "ui/ScreenUtils.h"
#include "app/persistence/SettingsStore.h"
#include "drivers/display/ScreenDriver.h"
#include <Arduino.h>
#include <stdio.h>

static constexpr int TITLE_BASELINE_Y = 7;
static constexpr int LEVEL_BASELINE_Y = 34;
static constexpr int MODE_BASELINE_Y = 44;
static constexpr int BAR_Y = 48;
static constexpr int BAR_HEIGHT = 7;
static constexpr int BAR_HALF_WIDTH = ScreenDriver::W / 2 - 1;
static constexpr int FOOTER_BASELINE_Y = 63;

void ThrottleTestScreen::begin() {
    _levelPercent = 0;
    _stepState = HeldAxisRepeatState{};
    show();
}

VehicleData ThrottleTestScreen::update(int rawY, NavigationGesture gesture) {
    const unsigned long now = millis();
    _levelPercent = stepThrottleTestPercent(_levelPercent, detectHeldAxisStep(_stepState, rawY, now));
    if (gesture == NavigationGesture::Tap) _levelPercent = 0;
    show();
    return buildCommand(COMMAND_CENTER, getLevelCommand());
}

int ThrottleTestScreen::getLevelCommand() const {
    const RuntimeSettings& settings = getActiveSettings();
    const ThrottleLimit limit = buildThrottleLimitForDriveMode(settings.driveMode, settings.throttle.ratePerMille,
                                                               settings.driveTrain);
    return computeThrottleTestCommand(_levelPercent, settings.throttle.expoPerMille, limit);
}

void ThrottleTestScreen::show() const {
    ScreenDriver* driver = getScreenDriver();
    if (!driver || !driver->isReadyForFrame()) return;
    driver->clear();
    driver->setFont(ScreenFont::Small);
    driver->drawText(0, TITLE_BASELINE_Y, "THROTTLE TEST  wheels up!");

    char level[8];
    snprintf(level, sizeof(level), "%+d%%", _levelPercent);
    driver->setFont(ScreenFont::Large);
    driver->drawText((ScreenDriver::W - driver->getTextWidth(level)) / 2, LEVEL_BASELINE_Y, level);

    const DriveMode mode = getActiveSettings().driveMode;
    char modeLine[32];
    snprintf(modeLine, sizeof(modeLine), "%s, max %d%%", getDriveModeName(mode),
             getDriveModeMaxThrottlePercent(mode, getActiveSettings().driveTrain));
    driver->setFont(ScreenFont::Small);
    driver->drawText((ScreenDriver::W - driver->getTextWidth(modeLine)) / 2, MODE_BASELINE_Y, modeLine);

    const int center = ScreenDriver::W / 2;
    const int fill = _levelPercent * BAR_HALF_WIDTH / THROTTLE_TEST_MAX_PERCENT;
    driver->drawFrame(0, BAR_Y, ScreenDriver::W, BAR_HEIGHT);
    driver->drawVerticalLine(center, BAR_Y - 2, BAR_HEIGHT + 4);
    if (fill > 0) driver->drawBox(center, BAR_Y + 1, fill, BAR_HEIGHT - 2);
    if (fill < 0) driver->drawBox(center + fill, BAR_Y + 1, -fill, BAR_HEIGHT - 2);

    char footer[36];
    snprintf(footer, sizeof(footer), "Y:+/-%d%%  Rtap:stop  Rhold:exit", THROTTLE_TEST_STEP_PERCENT);
    driver->setFont(ScreenFont::Tiny);
    driver->drawText(0, FOOTER_BASELINE_Y, footer);
    driver->queueFrame();
}
