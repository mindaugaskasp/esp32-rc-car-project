#pragma once

// The rendezvous contract both boards obey while the link is down. Every value here
// is shared by the transmitter's re-advertise cycle (comm/ChannelSync.cpp) and the
// receiver's resync cycle (comm/ReceiverLinkRecovery.cpp): fork one and the two
// boards hunt for each other on incompatible schedules. Reflash BOTH boards when any
// of these change. Kept as #define for native-test / Arduino parity — see CLAUDE.md.

// The channel both boards fall back to when they have no working link. Never scanned
// for and never negotiated — it is the one place each board knows the other will
// eventually look, which is what lets them meet after being powered on separately.
#define LINK_DISCOVERY_CHANNEL 1

// Phase 1, brief loss. Each board alternates between its operational channel and the
// discovery channel, so a peer that has only gone quiet for a moment is picked back
// up without either board abandoning the channel it serves on. Starting this late
// means the receiver's packet-loss failsafe has already neutralised the ESC, so
// leaving the operational channel costs nothing.
#define LINK_DISCOVERY_ALTERNATE_AFTER_MS 3000
#define LINK_DISCOVERY_ALTERNATE_MS 1500

// The transmitter's advertisement window, at boot and in every later re-discovery. It
// MUST span a whole receiver alternation cycle (2 x LINK_DISCOVERY_ALTERNATE_MS), or
// the two boards can alternate in antiphase and never overlap — asserted in
// comm/LinkDiscoveryLogic.h.
#define LINK_DISCOVERY_ADVERTISE_MS 3500

// From the end of a boot advertisement window to the transmitter's first command on
// its operational channel: screen redraws and link start-up, with room to spare.
#define LINK_DISCOVERY_FIRST_COMMAND_MARGIN_MS 1000

// A car that joins an advertised channel gets there while the transmitter is still
// advertising. For this long after joining, hearing nothing is expected and does not
// count as silence, so the car is still listening when the window closes and the
// first command arrives. Derived so that silence can reach
// LINK_DISCOVERY_ALTERNATE_AFTER_MS only after the window and its margin have passed.
#define LINK_DISCOVERY_JOIN_GRACE_MS \
    (LINK_DISCOVERY_ADVERTISE_MS + LINK_DISCOVERY_FIRST_COMMAND_MARGIN_MS - LINK_DISCOVERY_ALTERNATE_AFTER_MS)

// Spacing of the advertisements inside that window. Paced rather than every tick:
// the discovery channel is shared with ordinary WiFi, and flooding it only raises the
// odds of colliding with the one advertisement the car needs.
#define LINK_DISCOVERY_ADVERTISE_INTERVAL_MS 200

// How long the car stays on the discovery channel after an advertisement, waiting for
// a command there. A transmitter that is searching sends commands alongside its
// advertisements, and the car's acknowledgement of one is what tells it the car is
// found; leaving at once would strand it advertising to nobody. A transmitter that is
// only booting sends none, so after this wait the car goes to the advertised channel
// alone. Must cover several heartbeats — asserted in comm/LinkDiscoveryLogic.h.
#define LINK_DISCOVERY_COMMAND_WAIT_MS 300

// Phase 2, sustained loss. Alternating is abandoned and the board camps on the
// discovery channel — transmitter advertising, receiver listening — until the two
// find each other. The transmitter camps first: a car that is running is on the
// discovery channel at least every other LINK_DISCOVERY_ALTERNATE_MS, so nothing is
// gained by the transmitter going back to a channel the car has not answered on.
#define LINK_DISCOVERY_CAMP_AFTER_MS 20000

// The car camps much later. Until then it keeps returning to the channel it last
// served, so a remote switched off and on again finds it there at once and skips its
// channel scan (app/StartupChannelHandshake.cpp). A board cannot time how long it was
// off, so it is the board left running that lets the old channel lapse.
#define LINK_LAST_CHANNEL_HOLD_MS 120000

// How long a starting remote calls the car on the channel the two last shared before
// it scans for a new one. Covers the car's whole stay on the discovery channel plus
// the time it needs to hear a command once it is back.
#define LINK_LAST_CHANNEL_CALL_MS (LINK_DISCOVERY_ALTERNATE_MS + LINK_DISCOVERY_COMMAND_WAIT_MS)
