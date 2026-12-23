#pragma once

// The timing contract of the command link. Both boards read it, so a value changed
// here means reflashing BOTH. Kept as #define for native-test / Arduino parity.

// How often the transmitter repeats a neutral command while nothing else is being
// sent, so the car can tell an idle stick from a lost link.
#define COMMAND_HEARTBEAT_INTERVAL_MS 50

// Silence after which the car holds the ESC at neutral, centres the steering and
// demands re-arming. The car keeps its last throttle for this long, so it is the
// distance travelled blind: about 2 m at 30 km/h.
#define COMMAND_LOSS_TIMEOUT_MS 250

// Three heartbeats must fit inside the timeout: with fewer, a single lost frame trips
// the failsafe at idle, and a throttle pushed before re-arming completes is ignored
// until the stick is brought back to centre.
static_assert(COMMAND_LOSS_TIMEOUT_MS >= 3 * COMMAND_HEARTBEAT_INTERVAL_MS,
              "the idle heartbeat must fit three times inside the command-loss timeout");

// How often the car reports telemetry while it is hearing commands. Decoupled from
// the command rate so replies do not compete with commands for the channel.
#define TELEMETRY_INTERVAL_MS 100

// When the transmitter should call the car's link down. One fact, one place: the
// status LED and the dashboard's LINK LOST screen both read it, so the light and the
// screen can never disagree about the same link.
#define LINK_SILENCE_TIMEOUT_MS 1000

static_assert(LINK_SILENCE_TIMEOUT_MS >= 3 * TELEMETRY_INTERVAL_MS,
              "telemetry silence must outlast a few lost reports before the link is called down");

// How long a wrong-size or wrong-version packet keeps the protocol-mismatch
// indication up after it was last seen.
#define PROTOCOL_MISMATCH_HOLD_MS 2000

// Share of commands the radio could not deliver over one health window at which the
// remote says the channel has gone bad.
#define LINK_LOSS_WARNING_PERCENT 20

#define STATUS_BLINK_PERIOD_MS 250
