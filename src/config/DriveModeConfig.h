#pragma once

// Drive-mode throttle limits — the speed cap the driver picks at runtime from the
// remote's Drive Mode screen (see drivers/controls/DriveModeLogic.h). Values are
// per-mille of the throttle axis's travel, the same scale as the *_RATE values in
// JoystickConfig.h: 1000 is the whole ESC travel, lower caps the top end. The limit
// is applied on the transmitter before the command is sent, so the car needs no
// change. Kept as #define for native-test / Arduino parity — see CLAUDE.md.

// Cap for each limited mode, as a share of the tuned THROTTLE_RATE (JoystickConfig.h)
// rather than of the raw travel, so a car whose full power is already trimmed keeps
// that trim. Full Power is the tuned rate itself and needs no constant.
// The slowest caps must stay clear of DRIVE_MODE_THROTTLE_FLOOR below: a cap at or
// under the floor leaves the stick no range to modulate over.
#define DRIVE_MODE_TURTLE_RATE 200
#define DRIVE_MODE_SUPER_SLOW_RATE 240
#define DRIVE_MODE_SLOW_RATE 300
#define DRIVE_MODE_AVERAGE_RATE 700

// Smallest non-zero throttle a limited mode may send, per-mille of travel. A
// sensorless motor turning too slowly gives the ESC no signal to follow: it stalls
// and restarts several times a second and the car jerks along. The floor keeps every
// limited mode above that speed, which also makes it the slowest the car can drive.
// Every command outside JOY_DEADZONE_Y therefore starts here and scales up to the
// mode's cap, while a stick inside the deadzone still conditions to exactly
// THROTTLE_CENTER_RAW: neutral stays neutral in every mode.
//
// The receiver maps travel one-to-one onto ESC microseconds, so 160 per-mille is
// 64us of the 400us between ESC_NEUTRAL_MICROS and ESC_MAX_MICROS (EscLogic.h). The
// car jerked at up to 150 per-mille and ran smoothly at walking pace. Tune on the
// floor: raise it while the car still jerks at the first hint of stick, lower it if
// the slowest speed is smooth but too fast. Keep it below ESC_START_KICK_PER_MILLE
// (EscConfig.h).
// Keep it above ARM_NEUTRAL_THROTTLE_BAND (ArmingLogic.h, ~53 per-mille of the
// shorter reverse travel) so a floored command can never be read as neutral by the
// receiver's failsafe arming.
#define DRIVE_MODE_THROTTLE_FLOOR 160
