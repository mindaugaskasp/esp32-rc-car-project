#pragma once

#include <stdint.h>

// The operating channel, kept in flash so a board that restarts for any reason, a
// power cycle included, knows which channel its peer was last on.

void setRetainedLinkChannel(uint8_t channel);

// 0 when no channel has been retained yet.
uint8_t getRetainedLinkChannel();
