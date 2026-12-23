#include "ReceiverLinkRecovery.h"
#include "comm/ChannelAdvertiser.h"
#include "comm/ChannelScanner.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/radio/EspNowDriver.h"

void ReceiverLinkRecovery::begin(uint8_t operationalChannel) {
    _operationalChannel = operationalChannel;
    _channelPhase = LinkChannelPhase::Operational;
    _phaseStartedAt = millis();
}

bool ReceiverLinkRecovery::stashAdvertisement(const uint8_t* mac, const uint8_t* incomingData,
                                              int len) {
    uint8_t advertisedChannel = 0;
    if (!tryParseChannelAdvertisement(mac, incomingData, len, TRANSMITTER_MAC, &advertisedChannel)) {
        return false;
    }
    portENTER_CRITICAL(&_mux);
    _advertisedChannel = advertisedChannel;
    _advertisedChannelPending = true;
    portEXIT_CRITICAL(&_mux);
    return true;
}

bool ReceiverLinkRecovery::adoptPendingChannel(unsigned long now) {
    bool pending = false;
    uint8_t newChannel = 0;

    portENTER_CRITICAL(&_mux);
    if (_advertisedChannelPending) {
        pending = true;
        newChannel = _advertisedChannel;
        _advertisedChannelPending = false;
    }
    portEXIT_CRITICAL(&_mux);

    if (!pending) return false;

    // The transmitter advertises on every tick it spends on the discovery channel, so
    // most advertisements name the channel we are already serving on. Re-applying it
    // would re-tune the radio for nothing, and esp_wifi_set_channel() drops whatever
    // is in flight — punching holes in the command stream the advertisement was
    // supposed to restore.
    if (newChannel == _operationalChannel && _channelPhase == LinkChannelPhase::Operational) {
        return false;
    }

    debugLogger.logf("[RESYNC] Advertisement heard: channel %d (was %d)", newChannel,
                     _operationalChannel);
    _operationalChannel = newChannel;
    applyWifiChannel(newChannel);
    _channelPhase = LinkChannelPhase::Operational;
    _phaseStartedAt = now; // the alternation window restarts with the adopted channel
    return true;
}

// Only the car's transmit rate changes here; it keeps receiving both rates. Dropping
// back means the car's first telemetry after a dropout uses the rate every remote
// can hear, and a remote still on Long Range re-requests it with its first command.
void ReceiverLinkRecovery::revertPhyOnLinkLoss(unsigned long silentMs) {
    if (silentMs < LINK_DISCOVERY_ALTERNATE_AFTER_MS) return;
    if (_appliedLinkMode == LinkPhyMode::Standard) return;
    applyLinkPhyMode(false);
    _appliedLinkMode = LinkPhyMode::Standard;
    debugLogger.log("[LINKMODE] Link lost — telemetry rate back to Standard");
}

void ReceiverLinkRecovery::update(unsigned long now, unsigned long silentMs) {
    revertPhyOnLinkLoss(silentMs);

    const LinkChannelPhase wanted = nextLinkChannelPhase(_channelPhase, silentMs,
                                                         now - _phaseStartedAt,
                                                         RECEIVER_DISCOVERY_WINDOWS);
    if (wanted == _channelPhase) return;

    _channelPhase = wanted;
    _phaseStartedAt = now;
    if (wanted == LinkChannelPhase::Discovery) {
        applyWifiChannel(LINK_DISCOVERY_CHANNEL);
        debugLogger.logf("[RESYNC] Link down — listening on ch %d for advertisement",
                         LINK_DISCOVERY_CHANNEL);
        return;
    }
    applyWifiChannel(_operationalChannel);
}
