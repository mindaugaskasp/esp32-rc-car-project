#include "CarLinkStartup.h"
#include "app/StartupChannelHandshake.h"
#include "comm/DataTypes.h"
#include "comm/VehicleCommandSender.h"
#include "config/WifiConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include "drivers/radio/RetainedLinkChannel.h"
#include "ui/BootScreen.h"

static constexpr int BOOT_PERCENT_FULL = 100;

static void startRadioLinkToCar() {
    initEspNow();
    addPeer(RECEIVER_MAC);
}

// After a crash or brownout the car is still on the channel the link was using, so
// the remote goes straight back to it. After any other start the car may still be
// visiting that channel (LINK_LAST_CHANNEL_HOLD_MS), so the remote calls it there.
static bool rejoinCarOnLastChannel(uint8_t lastChannel) {
    if (lastChannel == 0) return false;
    startRadioLinkToCar();
    if (wasResetUnplanned()) {
        bootScreen.show("Rejoining the car", BOOT_PERCENT_FULL);
        return true;
    }
    if (isCarAnsweringOnLastChannel(lastChannel)) return true;
    stopEspNow();
    return false;
}

// With no car on the last channel the remote scans for the quietest one and
// advertises it. The scan MUST run with no ESP-NOW session: an active one makes it
// return 0 APs on every channel.
static uint8_t findOperationalChannel() {
    const uint8_t lastChannel = getRetainedLinkChannel();
    if (rejoinCarOnLastChannel(lastChannel)) return lastChannel;

    const ChannelScanResult scanResult = scanForQuietestChannel();
    startRadioLinkToCar();
    advertiseChannelAtStartup(scanResult);
    return scanResult.bestChannel;
}

uint8_t joinCar() {
    const uint8_t operationalChannel = findOperationalChannel();
    applyWifiChannel(operationalChannel);
    setRetainedLinkChannel(operationalChannel);
    debugLogger.logf("[SCAN] Operating on channel %d", operationalChannel);

    capturePeerSignalStrength(RECEIVER_MAC);
    printMacAddress();

    sendVehicleCommand(buildNeutralCommand());
    return operationalChannel;
}
