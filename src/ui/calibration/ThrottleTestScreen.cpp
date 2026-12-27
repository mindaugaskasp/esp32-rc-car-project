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
    const int previousLevel = _levelPercent;
    _levelPercent = stepThrottleTestPercent(_levelPercent, detectHeldAxisStep(_stepState, rawY, now));
    if (gesture == NavigationGesture::Tap) _levelPercent = 0;
    if (_levelPercent != previousLevel) show();
    return makeCommand(COMMAND_CENTER, levelCommand());
}

int ThrottleTestScreen::levelCommand() const {
    const RuntimeSettings& settings = activeSettings();
    const ThrottleLimit limit = throttleLimitForDriveMode(settings.driveMode, settings.throttle.ratePerMille,
                                                          settings.pinionTeeth);
    return computeThrottleTestCommand(_levelPercent, settings.throttle.expoPerMille, limit);
}

void ThrottleTestScreen::show() const {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    driver->font(ScreenFont::Small);
    driver->text(0, TITLE_BASELINE_Y, "THROTTLE TEST  wheels up!");

    char level[8];
    snprintf(level, sizeof(level), "%+d%%", _levelPercent);
    driver->font(ScreenFont::Large);
    driver->text((ScreenDriver::W - driver->textW(level)) / 2, LEVEL_BASELINE_Y, level);

    const DriveMode mode = activeSettings().driveMode;
    char modeLine[32];
    snprintf(modeLine, sizeof(modeLine), "%s, max %d%%", driveModeName(mode),
             driveModeMaxThrottlePercent(mode, activeSettings().pinionTeeth));
    driver->font(ScreenFont::Small);
    driver->text((ScreenDriver::W - driver->textW(modeLine)) / 2, MODE_BASELINE_Y, modeLine);

    const int center = ScreenDriver::W / 2;
    const int fill = _levelPercent * BAR_HALF_WIDTH / THROTTLE_TEST_MAX_PERCENT;
    driver->frame(0, BAR_Y, ScreenDriver::W, BAR_HEIGHT);
    driver->vline(center, BAR_Y - 2, BAR_HEIGHT + 4);
    if (fill > 0) driver->box(center, BAR_Y + 1, fill, BAR_HEIGHT - 2);
    if (fill < 0) driver->box(center + fill, BAR_Y + 1, -fill, BAR_HEIGHT - 2);

    char footer[36];
    snprintf(footer, sizeof(footer), "Y:+/-%d%%  Rtap:stop  Rhold:exit", THROTTLE_TEST_STEP_PERCENT);
    driver->font(ScreenFont::Tiny);
    driver->text(0, FOOTER_BASELINE_Y, footer);
    driver->queueFrame();
}
