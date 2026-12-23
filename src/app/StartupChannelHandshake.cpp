#include "StartupChannelHandshake.h"
#include "comm/ChannelAdvertiser.h"
#include "config/LinkDiscoveryConfig.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"
#include "ui/WifiScanScreen.h"
#include <Arduino.h>

static constexpr unsigned long MILLIS_PER_SECOND = 1000;

ChannelScanResult scanForQuietestChannel() {
    return scanForBestChannel([]() {
        wifiScanScreen.showScanning();
    });
}

// delay() is safe: this runs once in setup(), before the control loop exists.
void advertiseChannelAtStartup(const ChannelScanResult& scanResult) {
    initChannelBroadcast();
    const unsigned long startedAtMs = millis();
    while (millis() - startedAtMs < LINK_DISCOVERY_ADVERTISE_MS) {
        sendChannelAdvertisement(scanResult.bestChannel);
        const unsigned long remainingMs = LINK_DISCOVERY_ADVERTISE_MS - (millis() - startedAtMs);
        wifiScanScreen.showResult(scanResult, static_cast<int>(remainingMs / MILLIS_PER_SECOND),
                                  /*broadcasting=*/true);
        if (readButton(STEERING_SW_PIN)) break;
        delay(LINK_DISCOVERY_ADVERTISE_INTERVAL_MS);
    }
    stopChannelBroadcast();
}
