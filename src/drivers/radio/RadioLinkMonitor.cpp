#include "RadioLinkMonitor.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include <Arduino.h>
#include <esp_now.h>
#include <esp_wifi.h>

static constexpr uint8_t BROADCAST_ADDRESS_BYTE = 0xFF;
// Offset of the sender's address in an 802.11 management frame header.
static constexpr int FRAME_SOURCE_ADDRESS_OFFSET = 10;

static portMUX_TYPE statsMux = portMUX_INITIALIZER_UNLOCKED;
static RadioDeliveryStats deliveryStats = {0, 0};
static unsigned long lastDeliveredAtMs = 0;
static bool everDelivered = false;
static bool countsUndeliveredFrames = true;

struct PeerSignal {
    int8_t latestDbm;
    int8_t noiseFloorDbm;
    unsigned long heardAtMs;
    bool everHeard;
    int8_t windowLowestDbm;
    int32_t windowSumDbm;
    uint32_t windowFrameCount;
};

static uint8_t capturedPeerMac[MAC_ADDRESS_LENGTH] = {};
static PeerSignal peerSignal = {};
// Written only by the capture callback, so it needs no lock of its own.
static volatile uint32_t inspectedFrameCount = 0;

// A broadcast is never acknowledged, so its "success" says nothing about the peer.
static bool isBroadcastAddress(const uint8_t* mac) {
    for (uint8_t index = 0; index < MAC_ADDRESS_LENGTH; index++) {
        if (mac[index] != BROADCAST_ADDRESS_BYTE) return false;
    }
    return true;
}

// Runs in the WiFi task: counters only, no logging.
static void onFrameSent(const uint8_t* mac, esp_now_send_status_t status) {
    if (isBroadcastAddress(mac)) return;
    const unsigned long now = millis();
    portENTER_CRITICAL(&statsMux);
    if (status == ESP_NOW_SEND_SUCCESS) {
        deliveryStats.deliveredCount++;
        lastDeliveredAtMs = now;
        everDelivered = true;
    } else if (countsUndeliveredFrames) {
        deliveryStats.undeliveredCount++;
    }
    portEXIT_CRITICAL(&statsMux);
}

void initRadioLinkMonitor() {
    esp_now_register_send_cb(onFrameSent);
}

RadioDeliveryStats getRadioDeliveryStats() {
    portENTER_CRITICAL(&statsMux);
    const RadioDeliveryStats snapshot = deliveryStats;
    portEXIT_CRITICAL(&statsMux);
    return snapshot;
}

void setUndeliveredFrameCounting(bool enabled) {
    portENTER_CRITICAL(&statsMux);
    countsUndeliveredFrames = enabled;
    portEXIT_CRITICAL(&statsMux);
}

unsigned long getMillisSinceLastDeliveredFrame() {
    portENTER_CRITICAL(&statsMux);
    const bool delivered = everDelivered;
    const unsigned long deliveredAt = lastDeliveredAtMs;
    portEXIT_CRITICAL(&statsMux);
    return delivered ? millis() - deliveredAt : UINT32_MAX;
}

static void notePeerFrame(int8_t signalDbm, int8_t noiseFloorDbm) {
    const unsigned long now = millis();
    portENTER_CRITICAL(&statsMux);
    peerSignal.latestDbm = signalDbm;
    peerSignal.noiseFloorDbm = noiseFloorDbm;
    peerSignal.heardAtMs = now;
    peerSignal.everHeard = true;
    if (peerSignal.windowFrameCount == 0 || signalDbm < peerSignal.windowLowestDbm) {
        peerSignal.windowLowestDbm = signalDbm;
    }
    peerSignal.windowSumDbm += signalDbm;
    peerSignal.windowFrameCount++;
    portEXIT_CRITICAL(&statsMux);
}

// Runs in the WiFi task for every management frame on the channel, beacons included,
// so a frame from anyone but the peer costs one comparison and one increment.
// cppcheck-suppress constParameterCallback ; the signature is fixed by esp_wifi_set_promiscuous_rx_cb
static void onPromiscuousFrame(void* buffer, wifi_promiscuous_pkt_type_t frameType) {
    if (frameType != WIFI_PKT_MGMT) return;
    inspectedFrameCount = inspectedFrameCount + 1;
    const wifi_promiscuous_pkt_t* frame = static_cast<const wifi_promiscuous_pkt_t*>(buffer);
    if (memcmp(frame->payload + FRAME_SOURCE_ADDRESS_OFFSET, capturedPeerMac, MAC_ADDRESS_LENGTH) != 0) {
        return;
    }
    notePeerFrame(static_cast<int8_t>(frame->rx_ctrl.rssi), static_cast<int8_t>(frame->rx_ctrl.noise_floor));
}

void capturePeerSignalStrength(const uint8_t* peerMac) {
    memcpy(capturedPeerMac, peerMac, MAC_ADDRESS_LENGTH);
    const wifi_promiscuous_filter_t managementFramesOnly = {WIFI_PROMIS_FILTER_MASK_MGMT};
    esp_wifi_set_promiscuous_filter(&managementFramesOnly);
    esp_wifi_set_promiscuous_rx_cb(onPromiscuousFrame);
    esp_wifi_set_promiscuous(true);
}

static PeerSignal getPeerSignalSnapshot() {
    portENTER_CRITICAL(&statsMux);
    const PeerSignal snapshot = peerSignal;
    portEXIT_CRITICAL(&statsMux);
    return snapshot;
}

// millis() is read after the snapshot: a frame stamped later than an earlier reading
// would make the subtraction wrap and look like a peer silent for weeks.
static bool isPeerSignalCurrent(const PeerSignal& signal) {
    return signal.everHeard && millis() - signal.heardAtMs < LINK_SILENCE_TIMEOUT_MS;
}

int8_t getPeerSignalStrengthDbm() {
    const PeerSignal signal = getPeerSignalSnapshot();
    return isPeerSignalCurrent(signal) ? signal.latestDbm : 0;
}

int8_t getPeerNoiseFloorDbm() {
    const PeerSignal signal = getPeerSignalSnapshot();
    return isPeerSignalCurrent(signal) ? signal.noiseFloorDbm : 0;
}

PeerSignalWindow takePeerSignalWindow() {
    static uint32_t inspectedFrameCountAtLastTake = 0;
    portENTER_CRITICAL(&statsMux);
    const PeerSignal signal = peerSignal;
    peerSignal.windowSumDbm = 0;
    peerSignal.windowFrameCount = 0;
    portEXIT_CRITICAL(&statsMux);

    const uint32_t inspectedNow = inspectedFrameCount;
    PeerSignalWindow window = {0, 0, inspectedNow - inspectedFrameCountAtLastTake};
    inspectedFrameCountAtLastTake = inspectedNow;
    if (signal.windowFrameCount == 0) return window;
    window.averageDbm = static_cast<int8_t>(signal.windowSumDbm / static_cast<int32_t>(signal.windowFrameCount));
    window.lowestDbm = signal.windowLowestDbm;
    return window;
}
