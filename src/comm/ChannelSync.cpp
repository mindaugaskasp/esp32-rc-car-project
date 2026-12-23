#include "ChannelSync.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"
#include "ui/WifiScanScreen.h"
#include "comm/ChannelScanner.h"
#include "comm/ChannelAdvertiser.h"
#include "comm/LinkDiscoveryLogic.h"
#include <Arduino.h>

// Boot handshake window: how long the transmitter advertises before dropping to its
// operational channel. Short, because the remote is unusable while it lasts — a
// receiver that misses it is picked up by updateChannelReadvertise() below, which
// returns to the discovery channel once the link is clearly down.
static constexpr unsigned long CHANNEL_BROADCAST_MS = 3000;
static constexpr unsigned long CHANNEL_BROADCAST_INTERVAL_MS = 200;

ChannelScanResult scanChannel() {
    // Scan for the least congested 2.4GHz channel (runs before ESP-NOW init).
    return scanForBestChannel([]() {
        wifiScanScreen.showScanning();
    });
}

void broadcastChannelToReceiver(const ChannelScanResult& scanResult) {
    // Broadcast the chosen channel on LINK_DISCOVERY_CHANNEL so the receiver can sync.
    // Display scan results while broadcasting — both happen simultaneously.
    initChannelBroadcast();
    unsigned long scanShownAt = millis();
    while (millis() - scanShownAt < CHANNEL_BROADCAST_MS) {
        sendChannelAdvertisement(scanResult.bestChannel);
        int secsLeft = static_cast<int>((CHANNEL_BROADCAST_MS - (millis() - scanShownAt)) / 1000);
        wifiScanScreen.showResult(scanResult, secsLeft, /*broadcasting=*/true);
        if (readButton(STEERING_SW_PIN)) break; // let the user skip the wait
        delay(CHANNEL_BROADCAST_INTERVAL_MS);
    }
    stopChannelBroadcast();
}

// Both boards run the same two-phase fallback (comm/LinkDiscoveryLogic.h): alternate
// with the operational channel while the link has only just dropped, then camp on the
// discovery channel once it is clearly gone. Camping is what lets a receiver powered
// on long after the transmitter still find it — the transmitter is sitting on the
// rendezvous channel advertising, not cycling away from it.
void updateChannelReadvertise(unsigned long now, uint8_t operationalChannel, bool carHeard) {
    static unsigned long lastHeardMs = 0;
    static unsigned long phaseStartedMs = 0;
    static LinkChannelPhase phase = LinkChannelPhase::Operational;

    if (lastHeardMs == 0 || carHeard) lastHeardMs = now;

    const LinkChannelPhase wanted = nextLinkChannelPhase(phase, now - lastHeardMs,
                                                         now - phaseStartedMs,
                                                         TRANSMITTER_DISCOVERY_WINDOWS);
    if (wanted != phase) {
        phase = wanted;
        phaseStartedMs = now;
        if (phase == LinkChannelPhase::Discovery) {
            initChannelBroadcast(); // also hops the radio to LINK_DISCOVERY_CHANNEL
        } else {
            stopChannelBroadcast();
            applyWifiChannel(operationalChannel);
        }
    }

    // Advertise for as long as we are on the discovery channel, including the whole
    // camped phase — the receiver may start listening at any moment. Paced rather than
    // every tick: the discovery channel is shared with ordinary WiFi, and flooding it
    // only raises the odds of colliding with the one advertisement the car needs.
    static unsigned long lastAdvertisedMs = 0;
    if (phase != LinkChannelPhase::Discovery) return;
    if (now - lastAdvertisedMs < CHANNEL_BROADCAST_INTERVAL_MS) return;
    lastAdvertisedMs = now;
    sendChannelAdvertisement(operationalChannel);
}
