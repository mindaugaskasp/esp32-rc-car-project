#pragma once

#include <stdint.h>
#include "config/LinkDiscoveryConfig.h"

static_assert(LINK_DISCOVERY_ADVERTISE_MS > 2 * LINK_DISCOVERY_ALTERNATE_MS,
              "the transmitter's advertisement window must span a full receiver "
              "alternation cycle, or the two boards can alternate in antiphase and "
              "never overlap");
static_assert(LINK_DISCOVERY_CAMP_AFTER_MS > LINK_DISCOVERY_ALTERNATE_AFTER_MS,
              "camping on the discovery channel must come after alternating, not before");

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
