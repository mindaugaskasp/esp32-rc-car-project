#pragma once

#include <stdint.h>
#include "config/LinkDiscoveryConfig.h"
#include "config/LinkHealthConfig.h"

static_assert(LINK_DISCOVERY_ADVERTISE_MS > 2 * LINK_DISCOVERY_ALTERNATE_MS,
              "the transmitter's advertisement window must span a full receiver "
              "alternation cycle, or the two boards can alternate in antiphase and "
              "never overlap");
static_assert(LINK_DISCOVERY_CAMP_AFTER_MS > LINK_DISCOVERY_ALTERNATE_AFTER_MS,
              "camping on the discovery channel must come after alternating, not before");
static_assert(LINK_DISCOVERY_COMMAND_WAIT_MS >= 3 * COMMAND_HEARTBEAT_INTERVAL_MS,
              "the car must wait long enough after an advertisement to hear a heartbeat "
              "even when two in a row are lost");
static_assert(LINK_DISCOVERY_COMMAND_WAIT_MS < LINK_DISCOVERY_ALTERNATE_MS,
              "the wait for a command must end inside the car's discovery window");

// Which channel a board should be on right now.
enum class LinkChannelPhase : uint8_t { Operational, Discovery };

// The two boards use different windows on purpose: the transmitter's discovery
// window spans a whole receiver cycle, so overlap is guaranteed rather than lucky.
struct LinkDiscoveryWindows {
    unsigned long discoveryMs;
    unsigned long operationalMs;
};

constexpr LinkDiscoveryWindows TRANSMITTER_DISCOVERY_WINDOWS{LINK_DISCOVERY_ADVERTISE_MS,
                                                             LINK_DISCOVERY_ALTERNATE_MS};
constexpr LinkDiscoveryWindows RECEIVER_DISCOVERY_WINDOWS{LINK_DISCOVERY_ALTERNATE_MS,
                                                          LINK_DISCOVERY_ALTERNATE_MS};

// Decides the phase from how long the board has been without traffic and how long it
// has held its current phase:
//   * inside ALTERNATE_AFTER — the link is merely quiet, stay operational;
//   * past CAMP_AFTER — camp on discovery and never leave;
//   * between the two — alternate on this board's windows.
inline LinkChannelPhase nextLinkChannelPhase(LinkChannelPhase current, unsigned long silentMs,
                                             unsigned long phaseElapsedMs,
                                             const LinkDiscoveryWindows& windows) {
    if (silentMs < LINK_DISCOVERY_ALTERNATE_AFTER_MS) return LinkChannelPhase::Operational;
    if (silentMs >= LINK_DISCOVERY_CAMP_AFTER_MS) return LinkChannelPhase::Discovery;

    const bool onDiscovery = current == LinkChannelPhase::Discovery;
    const unsigned long windowMs = onDiscovery ? windows.discoveryMs : windows.operationalMs;
    if (phaseElapsedMs < windowMs) return current;
    return onDiscovery ? LinkChannelPhase::Operational : LinkChannelPhase::Discovery;
}

// The car heard an advertisement and is waiting on the discovery channel. It leaves
// for the advertised channel as soon as a command has arrived there, or once the wait
// has run out with none.
inline bool shouldJoinAdvertisedChannel(bool commandHeardSinceAdvertisement,
                                        unsigned long sinceAdvertisementMs) {
    return commandHeardSinceAdvertisement || sinceAdvertisementMs >= LINK_DISCOVERY_COMMAND_WAIT_MS;
}

// Silence as the channel schedule judges it. Joining an advertised channel starts the
// wait afresh, so the car gives the transmitter a full ALTERNATE_AFTER to show up
// there before it goes looking again.
inline unsigned long silenceForChannelSchedule(unsigned long sinceLastCommandMs,
                                               unsigned long sinceJoinedChannelMs) {
    return sinceLastCommandMs < sinceJoinedChannelMs ? sinceLastCommandMs : sinceJoinedChannelMs;
}
