#include "SpeedometerView.h"
#include "ui/SpeedometerLogic.h"
#include <stdio.h>
#include <stdlib.h>

static constexpr SpeedometerPoint DIAL_MIDDLE = {30, 51};
static constexpr int TICK_OUTER_RADIUS = 29;
static constexpr int TICK_INNER_RADIUS = 26;
static constexpr int LONG_TICK_INNER_RADIUS = 23;
static constexpr int PERCENT_PER_TICK = 10;
static constexpr int PERCENT_PER_LONG_TICK = 50;
static constexpr int NEEDLE_RADIUS = 20;
static constexpr int HUB_SIZE = 5;

static constexpr int TEXT_LEFT = 66;
static constexpr int PERCENT_BASELINE = 36;
static constexpr int NAME_BASELINE = 48;

static void drawSpoke(ScreenDriver& driver, int percent, int innerRadius, int outerRadius, SpeedometerPoint shift = {0, 0}) {
    const SpeedometerPoint inner = buildSpeedometerPoint(percent, innerRadius);
    const SpeedometerPoint outer = buildSpeedometerPoint(percent, outerRadius);
    driver.drawLine(DIAL_MIDDLE.x + inner.x + shift.x, DIAL_MIDDLE.y + inner.y + shift.y,
                    DIAL_MIDDLE.x + outer.x + shift.x, DIAL_MIDDLE.y + outer.y + shift.y);
}

// Two pixels wide, to stand out from the ticks: the second line lies beside a steep
// needle and above a flat one.
static void drawNeedle(ScreenDriver& driver, int percent) {
    const SpeedometerPoint tip = buildSpeedometerPoint(percent, NEEDLE_RADIUS);
    const bool isSteep = -tip.y > abs(tip.x);
    drawSpoke(driver, percent, 0, NEEDLE_RADIUS);
    drawSpoke(driver, percent, 0, NEEDLE_RADIUS, isSteep ? SpeedometerPoint{1, 0} : SpeedometerPoint{0, -1});
}

static void drawDial(ScreenDriver& driver, int percent) {
    for (int tick = 0; tick <= SPEEDOMETER_PERCENT_FULL; tick += PERCENT_PER_TICK) {
        const bool isLong = tick % PERCENT_PER_LONG_TICK == 0;
        drawSpoke(driver, tick, isLong ? LONG_TICK_INNER_RADIUS : TICK_INNER_RADIUS, TICK_OUTER_RADIUS);
    }
    drawNeedle(driver, percent);
    driver.drawBox(DIAL_MIDDLE.x - HUB_SIZE / 2, DIAL_MIDDLE.y - HUB_SIZE / 2, HUB_SIZE, HUB_SIZE);
}

static void drawCentredRightOfDial(ScreenDriver& driver, int baseline, const char* text) {
    driver.drawText(TEXT_LEFT + (ScreenDriver::W - TEXT_LEFT - driver.getTextWidth(text)) / 2, baseline, text);
}

void drawSpeedometer(ScreenDriver& driver, int percent, const char* driveModeName) {
    drawDial(driver, percent);
    char percentText[8];
    snprintf(percentText, sizeof(percentText), "%d%%", percent);
    driver.setFont(ScreenFont::Large);
    drawCentredRightOfDial(driver, PERCENT_BASELINE, percentText);
    driver.setFont(ScreenFont::Small);
    drawCentredRightOfDial(driver, NAME_BASELINE, driveModeName);
}
