#pragma once
#include <stdint.h>
#include "config/LinkDiscoveryConfig.h"

// The rendezvous channel is LINK_DISCOVERY_CHANNEL (config/LinkDiscoveryConfig.h) —
// used for the startup handshake and for every later re-discovery, so both boards
// always look in the same one place.

// ── Transmitter side ──────────────────────────────────────────────────────────

// Switch to LINK_DISCOVERY_CHANNEL and set up the broadcast peer. Call after initEspNow().
void initChannelBroadcast();

// Send one channel advertisement packet. Call repeatedly in a loop.
void sendChannelAdvertisement(uint8_t channel);

// Remove the broadcast peer and finish the handshake phase.
void stopChannelBroadcast();

// ── Receiver side ─────────────────────────────────────────────────────────────

// Switch to LINK_DISCOVERY_CHANNEL and block until a channel advertisement is received from
// expectedTransmitterMac, then return the advertised channel. The radio is left on the
// discovery channel. There is no timeout: until the transmitter is heard there is no
// operational channel to fall back to, so the receiver camps here indefinitely (vehicle
// stays neutral). Packets from other senders are ignored.
uint8_t waitForChannelAdvertisement(const uint8_t* expectedTransmitterMac);

// Returns true if (data, len) is a channel advertisement from expectedMac naming a
// real channel, writing it to *outChannel. No allocation, no Serial, so it can be
// called directly from an ESP-NOW receive callback — used for runtime channel resync
// (see ReceiverLinkRecovery). A null expectedMac accepts any sender.
bool tryParseChannelAdvertisement(const uint8_t* mac, const uint8_t* data, int len,
                                  const uint8_t* expectedMac, uint8_t* outChannel);
