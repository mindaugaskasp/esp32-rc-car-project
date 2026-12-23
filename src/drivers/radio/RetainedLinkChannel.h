#pragma once

#include <stdint.h>

// The operating channel, kept in RTC memory so a board that crashes or browns out can
// go straight back to it instead of rediscovering a peer that never left.

void retainLinkChannel(uint8_t channel);

// 0 unless this boot follows an unplanned reset and a channel was retained before it.
uint8_t linkChannelRetainedAcrossUnplannedReset();
