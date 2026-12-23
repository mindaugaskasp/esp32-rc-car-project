#pragma once

#include <stdint.h>

// esp_reset_reason() of this boot, as the byte telemetry carries.
uint8_t currentResetReason();

// Names a reset reason of this board or of the peer that reported it.
const char* resetReasonName(uint8_t resetReason);

// True after a crash, a watchdog trip or a brownout: resets nobody asked for, where
// the peer is still running and still on the channel the link was using.
bool wasResetUnplanned();
