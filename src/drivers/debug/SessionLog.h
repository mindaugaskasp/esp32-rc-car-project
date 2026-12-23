#pragma once

#include "drivers/debug/SessionLogLogic.h"

// Rolling log of recent lines held in RTC memory, which survives a reset but not a
// power cycle. Lines stay until newer ones overwrite them, so a reset nobody was
// watching still has its lead-up on record when a serial monitor is connected later
// (which resets the board again).

void initSessionLog(); // call before the first log line of the boot
void appendSessionLog(const char* line);
// A line repeated every few seconds gets a slot of its own, so it cannot push the
// events out of the rolling log.
void retainLatestStatusLine(StatusLineSlot slot, const char* line);
void dumpRetainedSessionLog();
