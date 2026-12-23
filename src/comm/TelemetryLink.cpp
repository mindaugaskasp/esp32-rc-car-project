#include "TelemetryLink.h"
#include "comm/LinkQualityLogic.h"
#include "config/DebugConfig.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/PacketTrace.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include <esp_now.h>

TelemetryLink telemetryLink;

static void onTelemetryReceiveTrampoline(const uint8_t* mac, const uint8_t* incomingData, int len) {
    telemetryLink.handleReceive(mac, incomingData, len);
}

void TelemetryLink::begin() {
    esp_now_register_recv_cb(onTelemetryReceiveTrampoline);
}

void TelemetryLink::noteReportArrivedLocked(const TelemetryData& report, int roundTripMs) {
    if (_receivedCount > 0) _lostReportCount += countLostFrames(_lastSequenceNumber, report.sequenceNumber);
    _lastSequenceNumber = report.sequenceNumber;
    _pending = report;
    _pendingAvailable = true;
    _receivedCount++;
    _remoteLinkModeRaw = report.linkMode;
    if (roundTripMs < 0) return;
    _latestLatencyMs = roundTripMs;
    _rttSampleCount++;
    _rttSumMs += roundTripMs;
    if (roundTripMs < _rttMinMs) _rttMinMs = roundTripMs;
    if (roundTripMs > _rttMaxMs) _rttMaxMs = roundTripMs;
}

void TelemetryLink::handleReceive(const uint8_t* mac, const uint8_t* incomingData, int len) {
    // Only the paired car: a stranger's ESP-NOW traffic is neither telemetry nor a
    // protocol mismatch.
    if (memcmp(mac, RECEIVER_MAC, MAC_ADDRESS_LENGTH) != 0) return;

    const uint32_t now = millis();
    if (!isCurrentProtocolPacket(incomingData, len, sizeof(TelemetryData))) {
        portENTER_CRITICAL(&_mux);
        _rejectedPacketCount++;
        _lastRejectedAtMs = now;
        portEXIT_CRITICAL(&_mux);
        return;
    }

    TelemetryData report;
    memcpy(&report, incomingData, sizeof(report));
    const int roundTripMs = computeRoundTripMs(now, report.echoTimestampMs, report.echoHeldMs);

    portENTER_CRITICAL(&_mux);
    noteReportArrivedLocked(report, roundTripMs);
    portEXIT_CRITICAL(&_mux);
}

bool TelemetryLink::process() {
    portENTER_CRITICAL(&_mux);
    const bool available = _pendingAvailable;
    if (available) {
        _latest = _pending;
        _pendingAvailable = false;
    }
    portEXIT_CRITICAL(&_mux);
    _freshReport = available;

    if (available && isPacketTraceEnabled()) {
        debugLogger.logf("[TRACE] RX telem %umV echo=%lu",
                         static_cast<unsigned>(_latest.batteryMillivolts),
                         static_cast<unsigned long>(_latest.echoTimestampMs));
    }
    return available;
}

uint8_t TelemetryLink::getRemoteLinkModeRaw() const {
    portENTER_CRITICAL(&_mux);
    const uint8_t mode = _remoteLinkModeRaw;
    portEXIT_CRITICAL(&_mux);
    return mode;
}

uint32_t TelemetryLink::getLostReportCount() const {
    portENTER_CRITICAL(&_mux);
    const uint32_t lostReportCount = _lostReportCount;
    portEXIT_CRITICAL(&_mux);
    return lostReportCount;
}

bool TelemetryLink::hasProtocolMismatch() const {
    portENTER_CRITICAL(&_mux);
    const bool everRejected = _rejectedPacketCount > 0;
    const unsigned long lastRejectedAtMs = _lastRejectedAtMs;
    portEXIT_CRITICAL(&_mux);
    return everRejected && (millis() - lastRejectedAtMs) <= PROTOCOL_MISMATCH_HOLD_MS;
}

void TelemetryLink::logHealthIfDue() {
    if (hasProtocolMismatch() && DebugLogger::isDue(_mismatchLoggedAtMs, PROTOCOL_MISMATCH_HOLD_MS)) {
        debugLogger.logf("[PROTO] Car is sending packets of the wrong size or version (this "
                         "board speaks v%d) - flash both boards from the same source",
                         LINK_PROTOCOL_VERSION);
    }
    if (!DebugLogger::isDue(_healthLoggedAtMs, HEALTH_LOG_INTERVAL_MS)) return;
    const RadioDeliveryStats delivery = getRadioDeliveryStats();
    debugLogger.logStatusf("[HEALTH] cmds ok=%lu fail=%lu refused=%lu rtt=%dms rssi=%ddBm lostTelem=%lu "
                           "batt=%umV | car rssi=%ddBm lostCmds=%u failsafes=%u %s batt=%umV loopMax=%ums reset=%u",
                           static_cast<unsigned long>(delivery.deliveredCount),
                           static_cast<unsigned long>(delivery.undeliveredCount),
                           static_cast<unsigned long>(getRejectedSendCount()), _latestLatencyMs,
                           static_cast<int>(getPeerSignalStrengthDbm()),
                           static_cast<unsigned long>(getLostReportCount()),
                           static_cast<unsigned>(getBatteryMillivolts()),
                           static_cast<int>(_latest.commandRssiDbm),
                           static_cast<unsigned>(_latest.lostCommandCount),
                           static_cast<unsigned>(_latest.failsafeTripCount),
                           _latest.isArmed ? "armed" : "disarmed",
                           static_cast<unsigned>(_latest.batteryMillivolts),
                           static_cast<unsigned>(_latest.longestLoopMs),
                           static_cast<unsigned>(_latest.resetReason));
}

TelemetryLink::RttDrainResult TelemetryLink::drainRttStats() {
    RttDrainResult result;
    portENTER_CRITICAL(&_mux);
    result.sampleCount = _rttSampleCount;
    result.sumMs = _rttSumMs;
    result.minMs = _rttMinMs;
    result.maxMs = _rttMaxMs;
    result.lastRtt = _latestLatencyMs;
    _rttSampleCount = 0;
    _rttSumMs = 0;
    _rttMinMs = RTT_ACCUM_MIN_RESET;
    _rttMaxMs = RTT_ACCUM_MAX_RESET;
    portEXIT_CRITICAL(&_mux);
    return result;
}
