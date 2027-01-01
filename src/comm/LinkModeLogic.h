// LinkModeLogic.h — pure decision logic for the runtime ESP-NOW PHY switch
// (Standard <-> Long Range). No Arduino or hardware dependency so it can be
// unit-tested natively (see test/test_link_mode_logic).
//
// Coordination model: both boards always receive Standard and Long Range frames,
// so a disagreement about the mode never makes them deaf to each other; the mode
// only selects each board's transmit rate. LongRange is entered by a confirmed
// handshake, and a switch that is never confirmed falls back to Standard.
#pragma once
#include <stdint.h>

enum class LinkPhyMode : uint8_t { Standard = 0, LongRange = 1 };

inline uint8_t encodeLinkMode(LinkPhyMode mode) {
    return static_cast<uint8_t>(mode);
}

inline LinkPhyMode decodeLinkMode(uint8_t wire) {
    return wire == static_cast<uint8_t>(LinkPhyMode::LongRange)
        ? LinkPhyMode::LongRange
        : LinkPhyMode::Standard;
}

inline LinkPhyMode getToggledLinkMode(LinkPhyMode mode) {
    return mode == LinkPhyMode::Standard ? LinkPhyMode::LongRange : LinkPhyMode::Standard;
}

// Receiver: a command carries the transmitter's desired PHY. The receiver adopts
// it whenever it differs from what the receiver is currently on. It acks the new
// mode in telemetry (on the current, still-shared PHY) *before* switching, so the
// transmitter learns of the switch on a PHY both boards can still hear.
inline bool shouldReceiverAdopt(LinkPhyMode transmitterDesired, LinkPhyMode receiverApplied) {
    return transmitterDesired != receiverApplied;
}

// Transmitter: switch its own PHY only once telemetry confirms the receiver has
// already moved to the desired mode. This ordering guarantees the ack is sent on
// the shared PHY before either board leaves it.
inline bool shouldTransmitterAdopt(LinkPhyMode receiverApplied, LinkPhyMode transmitterDesired,
                                   LinkPhyMode transmitterApplied) {
    return transmitterApplied != transmitterDesired && receiverApplied == transmitterDesired;
}

// Safety net (transmitter): a fresh switch to Long Range that no telemetry confirms
// is undone after a short silence, in case the LR rate does not work between these
// two boards at all. Once Long Range is confirmed it is kept through any dropout:
// both boards always receive both rates (see applyLinkPhyMode), so silence there
// means range, and falling back to the shorter-range rate would only make it worse.
inline bool shouldRevertToStandard(LinkPhyMode applied, bool confirmed, unsigned long silentMs,
                                   unsigned long unconfirmedTimeoutMs) {
    if (applied == LinkPhyMode::Standard || confirmed) return false;
    return silentMs >= unconfirmedTimeoutMs;
}

// Transmitter: give up a request the receiver never acked while the link is still
// alive (acks kept getting lost). Resetting the desired mode back to the applied
// mode stops the endless requesting and settles both boards where they already are.
inline bool shouldTransmitterGiveUpRequest(LinkPhyMode transmitterDesired, LinkPhyMode transmitterApplied,
                                           bool linkAlive, unsigned long sinceRequestMs, unsigned long giveUpMs) {
    return linkAlive && transmitterDesired != transmitterApplied && sinceRequestMs >= giveUpMs;
}
