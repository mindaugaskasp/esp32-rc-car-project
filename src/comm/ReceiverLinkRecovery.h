#pragma once

#include <Arduino.h>
#include "comm/LinkDiscoveryLogic.h"
#include "comm/LinkModeLogic.h"
#include "config/WifiConfig.h"

// Everything the receiver does to FIND the transmitter again once commands stop:
// the channel it serves on, the fallback schedule that alternates with and then
// camps on the discovery channel, and the PHY revert that keeps a stranded Long
// Range receiver from missing a transmitter that rebooted into Standard.
//
// Split out of VehicleCommandReceiver, which owns the opposite concern — what to do
// with commands that ARE arriving. The two meet only through how long the link has
// been silent, which the caller passes in.
class ReceiverLinkRecovery {
public:
    void begin(uint8_t operationalChannel);

    // ISR context (ESP-NOW receive callback): records a channel advertisement from
    // the paired transmitter and returns true when the packet was one. No
    // allocation, no Serial, no blocking.
    bool stashAdvertisement(const uint8_t* mac, const uint8_t* incomingData, int len);

    // True when a fresh advertisement moved us to a new channel. The caller then
    // skips the rest of its cycle, leaving the ESC neutral until a real command
    // arrives on that channel.
    bool adoptPendingChannel(unsigned long now);

    // Call every loop() tick with how long the command stream has been silent.
    void update(unsigned long now, unsigned long silentMs);

    // The PHY currently in force. VehicleCommandReceiver's link-mode handshake is
    // the other writer, which is why this is not private state.
    LinkPhyMode appliedMode() const { return _appliedLinkMode; }
    void setAppliedMode(LinkPhyMode mode) { _appliedLinkMode = mode; }

private:
    void revertPhyOnLinkLoss(unsigned long silentMs);

    // Boot default is Standard, matching initEspNow(). The handshake adopts the
    // transmitter's desired PHY; a long silence reverts here, so a stranded Long
    // Range receiver drops back to the PHY the transmitter always reboots into.
    LinkPhyMode _appliedLinkMode = LinkPhyMode::Standard;

    uint8_t _operationalChannel = 0;      // the channel we serve commands on
    LinkChannelPhase _channelPhase = LinkChannelPhase::Operational;
    unsigned long _phaseStartedAt = 0;    // millis() the current phase began
    portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;
    volatile bool _advertisedChannelPending = false; // set by the ESP-NOW callback
    volatile uint8_t _advertisedChannel = 0;
};
