#pragma once

// The fixed scale every command on the wire uses. Deliberately NOT a stick's
// physical rest point: the transmitter divides its own calibration out before
// sending, so the car needs to know nothing about which sticks are fitted or where
// they happen to rest. That is what lets stick calibration live in the remote's
// storage instead of in both boards' compiled configuration.
//
// Changing any of these changes the meaning of the wire format — reflash BOTH
// boards together. Kept as #define for native-test / Arduino parity.

// Bump whenever VehicleData or TelemetryData (comm/DataTypes.h) changes layout or
// meaning. A board that receives another version ignores the packet and says so,
// instead of failing silently when only one board was reflashed.
#define LINK_PROTOCOL_VERSION 6

#define COMMAND_MIN 0
#define COMMAND_CENTER 2048
#define COMMAND_MAX 4095
