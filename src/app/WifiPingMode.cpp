#include "WifiPingMode.h"
#include "comm/TelemetryLink.h"
#include "config/ControlConfig.h"
#include "config/WifiConfig.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include <Arduino.h>

WifiPingMode wifiPingMode;

void WifiPingMode::begin() {
    _stats = {};
    _stats.currentRtt = -1;
    _stats.minRtt = PING_RTT_UNSET;
    _stats.maxRtt = -1;
    _rttSum = 0;
    _rttSampleTotal = 0;
    _prevRtt = -1;
    _lastSendTime = 0;
    _lastScreenUpdate = 0;
    _wantsExit = false;

    telemetryLink.drainRttStats(); // discard anything accumulated before entering this mode
    _deliveryAtBegin = getRadioDeliveryStats();
}

void WifiPingMode::sendPingIfDue(unsigned long now) {
    if (_lastSendTime != 0 && now - _lastSendTime < SEND_INTERVAL_MS) return;

    VehicleData ping = makeNeutralCommand(static_cast<uint32_t>(now));
    sendData(ping, RECEIVER_MAC);
    _lastSendTime = now;
}

// Sent and received come from the radio's own acknowledgement of each ping, since
// the car reports telemetry on a timer rather than once per ping. RTT samples are
// drained from the callback-side accumulators, which never lose a sample even if
// several reports arrive between two loop() iterations.
void WifiPingMode::accumulateRttStats() {
    const RadioDeliveryStats delivery = getRadioDeliveryStats();
    _stats.received = delivery.deliveredCount - _deliveryAtBegin.deliveredCount;
    _stats.sent = _stats.received + delivery.undeliveredCount - _deliveryAtBegin.undeliveredCount;

    const TelemetryLink::RttDrainResult drained = telemetryLink.drainRttStats();

    if (drained.sampleCount == 0) return;

    _rttSum += drained.sumMs;
    _rttSampleTotal += drained.sampleCount;
    _stats.avgRttMs = static_cast<int>(_rttSum / static_cast<long>(_rttSampleTotal));
    if (drained.minMs < _stats.minRtt) _stats.minRtt = drained.minMs;
    if (drained.maxMs > _stats.maxRtt) _stats.maxRtt = drained.maxMs;

    _stats.currentRtt = drained.lastRtt;
    if (_prevRtt >= 0) {
        _stats.jitter = abs(drained.lastRtt - _prevRtt);
    }
    _prevRtt = drained.lastRtt;
}

void WifiPingMode::refreshScreenIfDue(unsigned long now) {
    if (_lastScreenUpdate != 0 && now - _lastScreenUpdate < SCREEN_REFRESH_MS) return;
    wifiPingScreen.show(_stats);
    _lastScreenUpdate = now;
}

void WifiPingMode::update(NavigationGesture gesture) {
    const unsigned long now = millis();

    sendPingIfDue(now);
    telemetryLink.process(); // drain the pending buffer to prevent buildup
    accumulateRttStats();
    refreshScreenIfDue(now);

    if (gesture == NavigationGesture::Tap) begin(); // reset the running stats
    if (gesture == NavigationGesture::LongPress) _wantsExit = true;
}

bool WifiPingMode::wantsExit() {
    bool result = _wantsExit;
    _wantsExit = false;
    return result;
}
