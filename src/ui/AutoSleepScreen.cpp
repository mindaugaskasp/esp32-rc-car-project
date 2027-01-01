#include "AutoSleepScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

AutoSleepScreen autoSleepScreen;

static constexpr int CHOICE_BASELINE = 37;
static constexpr int EFFECT_BASELINE = 52;
static constexpr int SECONDS_PER_MINUTE = 60;

void formatMinutesAndSeconds(int seconds, char* text, size_t textSize) {
    snprintf(text, textSize, "%d:%02d", seconds / SECONDS_PER_MINUTE, seconds % SECONDS_PER_MINUTE);
}

static void showChoice(const char* title, const char* choice, const char* effect, const char* footer) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    drawScreenHeader(*driver, title);
    driver->setFont(ScreenFont::Large);
    driver->drawText(4, CHOICE_BASELINE, choice);
    driver->setFont(ScreenFont::Small);
    driver->drawText(0, EFFECT_BASELINE, effect);
    drawScreenFooter(*driver, footer, nullptr);
    driver->queueFrame();
}

void AutoSleepScreen::showSwitch(const AutoSleep& autoSleep) {
    char time[8];
    formatMinutesAndSeconds(autoSleep.idleSeconds, time, sizeof(time));
    char effect[26] = "Stays awake";
    if (autoSleep.isOn) snprintf(effect, sizeof(effect), "After %s min unused", time);
    showChoice("AUTO SLEEP", autoSleep.isOn ? "ON" : "OFF", effect, "Rtap:toggle R<:back");
}

void AutoSleepScreen::showTime(int idleSeconds, bool isSaved, bool isSleepOn) {
    char time[8];
    formatMinutesAndSeconds(idleSeconds, time, sizeof(time));
    char choice[16];
    snprintf(choice, sizeof(choice), "%s min%s", time, isSaved ? " *" : "");
    showChoice("SLEEP AFTER", choice, isSleepOn ? "Without use" : "Auto Sleep is off", "Y:+/-5s Rtap:save R<:back");
}
