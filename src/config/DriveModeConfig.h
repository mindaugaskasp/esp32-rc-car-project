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
#define DRIVE_MODE_TURTLE_RATE 100
#define DRIVE_MODE_SUPER_SLOW_RATE 150
#define DRIVE_MODE_SLOW_RATE 200
#define DRIVE_MODE_AVERAGE_RATE 700

// Smallest non-zero throttle a limited mode may send, per-mille of travel. Capping
// only the top end would leave the ESC's own neutral band eating a fixed number of
// microseconds out of a much shorter output range, so the first part of the stick's
// throw would do nothing at all — the dead feel this mode is supposed to avoid.
// Every command outside JOY_DEADZONE_Y therefore starts here and scales up to the
// mode's cap, while a stick inside the deadzone still conditions to exactly
// THROTTLE_CENTER_RAW: neutral stays neutral in every mode.
//
// The receiver maps travel one-to-one onto ESC microseconds, so 60 per-mille is
// ~24us of the 400us between ESC_NEUTRAL_MICROS and ESC_MAX_MICROS (EscLogic.h) —
// just clear of the neutral band of a typical ESC. Tune on the bench: raise it until
// the car pulls away at the first hint of stick, lower it if it lurches or creeps.
// Keep it above ARM_NEUTRAL_THROTTLE_BAND (ArmingLogic.h, ~53 per-mille of the
// shorter reverse travel) so a floored command can never be read as neutral by the
// receiver's failsafe arming.
#define DRIVE_MODE_THROTTLE_FLOOR 60
