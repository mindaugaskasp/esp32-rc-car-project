#pragma once

#include <stdint.h>

// esp_reset_reason() of this boot, as the byte telemetry carries.
uint8_t getCurrentResetReason();

// Names a reset reason of this board or of the peer that reported it.
const char* getResetReasonName(uint8_t resetReason);

// True for a crash, a watchdog trip or a brownout: resets nobody asked for.
bool isUnplannedReset(uint8_t resetReason);

// The same for this boot: the peer is then still running and still on the channel the
// link was using.
bool wasResetUnplanned();

// True when the power came on, as from the switch, rather than a restart of a running board.
bool isPowerOnReset(uint8_t resetReason);
bool wasSwitchedOn(); // the same for this boot
