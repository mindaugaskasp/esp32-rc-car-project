#include "StartupChannelHandshake.h"
#include "comm/ChannelAdvertiser.h"
#include "config/LinkDiscoveryConfig.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"
#include "ui/BootScreen.h"
#include <Arduino.h>
#include <stdio.h>

// The boot bar's two stretches: the scan fills the first, the advertisement the rest.
static constexpr int SCAN_SHARE_PERCENT = 60;
static constexpr int PERCENT_FULL = 100;

static int scanStepsDone = 0;

ChannelScanResult scanForQuietestChannel() {
    scanStepsDone = 0;
    return scanForBestChannel([]() {
        scanStepsDone++;
        bootScreen.show("Finding a clear channel", scanStepsDone * SCAN_SHARE_PERCENT / CHANNEL_SCAN_PROGRESS_STEPS);
    });
}

// delay() is safe: this runs once in setup(), before the control loop exists.
void advertiseChannelAtStartup(const ChannelScanResult& scanResult) {
    char activity[28];
    snprintf(activity, sizeof(activity), "Calling the car on ch %u", static_cast<unsigned>(scanResult.bestChannel));
    initChannelBroadcast();
    const unsigned long startedAtMs = millis();
    while (millis() - startedAtMs < LINK_DISCOVERY_ADVERTISE_MS) {
        sendChannelAdvertisement(scanResult.bestChannel);
        const unsigned long elapsedMs = millis() - startedAtMs;
        const int percent = SCAN_SHARE_PERCENT
            + static_cast<int>(elapsedMs * (PERCENT_FULL - SCAN_SHARE_PERCENT) / LINK_DISCOVERY_ADVERTISE_MS);
        bootScreen.show(activity, percent, "Rtap:skip");
        if (readButton(STEERING_SW_PIN)) break;
        delay(LINK_DISCOVERY_ADVERTISE_INTERVAL_MS);
    }
    stopChannelBroadcast();
}
