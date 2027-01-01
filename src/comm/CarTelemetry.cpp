#include "CarTelemetry.h"
#include "comm/ChannelScanner.h"
#include "comm/DataTypes.h"
#include "comm/FirmwareVersion.h"
#include "comm/LinkQualityLogic.h"
#include "config/DebugConfig.h"
#include "config/WifiConfig.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"

static constexpr unsigned long LONGEST_REPORTABLE_LOOP_MS = UINT8_MAX;
static constexpr unsigned long LONGEST_REPORTABLE_UPTIME_SECONDS = UINT16_MAX;
static constexpr unsigned long MILLIS_PER_SECOND = 1000;

static uint16_t getCappedUptimeSeconds() {
    const unsigned long uptimeSeconds = millis() / MILLIS_PER_SECOND;
    return static_cast<uint16_t>(uptimeSeconds > LONGEST_REPORTABLE_UPTIME_SECONDS
                                 ? LONGEST_REPORTABLE_UPTIME_SECONDS : uptimeSeconds);
}

void sendCarTelemetry(const CarLinkStatus& status) {
    static uint16_t nextSequenceNumber = 0;
    TelemetryData telemetry{};
    telemetry.protocolVersion = LINK_PROTOCOL_VERSION;
    telemetry.sequenceNumber = nextSequenceNumber++;
    telemetry.linkMode = encodeLinkMode(status.reportedLinkMode);
    telemetry.resetReason = getCurrentResetReason();
    telemetry.isArmed = status.isArmed ? 1 : 0;
    telemetry.batteryMillivolts = getBatteryMillivolts();
    telemetry.lowestBatteryMillivolts = getLowestBatteryMillivolts();
    telemetry.echoTimestampMicros = status.echoTimestampMicros;
    telemetry.echoHeldMicros = status.echoHeldMicros;
    telemetry.failsafeTripCount = status.failsafeTripCount;
    telemetry.lostCommandCount = status.lostCommandCount;
    telemetry.commandRssiDbm = getPeerSignalStrengthDbm();
    telemetry.commandNoiseFloorDbm = getPeerNoiseFloorDbm();
    telemetry.longestLoopMs = static_cast<uint8_t>(
        status.longestLoopMs > LONGEST_REPORTABLE_LOOP_MS ? LONGEST_REPORTABLE_LOOP_MS : status.longestLoopMs);
    telemetry.wifiChannel = getSelectedChannel();
    telemetry.uptimeSeconds = getCappedUptimeSeconds();
    telemetry.firmwareVersion = getBuiltFirmwareVersion();
    sendFrame(TRANSMITTER_MAC, reinterpret_cast<const uint8_t*>(&telemetry), sizeof(telemetry));
}

// Each total is followed by how much it grew since the previous line, so one line
// shows the current rate without subtracting two.
bool logCarHealthIfDue(const CarLinkStatus& status) {
    static unsigned long lastLoggedAtMs = 0;
    static uint32_t loggedDeliveredCount = 0;
    static uint32_t loggedUndeliveredCount = 0;
    static uint32_t loggedLostCommandCount = 0;
    if (!DebugLogger::isDue(lastLoggedAtMs, HEALTH_LOG_INTERVAL_MS)) return false;

    const RadioDeliveryStats delivery = getRadioDeliveryStats();
    const PeerSignalWindow signal = takePeerSignalWindow();
    const unsigned long deliveredIncrease = takeCounterIncrease(loggedDeliveredCount, delivery.deliveredCount);
    const unsigned long undeliveredIncrease = takeCounterIncrease(loggedUndeliveredCount,
                                                                  delivery.undeliveredCount);
    const unsigned long lostCommandIncrease = takeCounterIncrease(loggedLostCommandCount,
                                                                  status.lostCommandCount);
    debugLogger.logStatusf(StatusLineSlot::OwnHealth,
                           "[HEALTH] %s ch=%u rssi=%d low=%d noise=%ddBm lostCmds=%u(+%lu) failsafes=%u "
                           "telem ok=%lu(+%lu) fail=%lu(+%lu) batt=%u low=%umV loop=%lums heard=+%lu",
                           status.isArmed ? "armed" : "disarmed", static_cast<unsigned>(getSelectedChannel()),
                           static_cast<int>(signal.averageDbm), static_cast<int>(signal.lowestDbm),
                           static_cast<int>(getPeerNoiseFloorDbm()),
                           static_cast<unsigned>(status.lostCommandCount), lostCommandIncrease,
                           static_cast<unsigned>(status.failsafeTripCount),
                           static_cast<unsigned long>(delivery.deliveredCount), deliveredIncrease,
                           static_cast<unsigned long>(delivery.undeliveredCount), undeliveredIncrease,
                           static_cast<unsigned>(getBatteryMillivolts()),
                           static_cast<unsigned>(getLowestBatteryMillivolts()), status.longestLoopMs,
                           static_cast<unsigned long>(signal.inspectedFrameCount));
    startLowestBatteryWindow();
    return true;
}
