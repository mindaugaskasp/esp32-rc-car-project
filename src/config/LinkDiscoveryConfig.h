#pragma once

// The rendezvous contract both boards obey while the link is down. Every value here
// is shared by the transmitter's re-advertise cycle (comm/ChannelSync.cpp) and the
// receiver's resync cycle (comm/VehicleCommandReceiver.cpp): fork one and the two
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

// The transmitter's advertisement window. It MUST span a whole receiver alternation
// cycle (2 x LINK_DISCOVERY_ALTERNATE_MS), or the two boards can alternate in
// antiphase and never overlap — asserted in comm/LinkDiscoveryLogic.h.
#define LINK_DISCOVERY_ADVERTISE_MS 3500

// Phase 2, sustained loss. Alternating is abandoned and both boards camp on the
// discovery channel — transmitter advertising, receiver listening — until they find
// each other. By now nothing useful is on the operational channel: a peer alive
// there would have been heard during phase 1.
#define LINK_DISCOVERY_CAMP_AFTER_MS 20000
