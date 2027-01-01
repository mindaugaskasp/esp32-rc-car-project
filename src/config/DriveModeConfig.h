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

// A click of the left stick switches the mode on the home screen. It counts with the
// throttle at most this far from its rest point (raw ADC), about a seventh of its travel
// to one side; while it is held there, the car gets neutral.
#define DRIVE_MODE_CLICK_THROTTLE_BAND_RAW 300

// The motor pinion the caps above were tuned on. The wheels turn in proportion to the
// pinion's tooth count for the same throttle, so a limited mode's cap is raised for a
// smaller pinion and lowered for a larger one, and each mode keeps the road speed it
// was tuned for (drivers/controls/DriveTrainLogic.h). The floor is not scaled: it is
// the slowest the motor itself runs smoothly, whatever it is geared to. Retune the
// caps on a different pinion and this must name that pinion.
#define DRIVE_MODE_REFERENCE_PINION_TEETH 24

// The car battery the caps were tuned on. The motor turns in proportion to the voltage,
// so the caps are scaled for another cell count as they are for another pinion.
#define DRIVE_MODE_REFERENCE_CELL_COUNT 2

// The pinions the Gearing screen offers. The batteries of the Car Battery screen are
// BATTERY_CAR_CELL_COUNT_MIN and _MAX (BatteryConfig.h).
#define PINION_TEETH_MIN 8
#define PINION_TEETH_MAX 40

// A cap lowered for a large pinion stops this far above the floor, so the stick
// always has some range to modulate over.
#define DRIVE_MODE_MIN_RANGE 20
