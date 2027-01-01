#include "TelemetryLink.h"
#include "comm/LinkQualityLogic.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/PacketTrace.h"
#include <esp_now.h>

TelemetryLink telemetryLink;

static void onTelemetryReceiveTrampoline(const uint8_t* mac, const uint8_t* incomingData, int len) {
    telemetryLink.handleReceive(mac, incomingData, len);
}

void TelemetryLink::begin() {
    esp_now_register_recv_cb(onTelemetryReceiveTrampoline);
}

void TelemetryLink::noteRoundTripLocked(int32_t roundTripMicros) {
    const uint32_t micros = static_cast<uint32_t>(roundTripMicros);
    if (_window.roundTripSampleCount == 0 || micros < _window.shortestRoundTripMicros) {
        _window.shortestRoundTripMicros = micros;
    }
    if (micros > _window.longestRoundTripMicros) _window.longestRoundTripMicros = micros;
    _window.roundTripSampleCount++;
    _window.roundTripSumMicros += micros;

    const int roundTripMs = computeRoundedMillisFromMicros(roundTripMicros);
    _latestLatencyMs = roundTripMs;
    _rttSampleCount++;
    _rttSumMs += roundTripMs;
    if (roundTripMs < _rttMinMs) _rttMinMs = roundTripMs;
    if (roundTripMs > _rttMaxMs) _rttMaxMs = roundTripMs;
}

void TelemetryLink::noteReportArrivedLocked(const TelemetryData& report, int32_t roundTripMicros) {
    if (_receivedCount > 0) _lostReportCount += countLostFrames(_lastSequenceNumber, report.sequenceNumber);
    _lastSequenceNumber = report.sequenceNumber;
    _pending = report;
    _pendingAvailable = true;
    _receivedCount++;
    _remoteLinkModeRaw = report.linkMode;
    if (report.longestLoopMs > _window.carLongestLoopMs) _window.carLongestLoopMs = report.longestLoopMs;
    if (_window.carLowestBatteryMillivolts == 0
            || report.lowestBatteryMillivolts < _window.carLowestBatteryMillivolts) {
        _window.carLowestBatteryMillivolts = report.lowestBatteryMillivolts;
    }
    if (roundTripMicros >= 0) noteRoundTripLocked(roundTripMicros);
}

void TelemetryLink::handleReceive(const uint8_t* mac, const uint8_t* incomingData, int len) {
    // Only the paired car: a stranger's ESP-NOW traffic is neither telemetry nor a
    // protocol mismatch.
    if (memcmp(mac, RECEIVER_MAC, MAC_ADDRESS_LENGTH) != 0) return;

    const unsigned long now = millis();
    if (!isCurrentProtocolPacket(incomingData, len, sizeof(TelemetryData))) {
        portENTER_CRITICAL(&_mux);
        _rejectedPacketCount++;
        _lastRejectedAtMs = now;
        portEXIT_CRITICAL(&_mux);
        return;
    }

    TelemetryData report{};
    memcpy(&report, incomingData, sizeof(report));
    const int32_t roundTripMicros = computeRoundTripMicros(micros(), report.echoTimestampMicros,
                                                           report.echoHeldMicros);

    portENTER_CRITICAL(&_mux);
    noteReportArrivedLocked(report, roundTripMicros);
    _lastReportAtMs = now;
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
        debugLogger.logSamplef("[TRACE] RX telem %umV echo=%lu",
                               static_cast<unsigned>(_latest.batteryMillivolts),
                               static_cast<unsigned long>(_latest.echoTimestampMicros));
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

bool TelemetryLink::isCarLinked() const {
    return getMillisSinceLastReport() < LINK_SILENCE_TIMEOUT_MS;
}

bool TelemetryLink::hasProtocolMismatch() const {
    portENTER_CRITICAL(&_mux);
    const bool everRejected = _rejectedPacketCount > 0;
    const unsigned long lastRejectedAtMs = _lastRejectedAtMs;
    portEXIT_CRITICAL(&_mux);
    return everRejected && (millis() - lastRejectedAtMs) <= PROTOCOL_MISMATCH_HOLD_MS;
}

// millis() is read after the snapshot: a report stamped later than an earlier reading
// would make the subtraction wrap and look like a car silent for weeks.
unsigned long TelemetryLink::getMillisSinceLastReport() const {
    portENTER_CRITICAL(&_mux);
    const bool everReported = _receivedCount > 0;
    const unsigned long lastReportAtMs = _lastReportAtMs;
    portEXIT_CRITICAL(&_mux);
    return everReported ? millis() - lastReportAtMs : UINT32_MAX;
}

TelemetryLink::ReportWindow TelemetryLink::takeReportWindow() {
    portENTER_CRITICAL(&_mux);
    const ReportWindow window = _window;
    _window = {};
    portEXIT_CRITICAL(&_mux);
    return window;
}

TelemetryLink::RttDrainResult TelemetryLink::takeRttStats() {
    RttDrainResult result{};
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
