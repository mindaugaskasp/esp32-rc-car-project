#pragma once

// ESC (throttle) output tuning. The ESC PWM endpoints themselves live in
// drivers/esc/EscLogic.h (they are pure computation constants); this file holds the
// output-side tuning knobs. Kept as #define for native-test / Arduino parity.

// Minimum µs change before writing a new speed command to the ESC. The output
// resolves 1 µs, so this only drops the last counts of stick noise. A return to exact
// neutral is never dropped — see isEscRequestChangeSignificant() in EscLogic.h.
#define ESC_DEADBAND_MICROS 4

// How far from neutral a pulse must be before the ESC is taken to act on it. Inside
// this band the car treats its own output as neutral: no start kick, no brake time
// counted. Must not exceed the pulse DRIVE_MODE_THROTTLE_FLOOR (DriveModeConfig.h)
// produces, or the slowest command a limited mode sends would count as neutral —
// asserted in drivers/esc/ThrottleShapingLogic.h. Measure the real band on the bench.
#define ESC_NEUTRAL_BAND_MICROS 20

// Set to true if Y-up reverses the motor instead of driving forward.
// When enabled the ESC output is mirrored around neutral so Y-up = forward.
// NOTE: this only mirrors the ESC output. JOY_INVERT_Y (JoystickConfig.h) flips
// the raw axis — do not enable both for the throttle axis or they cancel out.
#define THROTTLE_INVERT false

// Pulse repeat rate. 50 Hz is what every ESC accepts; raise only for an ESC whose
// manual allows it.
#define ESC_PWM_FREQUENCY_HZ 50

// How fast a driving pulse may move AWAY from neutral, so a flicked stick reaches the
// ESC as a short ramp rather than a step that jolts the drivetrain. 3 us/ms crosses
// the whole 400 us from neutral to full throttle in about 130 ms. Moving back toward
// neutral is never limited, and a brake on a rolling car is never ramped: letting go
// or braking takes effect at once.
#define ESC_RAMP_MICROS_PER_MS 3

// The car has no speed sensor, so it estimates when it has rolled to a stop
// (drivers/esc/StandstillEstimateLogic.h): every microsecond of drive pulse is taken
// to need ESC_COAST_TO_STANDSTILL_MS_PER_MICRO of coasting (about 4.8 s from full
// throttle); driving builds that up ESC_SPEED_BUILD_FACTOR times faster than coasting
// sheds it (full speed after about a second at full throttle); and a full brake stops
// the car ESC_BRAKE_STOPPING_FACTOR times sooner than coasting, a lighter one
// proportionally less. Deliberately pessimistic: overestimating only holds the brake
// a little longer. Tune on the bench with the wheels off the ground, and replace with
// the RPM sensor once it is fitted.
#define ESC_COAST_TO_STANDSTILL_MS_PER_MICRO 12
#define ESC_SPEED_BUILD_FACTOR 5
#define ESC_BRAKE_STOPPING_FACTOR 4

// The ESC runs in forward / brake / reverse mode: after driving forward, a reverse
// pulse only brakes, and reverse engages once the ESC has seen neutral again. The car
// does that for the driver — with the stick held in reverse it brakes until the car
// is estimated to have stopped (never less than ESC_AUTO_REVERSE_MIN_BRAKE_MS, so the
// ESC registers the brake), drops to neutral for ESC_AUTO_REVERSE_NEUTRAL_MS, then
// re-applies the stick, which the ESC now takes as reverse. Lengthen the neutral
// (several 20 ms PWM frames at least) if reverse does not engage.
#define ESC_AUTO_REVERSE_MIN_BRAKE_MS 400
#define ESC_AUTO_REVERSE_NEUTRAL_MS 100

// A sensorless brushless motor cannot be started gently: below a certain push the ESC
// never locks onto the rotor and the shaft only rocks. So whenever the pulse leaves
// the neutral band to drive a car estimated to be standing still, the car first sends
// at least ESC_START_KICK_PER_MILLE of the travel for ESC_START_KICK_MS, then settles
// to what the stick asks for — a running motor holds a lower speed than it can start
// at. A car still rolling is not kicked. The kick ignores the drive mode's cap for
// that moment: a start gentler than this does not turn the motor at all. Raise either
// value if the shaft still rocks at low stick; lower them if the car lurches when
// pulling away.
#define ESC_START_KICK_PER_MILLE 250
#define ESC_START_KICK_MS 250
