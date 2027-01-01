#include "CarFaultLog.h"
#include "comm/ChannelScanner.h"
#include "comm/TelemetryLink.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/FaultLog.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/radio/RadioLinkMonitor.h"

CarFaultLog carFaultLog;

static constexpr unsigned long LOSS_WINDOW_MS = 5000;

static CarStart getCarStart(uint8_t resetReason) {
    if (isUnplannedReset(resetReason)) return CarStart::Unplanned;
    return isPowerOnReset(resetReason) ? CarStart::PowerOn : CarStart::Asked;
}

void CarFaultLog::logReportFault(unsigned long now) {
    if (!telemetryLink.hasFreshReport()) return;
    const TelemetryData report = telemetryLink.getLatest();
    const CarState car{getCarStart(report.resetReason), report.resetReason, report.uptimeSeconds, report.failsafeTripCount};
    const FaultFinding finding = _monitor.processReport(car, now);
    if (finding.fault != Fault::None) logFault(finding.fault, finding.detail);
}

void CarFaultLog::logLossFaultIfDue(unsigned long now) {
    if (now - _windowStartedAtMs < LOSS_WINDOW_MS) return;
    _windowStartedAtMs = now;
    const RadioDeliveryStats delivery = getRadioDeliveryStats();
    const uint32_t delivered = takeCounterIncrease(_countedDelivered, delivery.deliveredCount);
    const uint32_t undelivered = takeCounterIncrease(_countedUndelivered, delivery.undeliveredCount);
    const FaultFinding finding = _monitor.processLossWindow(computeLossPercent(delivered, undelivered), now);
    if (finding.fault == Fault::None) return;
    debugLogger.logf("[LINK] %u%% of commands undelivered on channel %u - reboot the remote to "
                     "rescan for a quieter one", static_cast<unsigned>(finding.detail),
                     static_cast<unsigned>(getSelectedChannel()));
    logFault(finding.fault, finding.detail);
}

void CarFaultLog::logMismatchOnce() {
    if (_isMismatchLogged || !telemetryLink.hasProtocolMismatch()) return;
    _isMismatchLogged = true;
    logFault(Fault::NotCompatible, 0);
}

void CarFaultLog::update(unsigned long now) {
    logReportFault(now);
    logLossFaultIfDue(now);
    logMismatchOnce();
}
