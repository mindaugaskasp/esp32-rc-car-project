#include "ReceiverLinkRecovery.h"
#include "comm/ChannelAdvertiser.h"
#include "comm/ChannelScanner.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RetainedLinkChannel.h"

void ReceiverLinkRecovery::beginAfterAdvertisement(uint8_t advertisedChannel, unsigned long now) {
    _operationalChannel = advertisedChannel;
    _tunedChannel = LINK_DISCOVERY_CHANNEL;
    _channelPhase = LinkChannelPhase::Discovery;
    _phaseStartedAt = now;
    _awaitingCommandAfterAdvertisement = true;
    _advertisementHeardAt = now;
}

void ReceiverLinkRecovery::beginOnRetainedChannel(uint8_t retainedChannel, unsigned long now) {
    _operationalChannel = retainedChannel;
    joinOperationalChannel(now);
}

void ReceiverLinkRecovery::beginSearchingFromLastChannel(uint8_t lastChannel, unsigned long now) {
    _operationalChannel = lastChannel;
    _channelPhase = LinkChannelPhase::Discovery;
    _phaseStartedAt = now;
    _searchingFromStart = true;
    _searchStartedAt = now;
    _searchLogged = true;
    tuneRadioTo(LINK_DISCOVERY_CHANNEL);
    debugLogger.logf("[RESYNC] No transmitter yet — searching on channels %d and %d", LINK_DISCOVERY_CHANNEL,
                     _operationalChannel);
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

// esp_wifi_set_channel() drops whatever is in flight, so a channel the radio is
// already on is never applied again.
void ReceiverLinkRecovery::tuneRadioTo(uint8_t channel) {
    if (channel == _tunedChannel) return;
    if (applyWifiChannel(channel)) _tunedChannel = channel;
}

void ReceiverLinkRecovery::joinOperationalChannel(unsigned long now) {
    _awaitingCommandAfterAdvertisement = false;
    _searchingFromStart = false;
    _channelPhase = LinkChannelPhase::Operational;
    _phaseStartedAt = now;
    _joinedChannelAt = now;
    tuneRadioTo(_operationalChannel);
    setRetainedLinkChannel(_operationalChannel);
    debugLogger.logf("[RESYNC] Serving on channel %d", _operationalChannel);
}

void ReceiverLinkRecovery::absorbAdvertisement(unsigned long now, unsigned long sinceLastCommandMs,
                                               bool everHeardCommand) {
    portENTER_CRITICAL(&_mux);
    const bool pending = _advertisedChannelPending;
    const uint8_t advertisedChannel = _advertisedChannel;
    _advertisedChannelPending = false;
    portEXIT_CRITICAL(&_mux);
    if (!pending) return;
    if (!shouldHeedAdvertisement(_channelPhase, everHeardCommand, sinceLastCommandMs)) return;

    // An advertisement can leak in from the discovery channel next door; one naming
    // the channel already being served changes nothing.
    const bool alreadyServing = _channelPhase == LinkChannelPhase::Operational
        && advertisedChannel == _operationalChannel;
    if (alreadyServing) return;

    _operationalChannel = advertisedChannel;
    if (_awaitingCommandAfterAdvertisement) return;
    _awaitingCommandAfterAdvertisement = true;
    _advertisementHeardAt = now;
    _channelPhase = LinkChannelPhase::Discovery;
    _phaseStartedAt = now;
    tuneRadioTo(LINK_DISCOVERY_CHANNEL);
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

unsigned long ReceiverLinkRecovery::computeSilenceForSchedule(unsigned long now, unsigned long sinceLastCommandMs) const {
    if (_searchingFromStart) return computeSilenceWhileSearchingFromStart(sinceLastCommandMs, now - _searchStartedAt);
    return computeSilenceForChannelSchedule(sinceLastCommandMs, now - _joinedChannelAt);
}

void ReceiverLinkRecovery::followChannelSchedule(unsigned long now, unsigned long sinceLastCommandMs) {
    const unsigned long silentMs = computeSilenceForSchedule(now, sinceLastCommandMs);
    if (silentMs < LINK_DISCOVERY_ALTERNATE_AFTER_MS) _searchLogged = false;

    const LinkChannelPhase wanted = getNextLinkChannelPhase(_channelPhase, silentMs, now - _phaseStartedAt,
                                                            RECEIVER_DISCOVERY_WINDOWS);
    if (wanted == _channelPhase) return;

    _channelPhase = wanted;
    _phaseStartedAt = now;
    if (wanted == LinkChannelPhase::Operational) {
        tuneRadioTo(_operationalChannel);
        return;
    }
    tuneRadioTo(LINK_DISCOVERY_CHANNEL);
    if (_searchLogged) return;
    _searchLogged = true;
    debugLogger.logf("[RESYNC] Link down — searching on channels %d and %d", LINK_DISCOVERY_CHANNEL,
                     _operationalChannel);
}

void ReceiverLinkRecovery::update(unsigned long now, unsigned long sinceLastCommandMs,
                                  bool everHeardCommand) {
    revertPhyOnLinkLoss(sinceLastCommandMs);
    absorbAdvertisement(now, sinceLastCommandMs, everHeardCommand);
    if (!_awaitingCommandAfterAdvertisement) {
        followChannelSchedule(now, sinceLastCommandMs);
        return;
    }

    const unsigned long sinceAdvertisementMs = now - _advertisementHeardAt;
    const bool commandHeardSince = everHeardCommand && sinceLastCommandMs < sinceAdvertisementMs;
    if (shouldJoinAdvertisedChannel(commandHeardSince, sinceAdvertisementMs)) joinOperationalChannel(now);
}
