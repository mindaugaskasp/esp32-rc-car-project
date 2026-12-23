#pragma once

// Values that must not live in a public repository. Copy LocalSecrets.example.h to
// LocalSecrets.h (git-ignored) and set your own; without that file the firmware
// builds with the public defaults below, which protect nothing. Build BOTH boards
// from the same LocalSecrets.h, or they cannot talk to each other.
#if __has_include("config/LocalSecrets.h")
#include "config/LocalSecrets.h"
#endif

// WPA2 password of the update access points; at least 8 characters.
#ifndef FIRMWARE_UPDATE_ACCESS_POINT_PASSWORD
#define FIRMWARE_UPDATE_ACCESS_POINT_PASSWORD "rc-car-update"
#endif

// LINK_ENCRYPTION_KEY has no default: when LocalSecrets.h defines it (exactly 16
// characters), commands and telemetry are encrypted and a board that does not hold
// the key can neither drive the car nor ask it to enter update mode.
