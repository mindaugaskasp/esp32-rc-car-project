#include "CommandMailbox.h"

// A command landing after this much silence counts as ending a dropout. Keep equal
// to the receiver's packet-loss watchdog, which judges the same silence.
static constexpr unsigned long COMMAND_GAP_TIMEOUT_MS = 500;

void CommandMailbox::begin(unsigned long now) {
    _lastCommandAt = now;
}

void CommandMailbox::noteCommandArrivedLocked(unsigned long receivedAt) {
    if (receivedAt - _lastCommandAt > COMMAND_GAP_TIMEOUT_MS) _gapPending = true;
    _lastCommandAt = receivedAt;
    _everReceived = true;
}

void CommandMailbox::post(const uint8_t* mac, const uint8_t* incomingData, int len) {
    const unsigned long receivedAt = millis();
    const size_t copyLength = len <= 0 ? 0
        : (len < static_cast<int>(sizeof(_pending.data)) ? static_cast<size_t>(len)
                                                         : sizeof(_pending.data));
    // Only a well-formed command counts as proof of a live link. Wrong-size packets
    // are still buffered so packet tracing can report them, but must not feed the
    // watchdog, or a stream of undispatched packets would hold the ESC at its last
    // speed forever.
    const bool validCommandLength = len == static_cast<int>(sizeof(VehicleData));

    portENTER_CRITICAL(&_mux);
    memcpy(_pending.mac, mac, sizeof(_pending.mac));
    if (copyLength > 0) memcpy(_pending.data, incomingData, copyLength);
    _pending.len = len;
    _pendingAvailable = true;
    if (validCommandLength) noteCommandArrivedLocked(receivedAt);
    portEXIT_CRITICAL(&_mux);
}

bool CommandMailbox::take(Packet& packet) {
    portENTER_CRITICAL(&_mux);
    const bool available = _pendingAvailable;
    if (available) {
        memcpy(&packet, &_pending, sizeof(packet));
        _pendingAvailable = false;
    }
    portEXIT_CRITICAL(&_mux);
    return available;
}

bool CommandMailbox::takeGapFlag() {
    portENTER_CRITICAL(&_mux);
    const bool gap = _gapPending;
    _gapPending = false;
    portEXIT_CRITICAL(&_mux);
    return gap;
}

unsigned long CommandMailbox::lastCommandAtMs() const {
    portENTER_CRITICAL(&_mux);
    const unsigned long lastCommandAt = _lastCommandAt;
    portEXIT_CRITICAL(&_mux);
    return lastCommandAt;
}

bool CommandMailbox::everReceivedCommand() const {
    portENTER_CRITICAL(&_mux);
    const bool everReceived = _everReceived;
    portEXIT_CRITICAL(&_mux);
    return everReceived;
}
