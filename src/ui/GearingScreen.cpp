#include "GearingScreen.h"
#include "drivers/controls/DriveModeLogic.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

GearingScreen gearingScreen;

static constexpr int PINION_BASELINE = 37;
static constexpr int EFFECT_BASELINE = 52;

void GearingScreen::show(int chosenPinionTeeth, int savedPinionTeeth) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    driver->clear();
    drawScreenHeader(*driver, "GEARING");

    char pinion[16];
    snprintf(pinion, sizeof(pinion), "Pinion %dT%s", chosenPinionTeeth,
             chosenPinionTeeth == savedPinionTeeth ? " *" : "");
    driver->font(ScreenFont::Large);
    driver->text(4, PINION_BASELINE, pinion);

    char effect[26];
    snprintf(effect, sizeof(effect), "%s max %d%%", driveModeName(DriveMode::Turtle),
             driveModeMaxThrottlePercent(DriveMode::Turtle, chosenPinionTeeth));
    driver->font(ScreenFont::Small);
    driver->text(0, EFFECT_BASELINE, effect);

    drawScreenFooter(*driver, "Y:+/-1T Rtap:save R<:back", nullptr);
    driver->queueFrame();
}
