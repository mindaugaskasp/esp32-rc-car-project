#pragma once

#include <Arduino.h>
#include "comm/LinkDiscoveryLogic.h"
#include "comm/LinkModeLogic.h"
#include "config/WifiConfig.h"

// Everything the receiver does to FIND the transmitter again once commands stop:
// the channel it serves on, the fallback schedule that alternates with and then
// camps on the discovery channel, the rendezvous when an advertisement is heard,
// and the PHY revert that keeps a stranded Long Range receiver from missing a
// transmitter that rebooted into Standard.
//
// Split out of VehicleCommandReceiver, which owns the opposite concern — what to do
// with commands that ARE arriving. The two meet only through how long the link has
// been silent, which the caller passes in.
class ReceiverLinkRecovery {
public:
    // The transmitter was just heard advertising this channel, and the radio is still
    // on the discovery channel.
    void beginAfterAdvertisement(uint8_t advertisedChannel, unsigned long now);

    // Straight back onto the channel in use before an unplanned reset.
    void beginOnRetainedChannel(uint8_t retainedChannel, unsigned long now);

    // Nothing says the transmitter is still on the channel last served, so the car
    // alternates between it and the discovery channel from the start.
    void beginSearchingFromLastChannel(uint8_t lastChannel, unsigned long now);

    // WiFi-task context (ESP-NOW receive callback): records a channel advertisement
    // from the paired transmitter and returns true when the packet was one. No
    // allocation, no Serial, no blocking.
    bool stashAdvertisement(const uint8_t* mac, const uint8_t* incomingData, int len);

    // Call every loop() pass with how long the command stream has been silent.
    void update(unsigned long now, unsigned long sinceLastCommandMs, bool everHeardCommand);

    // The PHY currently in force. VehicleCommandReceiver's link-mode handshake is
    // the other writer, which is why this is not private state.
    LinkPhyMode getAppliedMode() const { return _appliedLinkMode; }
    void setAppliedMode(LinkPhyMode mode) { _appliedLinkMode = mode; }

private:
    void revertPhyOnLinkLoss(unsigned long silentMs);
    void absorbAdvertisement(unsigned long now, unsigned long sinceLastCommandMs, bool everHeardCommand);
    void joinOperationalChannel(unsigned long now);
    void followChannelSchedule(unsigned long now, unsigned long sinceLastCommandMs);
    unsigned long computeSilenceForSchedule(unsigned long now, unsigned long sinceLastCommandMs) const;
    void tuneRadioTo(uint8_t channel);

    LinkPhyMode _appliedLinkMode = ESP_NOW_LONG_RANGE ? LinkPhyMode::LongRange : LinkPhyMode::Standard;

    uint8_t _operationalChannel = 0;
    uint8_t _tunedChannel = 0;
    LinkChannelPhase _channelPhase = LinkChannelPhase::Operational;
    unsigned long _phaseStartedAt = 0;
    unsigned long _joinedChannelAt = 0;
    bool _searchingFromStart = false;
    unsigned long _searchStartedAt = 0;

    bool _awaitingCommandAfterAdvertisement = false;
    unsigned long _advertisementHeardAt = 0;
    bool _searchLogged = false;

    portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;
    bool _advertisedChannelPending = false;
    uint8_t _advertisedChannel = 0;
};
