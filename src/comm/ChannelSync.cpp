#include "ChannelSync.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"
#include "ui/WifiScanScreen.h"
#include "comm/ChannelScanner.h"
#include "comm/ChannelAdvertiser.h"
#include "comm/LinkDiscoveryLogic.h"
#include <Arduino.h>

// Boot handshake window: how long the transmitter advertises before dropping to its
// operational channel. Long enough to cover a receiver that is still booting, and no
// longer — a receiver that misses it is picked up by updateChannelReadvertise() below,
// which camps on the discovery channel once the link is clearly down.
static constexpr unsigned long CHANNEL_BROADCAST_MS = 12000;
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
void updateChannelReadvertise(unsigned long now, uint8_t operationalChannel, bool telemetryReceived) {
    static unsigned long lastTelemetryMs = 0;
    static unsigned long phaseStartedMs = 0;
    static LinkChannelPhase phase = LinkChannelPhase::Operational;

    if (lastTelemetryMs == 0 || telemetryReceived) lastTelemetryMs = now;

    const LinkChannelPhase wanted = nextLinkChannelPhase(phase, now - lastTelemetryMs,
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

    // Advertise on every tick we are on the discovery channel, including the whole
    // camped phase — the receiver may start listening at any moment.
    if (phase == LinkChannelPhase::Discovery) sendChannelAdvertisement(operationalChannel);
}
