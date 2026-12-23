#pragma once

// Wireless firmware update. A board in update mode stops driving, opens its own WiFi
// access point and waits for an upload from PlatformIO (make ota-tx / make ota-rx).
// The access point always has the address 192.168.4.1, which is what the ota-tx and
// ota-rx targets in the Makefile upload to.

#define FIRMWARE_UPDATE_REMOTE_ACCESS_POINT "RC-Remote-Update"
#define FIRMWARE_UPDATE_CAR_ACCESS_POINT "RC-Car-Update"

// Channel of the update access point. Kept off LINK_DISCOVERY_CHANNEL
// (LinkDiscoveryConfig.h), where a remote that has lost the car advertises — asserted
// in drivers/update/FirmwareUpdateDriver.cpp.
#define FIRMWARE_UPDATE_ACCESS_POINT_CHANNEL 11

// The access point password is FIRMWARE_UPDATE_ACCESS_POINT_PASSWORD in
// config/LinkSecretsConfig.h.

// The car has no button to leave update mode with, so it reboots into normal
// driving firmware when this long passes with no computer joining and no upload
// starting, or after an upload has failed.
#define FIRMWARE_UPDATE_IDLE_TIMEOUT_MS 120000

// How long the remote keeps repeating the request, so one lost frame cannot leave
// the car driving while the remote says it is updating.
#define FIRMWARE_UPDATE_REQUEST_BURST_MS 1000

// How long the car must keep receiving the request, with no ordinary command in
// between, before it obeys. One stray or forged frame is never enough.
#define FIRMWARE_UPDATE_REQUEST_HOLD_MS 400

// A car that obeys the request shuts its control link down, so its telemetry stops.
// Silence this long at the end of the burst is how the remote knows the car is in
// update mode; telemetry still arriving means the request was not obeyed. Several
// TELEMETRY_INTERVAL_MS (LinkHealthConfig.h), so one lost report is not mistaken for it.
#define FIRMWARE_UPDATE_CAR_QUIET_MS 300

#define FIRMWARE_UPDATE_SERVICE_INTERVAL_MS 20

// Blink period of the status LED while firmware is arriving: clearly faster than
// STATUS_BLINK_PERIOD_MS, so progress shows on the car, which has no screen.
#define FIRMWARE_UPDATE_RECEIVING_BLINK_PERIOD_MS 80

// How long a wirelessly uploaded firmware must run without a reset before it is kept
// (drivers/update/FirmwareRollback.h). Long enough to get through setup and into the
// loop; do not power-cycle a board within this time after an upload, or it returns to
// the previous firmware.
#define FIRMWARE_PROBATION_MS 30000ULL
