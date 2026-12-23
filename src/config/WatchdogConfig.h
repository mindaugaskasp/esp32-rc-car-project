#pragma once

#include <stdint.h>

// The remote's blocking screens (the reboot countdown) feed once a second.
constexpr uint32_t REMOTE_LOOP_WATCHDOG_SECONDS = 3;

// A hung loop cannot run the packet-loss failsafe, so this is how long the ESC keeps
// its last throttle. The car's loop passes in about a millisecond.
constexpr uint32_t CAR_LOOP_WATCHDOG_SECONDS = 1;

// Starting the update access point and finishing an upload both block for longer
// than the driving timeout allows.
constexpr uint32_t FIRMWARE_UPDATE_WATCHDOG_SECONDS = 3;
