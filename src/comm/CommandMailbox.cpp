#include "CommandMailbox.h"
#include "comm/LinkQualityLogic.h"
#include "config/LinkHealthConfig.h"

void CommandMailbox::begin(unsigned long now) {
    portENTER_CRITICAL(&_mux);
    _status.lastCommandAtMs = now;
    portEXIT_CRITICAL(&_mux);
}

void CommandMailbox::noteCommandArrivedLocked(const VehicleData& command, unsigned long receivedAt) {
    if (receivedAt - _status.lastCommandAtMs > COMMAND_LOSS_TIMEOUT_MS) _gapPending = true;
    if (_status.everReceivedCommand) {
        _status.lostCommandCount = static_cast<uint16_t>(
            _status.lostCommandCount + countLostCommands(_lastSequenceNumber, command.sequenceNumber));
    }
    _lastSequenceNumber = command.sequenceNumber;
    _status.lastCommandAtMs = receivedAt;
    _status.everReceivedCommand = true;
}

void CommandMailbox::post(const uint8_t* incomingData, int len) {
    const unsigned long receivedAt = millis();
    const bool isCurrentProtocolCommand = len == static_cast<int>(sizeof(VehicleData))
        && incomingData[0] == LINK_PROTOCOL_VERSION;

    portENTER_CRITICAL(&_mux);
    if (isCurrentProtocolCommand) {
        memcpy(&_pending, incomingData, sizeof(_pending));
        _pendingAvailable = true;
        noteCommandArrivedLocked(_pending, receivedAt);
    } else {
        _status.rejectedPacketCount++;
        _status.lastRejectedAtMs = receivedAt;
    }
    portEXIT_CRITICAL(&_mux);
}

bool CommandMailbox::take(VehicleData& command) {
    portENTER_CRITICAL(&_mux);
    const bool available = _pendingAvailable;
    if (available) {
        command = _pending;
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

CommandMailbox::Status CommandMailbox::status() const {
    portENTER_CRITICAL(&_mux);
    const Status snapshot = _status;
    portEXIT_CRITICAL(&_mux);
    return snapshot;
}
