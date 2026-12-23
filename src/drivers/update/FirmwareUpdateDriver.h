#pragma once
#include <stdint.h>

// Wireless firmware update over the board's own WiFi access point. Starting it shuts
// ESP-NOW down for good: the only ways out are a finished upload or a reboot.

// ComputerJoined: something has connected to the access point but no upload has begun.
enum class FirmwareUpdateState : uint8_t { WaitingForUpload, ComputerJoined, Receiving, Failed };

// Called from inside serviceFirmwareUpdate() as an upload advances. An upload blocks
// that call until it finishes, so this is the caller's only chance to act meanwhile.
using FirmwareUpdateProgressHandler = void (*)(uint8_t percentComplete);

void startFirmwareUpdateAccessPoint(const char* accessPointName,
                                    FirmwareUpdateProgressHandler onProgress);

// Call repeatedly. Does not return from a successful upload: the board restarts into
// the new firmware.
FirmwareUpdateState serviceFirmwareUpdate();
