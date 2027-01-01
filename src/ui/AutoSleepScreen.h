#pragma once

#include "drivers/controls/AutoSleepLogic.h"
#include <stddef.h>

// The two setting screens of sleep: the switch, and the time without use before it.
class AutoSleepScreen {
public:
    void showSwitch(const AutoSleep& autoSleep);
    void showTime(int idleSeconds, bool isSaved, bool isSleepOn);
};

extern AutoSleepScreen autoSleepScreen;

// "2:05" for 125 seconds.
void formatMinutesAndSeconds(int seconds, char* text, size_t textSize);
