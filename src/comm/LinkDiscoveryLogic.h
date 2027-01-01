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
static_assert(LINK_LAST_CHANNEL_HOLD_MS >= LINK_DISCOVERY_CAMP_AFTER_MS,
              "the car must still be visiting the discovery channel's alternative when "
              "the transmitter stops doing so, never the other way round");
static_assert(LINK_DISCOVERY_COMMAND_WAIT_MS >= 3 * COMMAND_HEARTBEAT_INTERVAL_MS,
              "the car must wait long enough after an advertisement to hear a heartbeat "
              "even when two in a row are lost");
static_assert(LINK_DISCOVERY_COMMAND_WAIT_MS < LINK_DISCOVERY_ALTERNATE_MS,
              "the wait for a command must end inside the car's discovery window");

static_assert(LINK_DISCOVERY_ADVERTISE_MS + LINK_DISCOVERY_FIRST_COMMAND_MARGIN_MS > LINK_DISCOVERY_ALTERNATE_AFTER_MS,
              "the grace after joining an advertised channel must be positive");

// Which channel a board should be on right now.
enum class LinkChannelPhase : uint8_t { Operational, Discovery };

// The two boards use different windows on purpose: the transmitter's discovery
// window spans a whole receiver cycle, so overlap is guaranteed rather than lucky.
struct LinkDiscoveryWindows {
    unsigned long discoveryMs;
    unsigned long operationalMs;
    unsigned long campAfterMs;
};

constexpr LinkDiscoveryWindows TRANSMITTER_DISCOVERY_WINDOWS{LINK_DISCOVERY_ADVERTISE_MS,
                                                             LINK_DISCOVERY_ALTERNATE_MS,
                                                             LINK_DISCOVERY_CAMP_AFTER_MS};
constexpr LinkDiscoveryWindows RECEIVER_DISCOVERY_WINDOWS{LINK_DISCOVERY_ALTERNATE_MS,
                                                          LINK_DISCOVERY_ALTERNATE_MS,
                                                          LINK_LAST_CHANNEL_HOLD_MS};

// Decides the phase from how long the board has been without traffic and how long it
// has held its current phase:
//   * inside ALTERNATE_AFTER — the link is merely quiet, stay operational;
//   * past this board's campAfterMs — camp on discovery and never leave;
//   * between the two — alternate on this board's windows.
inline LinkChannelPhase getNextLinkChannelPhase(LinkChannelPhase current, unsigned long silentMs,
                                                unsigned long phaseElapsedMs,
                                                const LinkDiscoveryWindows& windows) {
    if (silentMs < LINK_DISCOVERY_ALTERNATE_AFTER_MS) return LinkChannelPhase::Operational;
    if (silentMs >= windows.campAfterMs) return LinkChannelPhase::Discovery;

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
// wait afresh, and the first LINK_DISCOVERY_JOIN_GRACE_MS there are not silence at
// all: the transmitter is still finishing its advertisement window.
inline unsigned long computeSilenceForChannelSchedule(unsigned long sinceLastCommandMs,
                                                      unsigned long sinceJoinedChannelMs) {
    const bool commandHeardSinceJoining = sinceLastCommandMs < sinceJoinedChannelMs;
    if (commandHeardSinceJoining) return sinceLastCommandMs;
    if (sinceJoinedChannelMs < LINK_DISCOVERY_JOIN_GRACE_MS) return 0;
    return sinceJoinedChannelMs - LINK_DISCOVERY_JOIN_GRACE_MS;
}

// A car that starts up knowing only the channel it last served has no link to wait
// out: it is searching from its first moment, and goes on until a command arrives.
inline unsigned long computeSilenceWhileSearchingFromStart(unsigned long sinceLastCommandMs,
                                                           unsigned long sinceStartMs) {
    const bool commandHeardSinceStart = sinceLastCommandMs < sinceStartMs;
    if (commandHeardSinceStart) return sinceLastCommandMs;
    return LINK_DISCOVERY_ALTERNATE_AFTER_MS + sinceStartMs;
}

// A channel advertisement is only for a car that has lost its transmitter. While
// commands are arriving on the operational channel the car is where it should be, and
// obeying a stray or forged advertisement would take it off a working link. On the
// discovery channel the advertisement is always wanted: a searching transmitter sends
// commands there too, and the car must still learn which channel to follow it to.
inline bool shouldHeedAdvertisement(LinkChannelPhase carPhase, bool everHeardCommand,
                                    unsigned long sinceLastCommandMs) {
    if (carPhase == LinkChannelPhase::Discovery) return true;
    return !everHeardCommand || sinceLastCommandMs > COMMAND_LOSS_TIMEOUT_MS;
}
