#pragma once

// Steering-servo output tuning (PWM pulse widths, jitter suppression).
// Kept as #define for native-test / Arduino parity — see CLAUDE.md.

// Untrimmed center. The trim that straightens the wheels is stored on the remote and
// sent with every command (VehicleData::servoTrimMicros); SERVO_DEFAULT_TRIM_MICROS
// below is only its starting value.
#define SERVO_NEUTRAL_MICROS 1500

// The widest pulse the servo accepts. The only bound on the center trim, and the
// final clamp on every pulse, so an extreme trim saturates rather than wraps.
#define SERVO_PULSE_MIN_MICROS 500
#define SERVO_PULSE_MAX_MICROS 2500
#define SERVO_TRIM_MIN_MICROS (SERVO_PULSE_MIN_MICROS - SERVO_NEUTRAL_MICROS)
#define SERVO_TRIM_MAX_MICROS (SERVO_PULSE_MAX_MICROS - SERVO_NEUTRAL_MICROS)

// The remote's trim starts here until Servo Alignment saves another, and the car
// holds this center from power-on until the first command brings the remote's
// calibration.
// Zero keeps the servo mid-range, where the horn should be seated with the wheels
// straight: a large trim runs one side's steering into SERVO_PULSE_MIN/MAX_MICROS.
#define SERVO_DEFAULT_TRIM_MICROS 0

// Steering travel either side of center until Servo Alignment saves a measured one.
// The servo is bolted to the car's steering linkage, which reaches its stops far
// short of the servo's own ~180 deg range; commanding past them stalls the servo
// against the rack and strips its gears. Deliberately conservative, so an
// uncalibrated car cannot reach the stops.
#define SERVO_DEFAULT_STEERING_DEGREES 15

// Pulse width per degree, x10 so the travel math stays exact in integers. 11.1
// us/deg is the standard hobby-servo scale (1000-2000 us spans 90 deg); measure
// the actual servo if full stick does not land where this predicts.
#define SERVO_MICROS_PER_DEGREE_X10 111
#define SERVO_DEFAULT_TRAVEL_MICROS ((SERVO_DEFAULT_STEERING_DEGREES * SERVO_MICROS_PER_DEGREE_X10) / 10)

// Which way the servo turns until Servo Alignment saves otherwise. Reversed suits a
// servo mounted mirrored, where a longer pulse steers left instead of right.
#define SERVO_DEFAULT_DIRECTION_REVERSED false

// Bounds on the calibrated travel of each side. The floor keeps a mis-set limit
// from leaving the car unable to steer at all; the ceiling is the servo's own pulse
// range, and SERVO_PULSE_MIN/MAX_MICROS still clamp the final pulse.
#define SERVO_TRAVEL_MIN_MICROS 20
#define SERVO_TRAVEL_MAX_MICROS (SERVO_PULSE_MAX_MICROS - SERVO_NEUTRAL_MICROS)

// Minimum µs change required before writing a new position to the servo. Measured
// stick noise is ~±4 raw counts (~±0.3 µs), so this only rejects sub-step dither; a
// wider band made slow steering advance in visible jumps.
#define SERVO_DEADBAND_MICROS 2

// One-shot "link established" wiggle: a few small sweeps either side of center so
// the car physically signals it has synced with the transmitter. Runs once at
// connection time only, never in the control loop.
#define SERVO_TWITCH_OFFSET_MICROS 120
#define SERVO_TWITCH_COUNT 4
#define SERVO_TWITCH_HOLD_MS 120
