#pragma once

// The car's side of a wireless firmware update: holds the actuators at neutral, opens
// the update access point and never returns. It ends in a restart — into the new
// firmware after an upload, or back into the current one when none arrives within
// FIRMWARE_UPDATE_IDLE_TIMEOUT_MS.
[[noreturn]] void runCarFirmwareUpdateUntilRestart();
