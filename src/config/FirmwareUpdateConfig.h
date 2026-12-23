#pragma once

// Wireless firmware update. A board in update mode stops driving, opens its own WiFi
// access point and waits for an upload from PlatformIO (make ota-tx / make ota-rx).
// The access point always has the address 192.168.4.1, which is what the *_ota
// environments in platformio.ini upload to.

#define FIRMWARE_UPDATE_REMOTE_ACCESS_POINT "RC-Remote-Update"
#define FIRMWARE_UPDATE_CAR_ACCESS_POINT "RC-Car-Update"

// WPA2 needs at least 8 characters. This file is in version control, so the password
// only keeps out casual passers-by during the minutes a board spends in update mode;
// change it here if that is not enough.
#define FIRMWARE_UPDATE_ACCESS_POINT_PASSWORD "rc-car-update"

// The car has no button to leave update mode with, so it reboots into normal
// driving firmware when no upload has started within this time.
#define FIRMWARE_UPDATE_IDLE_TIMEOUT_MS 300000

// How long the remote keeps repeating the request, so one lost frame cannot leave
// the car driving while the remote says it is updating.
#define FIRMWARE_UPDATE_REQUEST_BURST_MS 1000

#define FIRMWARE_UPDATE_SERVICE_INTERVAL_MS 20
