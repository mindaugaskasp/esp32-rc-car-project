#include "RadioLinkMonitor.h"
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

static uint8_t capturedPeerMac[MAC_ADDRESS_LENGTH] = {};
static volatile int8_t peerSignalStrengthDbm = 0;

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
    } else {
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

unsigned long millisSinceLastDeliveredFrame() {
    portENTER_CRITICAL(&statsMux);
    const bool delivered = everDelivered;
    const unsigned long deliveredAt = lastDeliveredAtMs;
    portEXIT_CRITICAL(&statsMux);
    return delivered ? millis() - deliveredAt : UINT32_MAX;
}

// Runs in the WiFi task for every management frame on the channel, beacons included,
// so it does nothing but compare an address and store one byte.
// cppcheck-suppress constParameterCallback ; the signature is fixed by esp_wifi_set_promiscuous_rx_cb
static void onPromiscuousFrame(void* buffer, wifi_promiscuous_pkt_type_t frameType) {
    if (frameType != WIFI_PKT_MGMT) return;
    const wifi_promiscuous_pkt_t* frame = static_cast<const wifi_promiscuous_pkt_t*>(buffer);
    if (memcmp(frame->payload + FRAME_SOURCE_ADDRESS_OFFSET, capturedPeerMac, MAC_ADDRESS_LENGTH) != 0) {
        return;
    }
    peerSignalStrengthDbm = static_cast<int8_t>(frame->rx_ctrl.rssi);
}

void capturePeerSignalStrength(const uint8_t* peerMac) {
    memcpy(capturedPeerMac, peerMac, MAC_ADDRESS_LENGTH);
    const wifi_promiscuous_filter_t managementFramesOnly = {WIFI_PROMIS_FILTER_MASK_MGMT};
    esp_wifi_set_promiscuous_filter(&managementFramesOnly);
    esp_wifi_set_promiscuous_rx_cb(onPromiscuousFrame);
    esp_wifi_set_promiscuous(true);
}

int8_t getPeerSignalStrengthDbm() {
    return peerSignalStrengthDbm;
}
