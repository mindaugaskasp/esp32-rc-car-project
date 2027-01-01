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

// Off while this board is deliberately away from the peer's channel, where every
// unicast frame fails for a reason that says nothing about signal quality.
void setUndeliveredFrameCounting(bool enabled);

// Milliseconds since the peer last acknowledged a frame; a very large value before
// the first acknowledgement.
unsigned long getMillisSinceLastDeliveredFrame();

// Starts recording the signal strength of frames from this peer. The ESP-NOW receive
// callback of this framework version carries no RSSI, so it is read from the
// promiscuous-mode frame header instead.
void capturePeerSignalStrength(const uint8_t* peerMac);

// 0 until a frame from the captured peer has been seen, and again once the peer has
// been silent for LINK_SILENCE_TIMEOUT_MS.
int8_t getPeerSignalStrengthDbm();

// Receiver noise floor reported with the newest frame from the peer; 0 = unknown.
int8_t getPeerNoiseFloorDbm();

struct PeerSignalWindow {
    int8_t averageDbm; // 0 when no frame from the peer arrived in the window
    int8_t lowestDbm;
    uint32_t inspectedFrameCount; // every management frame on the channel, the cost of capturing
};

// What was received since the previous call.
PeerSignalWindow takePeerSignalWindow();
