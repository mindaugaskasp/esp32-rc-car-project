#include "RemoteLinkLog.h"
#include "comm/ChannelScanner.h"
#include "comm/LinkQualityLogic.h"
#include "config/DebugConfig.h"
#include "config/LinkHealthConfig.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"

RemoteLinkLog remoteLinkLog;

void RemoteLinkLog::logLinkTransitions(unsigned long now) {
    const unsigned long silentMs = telemetryLink.millisSinceLastReport();
    const bool linkUp = silentMs < LINK_SILENCE_TIMEOUT_MS;
    if (linkUp == _linkUp) return;

    if (linkUp) {
        debugLogger.logf("[LINK] Car heard after %lu ms", now - _linkChangedAtMs);
    } else {
        debugLogger.logf("[LINK] Lost: no telemetry for %lu ms", silentMs);
    }
    _linkUp = linkUp;
    _linkChangedAtMs = now;
}

void RemoteLinkLog::logCarRestart() {
    if (!telemetryLink.hasFreshReport()) return;
    const TelemetryData report = telemetryLink.getLatest();
    if (_carUptimeKnown && hasCarRebooted(_carUptimeSeconds, report.uptimeSeconds)) {
        debugLogger.logf("[LINK] Car restarted: %s", resetReasonName(report.resetReason));
    }
    _carUptimeSeconds = report.uptimeSeconds;
    _carUptimeKnown = true;
}

void RemoteLinkLog::logProtocolMismatch() {
    if (!telemetryLink.hasProtocolMismatch()) return;
    if (!DebugLogger::isDue(_mismatchLoggedAtMs, PROTOCOL_MISMATCH_HOLD_MS)) return;
    debugLogger.logf("[PROTO] Car is sending packets of the wrong size or version (this "
                     "board speaks v%d) - flash both boards from the same source",
                     LINK_PROTOCOL_VERSION);
}

// Each total is followed by how much it grew since the previous line, so one line
// shows the current rate without subtracting two.
void RemoteLinkLog::logOwnHealth(const TelemetryLink::ReportWindow& reports, uint32_t deliveredIncrease,
                                 uint32_t undeliveredIncrease) {
    const RadioDeliveryStats delivery = getRadioDeliveryStats();
    const PeerSignalWindow signal = takePeerSignalWindow();
    const uint32_t lostReportCount = telemetryLink.getLostReportCount();
    const uint32_t lostReportIncrease = takeCounterIncrease(_loggedLostReportCount, lostReportCount);
    const uint32_t averageRoundTripMicros = reports.roundTripSampleCount == 0
        ? 0 : reports.roundTripSumMicros / reports.roundTripSampleCount;
    debugLogger.logStatusf(
        StatusLineSlot::OwnHealth,
        "[HEALTH] ch=%u cmds ok=%lu(+%lu) fail=%lu(+%lu) refused=%lu rtt=%lu/%lu/%luus rssi=%d low=%d "
        "noise=%ddBm lostTelem=%lu(+%lu) tick=%lums heard=+%lu batt=%u low=%umV",
        static_cast<unsigned>(getSelectedChannel()),
        static_cast<unsigned long>(delivery.deliveredCount), static_cast<unsigned long>(deliveredIncrease),
        static_cast<unsigned long>(delivery.undeliveredCount), static_cast<unsigned long>(undeliveredIncrease),
        static_cast<unsigned long>(getRejectedSendCount()),
        static_cast<unsigned long>(reports.shortestRoundTripMicros),
        static_cast<unsigned long>(averageRoundTripMicros),
        static_cast<unsigned long>(reports.longestRoundTripMicros),
        static_cast<int>(signal.averageDbm), static_cast<int>(signal.lowestDbm),
        static_cast<int>(getPeerNoiseFloorDbm()),
        static_cast<unsigned long>(lostReportCount), static_cast<unsigned long>(lostReportIncrease),
        _tickGaps.longestGapMs(), static_cast<unsigned long>(signal.inspectedFrameCount),
        static_cast<unsigned>(getBatteryMillivolts()), static_cast<unsigned>(getLowestBatteryMillivolts()));
}

void RemoteLinkLog::logCarHealth(const TelemetryLink::ReportWindow& reports) {
    const TelemetryData report = telemetryLink.getLatest();
    debugLogger.logStatusf(
        StatusLineSlot::PeerHealth,
        "[CAR] ch=%u rssi=%d noise=%ddBm lostCmds=%u failsafes=%u %s batt=%u low=%umV loop=%ums "
        "up=%us reset=%s",
        static_cast<unsigned>(report.wifiChannel), static_cast<int>(report.commandRssiDbm),
        static_cast<int>(report.commandNoiseFloorDbm), static_cast<unsigned>(report.lostCommandCount),
        static_cast<unsigned>(report.failsafeTripCount), report.isArmed ? "armed" : "disarmed",
        static_cast<unsigned>(report.batteryMillivolts),
        static_cast<unsigned>(reports.carLowestBatteryMillivolts),
        static_cast<unsigned>(reports.carLongestLoopMs), static_cast<unsigned>(report.uptimeSeconds),
        resetReasonName(report.resetReason));
}

// Logged when the loss starts, not on every window it lasts, so an outage cannot fill
// the retained log with one repeated line.
void RemoteLinkLog::warnOnHeavyLoss(int lossPercent) {
    const bool heavyLoss = _linkUp && lossPercent >= LINK_LOSS_WARNING_PERCENT;
    if (heavyLoss && !_heavyLossLogged) {
        debugLogger.logf("[LINK] %d%% of commands undelivered on channel %u - reboot the remote to "
                         "rescan for a quieter one", lossPercent, static_cast<unsigned>(getSelectedChannel()));
    }
    _heavyLossLogged = heavyLoss;
}

void RemoteLinkLog::logHealthIfDue() {
    if (!DebugLogger::isDue(_healthLoggedAtMs, HEALTH_LOG_INTERVAL_MS)) return;
    const RadioDeliveryStats delivery = getRadioDeliveryStats();
    const uint32_t deliveredIncrease = takeCounterIncrease(_loggedDeliveredCount, delivery.deliveredCount);
    const uint32_t undeliveredIncrease = takeCounterIncrease(_loggedUndeliveredCount,
                                                             delivery.undeliveredCount);
    const TelemetryLink::ReportWindow reports = telemetryLink.takeReportWindow();

    logOwnHealth(reports, deliveredIncrease, undeliveredIncrease);
    if (telemetryLink.getReceivedCount() > 0) logCarHealth(reports);
    warnOnHeavyLoss(computeLossPercent(deliveredIncrease, undeliveredIncrease));

    _tickGaps.startWindow();
    startLowestBatteryWindow();
}

void RemoteLinkLog::update(unsigned long now) {
    _tickGaps.notePass(now);
    logLinkTransitions(now);
    logCarRestart();
    logProtocolMismatch();
    logHealthIfDue();
}
