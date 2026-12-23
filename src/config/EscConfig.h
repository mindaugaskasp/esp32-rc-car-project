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
