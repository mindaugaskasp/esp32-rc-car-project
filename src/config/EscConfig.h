#pragma once

// ESC (throttle) output tuning. The ESC PWM endpoints themselves live in
// drivers/esc/EscLogic.h (they are pure computation constants); this file holds the
// output-side tuning knobs. Kept as #define for native-test / Arduino parity.

// Minimum µs change before writing a new speed command to the ESC: about three steps
// of the PWM timer (ACTUATOR_PWM_TIMER_BITS), far inside any ESC's own dead band.
#define ESC_DEADBAND_MICROS 4

// Set to true if Y-up reverses the motor instead of driving forward.
// When enabled the ESC output is mirrored around neutral so Y-up = forward.
// NOTE: this only mirrors the ESC output. JOY_INVERT_Y (JoystickConfig.h) flips
// the raw axis — do not enable both for the throttle axis or they cancel out.
#define THROTTLE_INVERT false

// Pulse repeat rate. 50 Hz is what every ESC accepts; raise only for an ESC whose
// manual allows it.
#define ESC_PWM_FREQUENCY_HZ 50

// How fast the pulse may move AWAY from neutral, so a flicked stick reaches the ESC
// as a short ramp rather than a step that jolts the drivetrain. 3 us/ms crosses the
// whole 400 us from neutral to full throttle in about 130 ms. Moving back toward
// neutral is never limited: letting go or braking takes effect at once.
#define ESC_RAMP_MICROS_PER_MS 3

// The ESC runs in forward / brake / reverse mode: after driving forward, a reverse
// pulse only brakes, and reverse engages once the ESC has seen neutral again. The car
// does that for the driver — with the stick held in reverse it brakes for
// ESC_AUTO_REVERSE_BRAKE_MS, drops to neutral for ESC_AUTO_REVERSE_NEUTRAL_MS, then
// re-applies the stick, which the ESC now takes as reverse. Lengthen the brake if the
// car is still rolling when reverse cuts in; lengthen the neutral (several 20 ms PWM
// frames at least) if reverse does not engage.
#define ESC_AUTO_REVERSE_BRAKE_MS 400
#define ESC_AUTO_REVERSE_NEUTRAL_MS 100

// A sensorless brushless motor cannot be started gently: below a certain push the ESC
// never locks onto the rotor and the shaft only rocks. So whenever the pulse leaves
// neutral to drive, the car first sends at least ESC_START_KICK_PER_MILLE of the
// travel for ESC_START_KICK_MS, then settles to what the stick asks for — a running
// motor holds a lower speed than it can start at. The kick ignores the drive mode's
// cap for that moment. Raise either value if the shaft still rocks at low stick;
// lower them if the car lurches when pulling away.
#define ESC_START_KICK_PER_MILLE 150
#define ESC_START_KICK_MS 150
