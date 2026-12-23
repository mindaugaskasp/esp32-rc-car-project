#pragma once

// Serial logging gates — set to false to silence subsystem logs over USB. These
// stay compile-time flags, independent of the transmitter's runtime DEBUG switch:
// DEBUG_JOYSTICK_TO_SERIAL logs raw stick reads on the transmitter, and
// DEBUG_ESC_TO_SERIAL logs ESC output micros on the headless receiver — which has
// neither a screen nor a physical switch, so a compile-time gate is all it needs.
// Both print on every command, so they are bench aids: leave them off for driving.
#define DEBUG_JOYSTICK_TO_SERIAL false
#define DEBUG_ESC_TO_SERIAL false

// Logs the raw stick readings on EVERY loop tick, bypassing the send gate that
// normally suppresses an idle stick. A bench instrument for catching transients a
// sent-only log cannot see — an intermittent wire shows as an excursion here while
// the gate stays quiet. Costs an extra ADC burst per tick and a busy UART, so it is
// for diagnosis, not for flying.
#define DEBUG_RAW_STICKS_EVERY_TICK false

// Logs the navigation button on the transmitter: both the raw press/release edges
// and the gesture the recogniser made of them. A bench aid for correlating what the
// button did with what the car did — the edges give the exact moment of contact,
// which a gesture alone cannot, since a tap is only reported after its double-tap
// window closes. Printed but not kept in the retained session log. Transmitter-only;
// the car has no button.
#define DEBUG_NAVIGATION_TO_SERIAL true

// Periodic readout of the remote's OWN pack voltage on the transmitter console —
// the same value the dashboard shows. Its purpose is trimming
// BATTERY_CALIBRATION_PER_MILLE (BatteryConfig.h) against a multimeter without
// watching the screen. Transmitter-only: the receiver already echoes its pack
// voltage in every telemetry frame.
#define DEBUG_BATTERY_TO_SERIAL true

// Time between [BATT] lines. Deliberately well above BATTERY_SAMPLE_INTERVAL_MS so the
// log stays readable while the smoothed value still moves between lines; drop it
// while actively trimming the divider.
#define DEBUG_BATTERY_LOG_INTERVAL_MS 5000

// Per-packet trace on the ESP-NOW hot path (receiver command receipt + telemetry
// echo, transmitter telemetry receipt). MUST stay false during normal operation:
// these run on every packet, and at the full command rate they fill the serial
// transmit buffer faster than the 115200 UART drains it, after which every print
// blocks the loop and delays BOTH the servo and ESC. On the transmitter this is the
// compile-time default for the runtime trace toggle (flip it in the Debug menu
// for a short bench window); on the headless receiver it is the compile-time gate.
#define DEBUG_PACKET_TRACE false

// Time between the link health summaries each board prints: delivery counts, signal
// strength, failsafe trips. Also the window over which their "+N", lowest and longest
// figures are taken. This is the routine record of how the link is doing; per-packet
// lines are for the bench.
#define HEALTH_LOG_INTERVAL_MS 5000

// Minimum time between repeated [JOY] log lines, so the serial
// monitor stays readable instead of scrolling by every ~20-100ms. Raise this
// for an even slower feed while eyeballing wiring/calibration values.
#define DEBUG_LOG_MIN_INTERVAL_MS 0

// Forces the transmitter's runtime DEBUG mode on without the physical switch on
// DEBUG_MODE_SWITCH_PIN, for bench work on a board where that switch is not wired.
// The switch still turns it on; this only removes the requirement. Set false to put
// the switch back in sole control.
#define DEBUG_MODE_FORCE_ON true

// Dwell time per rotating dashboard link-stat (latency / loss / jitter) shown in
// the battery row while the transmitter's physical DEBUG switch is ON (see
// DEBUG_MODE_SWITCH_PIN in config/controller/Esp32PinsTransmitter.h).
#define DASHBOARD_STAT_DWELL_MS 2500

// How long setup() waits after opening the port for a serial monitor to attach, so the
// first lines of the boot are not lost.
#define SERIAL_MONITOR_CONNECT_MS 500

// Without a transmit buffer a print blocks until its bytes fit in the UART's
// 128-byte FIFO — about 10 ms for a long line at 115200 baud, inside the control
// loop. Must be set before Serial.begin().
#define SERIAL_TRANSMIT_BUFFER_BYTES 2048
