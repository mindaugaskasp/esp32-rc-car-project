#pragma once
#include <Arduino.h>
#include "comm/CommandMailbox.h"
#include "comm/DataTypes.h"
#include "comm/LinkModeLogic.h"
#include "comm/ReceiverLinkRecovery.h"

// Turns arriving commands into servo and ESC output, and holds them at neutral when
// the transmitter goes quiet. The ISR-side handoff is CommandMailbox; finding the
// transmitter again once it is lost is ReceiverLinkRecovery.
class VehicleCommandReceiver {
public:
    void begin(); // registers the ESP-NOW receive callback
    void update(); // call every loop(): dispatches pending packets, runs the watchdog

    bool isLinkAlive() const;

    // ESP-NOW callback entry point. Public only because the C callback API can't
    // reach a private member — not part of the intended call surface.
    void handleReceive(const uint8_t* mac, const uint8_t* incomingData, int len);

private:
    static constexpr unsigned long PACKET_LOSS_TIMEOUT_MS = 500;

    void dispatch(const uint8_t* mac, const VehicleData& data);
    void consumePendingPacket();
    void signalLinkEstablished();
    void applyControlOutputs(const VehicleData& data);
    void applyPacketLossFailsafe(unsigned long now);

    CommandMailbox _mailbox;
    ReceiverLinkRecovery _recovery;

    int _armingCount = 0; // failsafe arming counter (see comm/ArmingLogic.h)
    bool _linkTwitchDone = false; // one-shot "link established" servo twitch
    // Which dropout the failsafe has already acted on, identified by the arrival
    // time it followed. Comparing against that fires it once per dropout without a
    // flag the ISR would have to clear.
    unsigned long _failsafeAppliedAfter = 0;
};

extern VehicleCommandReceiver vehicleCommandReceiver;
