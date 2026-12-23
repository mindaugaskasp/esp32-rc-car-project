#pragma once
#include <stdint.h>

// What the radio itself knows about the link: whether each unicast frame was
// acknowledged by the peer, and how strongly the peer is being received. Both are
// available on either board and neither depends on a reply packet.

struct RadioDeliveryStats {
    uint32_t deliveredCount; // unicast frames the peer acknowledged
    uint32_t undeliveredCount; // unicast frames that exhausted their retries
};

// Call once after esp_now_init().
void initRadioLinkMonitor();

RadioDeliveryStats getRadioDeliveryStats();

// Milliseconds since the peer last acknowledged a frame; a very large value before
// the first acknowledgement.
unsigned long millisSinceLastDeliveredFrame();

// Starts recording the signal strength of frames from this peer. The ESP-NOW receive
// callback of this framework version carries no RSSI, so it is read from the
// promiscuous-mode frame header instead.
void capturePeerSignalStrength(const uint8_t* peerMac);

// 0 until a frame from the captured peer has been seen.
int8_t getPeerSignalStrengthDbm();
