#include "ChannelAdvertiser.h"
#include <esp_now.h>
#include <Arduino.h>
#include "comm/ChannelScanner.h"
#include <config/WifiConfig.h>
#include <drivers/debug/DebugLogger.h>
#include <drivers/debug/StatusLedDriver.h>
#include "drivers/radio/EspNowDriver.h"

static constexpr uint8_t ADVERTISEMENT_MAGIC = 0xCA;
static constexpr uint8_t BROADCAST_MAC[MAC_ADDRESS_LENGTH] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// While camping on the rendezvous channel for the transmitter, re-log at this
// cadence so the serial console shows the receiver is alive and still waiting.
static constexpr unsigned long WAITING_LOG_INTERVAL_MS = 2000;
static constexpr unsigned long ADVERTISEMENT_POLL_INTERVAL_MS = 50;

struct ChannelAdvertisementPacket {
    uint8_t magic;
    uint8_t channel;
};
static_assert(sizeof(ChannelAdvertisementPacket) == 2, "ChannelAdvertisementPacket wire size changed");

// ── Transmitter side ──────────────────────────────────────────────────────────

void initChannelBroadcast() {
    applyWifiChannel(LINK_DISCOVERY_CHANNEL);

    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, BROADCAST_MAC, MAC_ADDRESS_LENGTH);
    peer.channel = LINK_DISCOVERY_CHANNEL;
    peer.ifidx = WIFI_IF_STA;
    esp_now_add_peer(&peer);
}

void sendChannelAdvertisement(uint8_t channel) {
    ChannelAdvertisementPacket advertisement = {ADVERTISEMENT_MAGIC, channel};
    sendFrame(BROADCAST_MAC, reinterpret_cast<const uint8_t*>(&advertisement), sizeof(advertisement));
}

void stopChannelBroadcast() {
    esp_now_del_peer(BROADCAST_MAC);
}

// ── Receiver side ─────────────────────────────────────────────────────────────

static portMUX_TYPE advertisementMux = portMUX_INITIALIZER_UNLOCKED;
static volatile uint8_t receivedChannel = 0;
static volatile bool advertisementReceived = false;
static const uint8_t* expectedAdvertisementMac = nullptr;

bool tryParseChannelAdvertisement(const uint8_t* mac, const uint8_t* data, int len,
                                  const uint8_t* expectedMac, uint8_t* outChannel) {
    if (len != static_cast<int>(sizeof(ChannelAdvertisementPacket))) return false;
    if (expectedMac && memcmp(mac, expectedMac, MAC_ADDRESS_LENGTH) != 0) return false;
    const ChannelAdvertisementPacket* advertisement = reinterpret_cast<const ChannelAdvertisementPacket*>(data);
    if (advertisement->magic != ADVERTISEMENT_MAGIC) return false;
    // A broadcast cannot be encrypted, so this is the one frame anyone can forge.
    if (advertisement->channel < 1 || advertisement->channel > WIFI_2GHZ_CHANNEL_COUNT) return false;
    if (outChannel) *outChannel = advertisement->channel;
    return true;
}

static void onAdvertisementPacket(const uint8_t* mac, const uint8_t* data, int len) {
    uint8_t channel = 0;
    if (!tryParseChannelAdvertisement(mac, data, len, expectedAdvertisementMac, &channel)) return;
    portENTER_CRITICAL(&advertisementMux);
    receivedChannel = channel;
    advertisementReceived = true;
    portEXIT_CRITICAL(&advertisementMux);
}

static void armAdvertisementListener(const uint8_t* expectedTransmitterMac) {
    applyWifiChannel(LINK_DISCOVERY_CHANNEL);

    portENTER_CRITICAL(&advertisementMux);
    receivedChannel = 0;
    advertisementReceived = false;
    expectedAdvertisementMac = expectedTransmitterMac;
    portEXIT_CRITICAL(&advertisementMux);

    esp_now_register_recv_cb(onAdvertisementPacket);
    debugLogger.logf("[ADVERT] Listening on ch %d for transmitter", LINK_DISCOVERY_CHANNEL);
}

static bool takeAdvertisedChannel(uint8_t& channel) {
    portENTER_CRITICAL(&advertisementMux);
    const bool received = advertisementReceived;
    channel = receivedChannel;
    portEXIT_CRITICAL(&advertisementMux);
    return received;
}

uint8_t waitForChannelAdvertisement(const uint8_t* expectedTransmitterMac) {
    armAdvertisementListener(expectedTransmitterMac);

    // No operational channel exists until the transmitter announces one, so there is
    // nothing sensible to fall back to — camp on the rendezvous channel and wait as
    // long as it takes. The transmitter re-advertises on every boot, so whenever it
    // powers on the receiver hears it here. The vehicle stays safely neutral meanwhile.
    uint8_t channel = 0;
    unsigned long lastWaitingLog = millis();
    while (!takeAdvertisedChannel(channel)) {
        if (millis() - lastWaitingLog >= WAITING_LOG_INTERVAL_MS) {
            lastWaitingLog = millis();
            debugLogger.logSamplef("[ADVERT] Still waiting on ch %d for transmitter...",
                                   LINK_DISCOVERY_CHANNEL);
        }
        updateStatusLed(); // this wait blocks setup(); keep the status blink animating
        delay(ADVERTISEMENT_POLL_INTERVAL_MS);
    }

    esp_now_unregister_recv_cb();
    debugLogger.logf("[ADVERT] Transmitter advertises channel %d", channel);
    return channel;
}
