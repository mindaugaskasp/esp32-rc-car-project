#include "DriveTrainScreen.h"
#include "drivers/controls/DriveModeLogic.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

DriveTrainScreen driveTrainScreen;

static constexpr int CHOICE_BASELINE = 37;
static constexpr int EFFECT_BASELINE = 52;

void DriveTrainScreen::show(const DriveTrainChoice& choice) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    driver->clear();
    drawScreenHeader(*driver, choice.title);

    char chosen[16];
    snprintf(chosen, sizeof(chosen), "%s%s", choice.text, choice.isSaved ? " *" : "");
    driver->font(ScreenFont::Large);
    driver->text(4, CHOICE_BASELINE, chosen);

    char effect[26];
    snprintf(effect, sizeof(effect), "%s max %d%%", driveModeName(DriveMode::Turtle),
             driveModeMaxThrottlePercent(DriveMode::Turtle, choice.driveTrain));
    driver->font(ScreenFont::Small);
    driver->text(0, EFFECT_BASELINE, effect);

    drawScreenFooter(*driver, choice.footer, nullptr);
    driver->queueFrame();
}
