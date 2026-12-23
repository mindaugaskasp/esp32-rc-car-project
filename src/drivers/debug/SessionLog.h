#pragma once

// Rolling log of recent lines held in RTC memory, which survives a reset but not a
// power cycle — so connecting a serial monitor (which resets the board) surrenders
// the lines leading up to whatever you missed instead of destroying them.
//
// Retention across a given reset is chip- and reset-dependent, and a power-on reset
// always clears it, so the dump reports esp_reset_reason() alongside the lines.

void initSessionLog();            // call before the first log line of the boot
void appendSessionLog(const char* line);
// Keeps only the newest status line, in a slot of its own, so a line repeated every
// few seconds cannot push the events out of the rolling log.
void retainLatestStatusLine(const char* line);
void dumpRetainedSessionLog();    // prints what the previous session left, then clears it
