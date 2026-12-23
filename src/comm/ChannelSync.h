#pragma once
#include <stdint.h>

// Call every loop() tick with the operational channel and whether the car was heard.
// Runs the shared two-phase fallback in comm/LinkDiscoveryLogic.h so a receiver that
// booted late, moved channel, or lost sync finds us again without the transmitter
// being rebooted: first alternating with the operational channel, then camping on
// LINK_DISCOVERY_CHANNEL and advertising there for as long as the link stays down.
// Commands keep going out throughout; the car's acknowledgement of one on the
// discovery channel is what brings both boards back. Non-blocking.
void updateChannelReadvertise(unsigned long now, uint8_t operationalChannel, bool carHeard);
