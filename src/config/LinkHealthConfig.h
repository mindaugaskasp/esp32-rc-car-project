#pragma once

// When the transmitter should call the car's link down. The receiver echoes
// telemetry for every command it accepts, and the transmitter's idle heartbeat
// sends one every HEARTBEAT_INTERVAL_MS (300ms, main_transmitter.cpp), so silence
// this long is real loss rather than a single dropped echo.
//
// One fact, one place: the status LED and the dashboard's LINK LOST screen both
// read it, so the light and the screen can never disagree about the same link.
// Kept as #define for native-test / Arduino parity — see CLAUDE.md.
#define LINK_SILENCE_TIMEOUT_MS 1000
