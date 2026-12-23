#include "CarTelemetry.h"
#include "comm/DataTypes.h"
#include "config/DebugConfig.h"
#include "config/WifiConfig.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include <esp_system.h>

void sendCarTelemetry(const CarLinkStatus& status) {
    TelemetryData telemetry{};
    telemetry.protocolVersion = LINK_PROTOCOL_VERSION;
    telemetry.linkMode = linkModeToWire(status.reportedLinkMode);
    telemetry.resetReason = static_cast<uint8_t>(esp_reset_reason());
    telemetry.isArmed = status.isArmed ? 1 : 0;
    telemetry.batteryMillivolts = getBatteryMillivolts();
    telemetry.echoHeldMs = status.echoHeldMs;
    telemetry.echoTimestampMs = status.echoTimestampMs;
    telemetry.failsafeTripCount = status.failsafeTripCount;
    telemetry.lostCommandCount = status.lostCommandCount;
    telemetry.commandRssiDbm = getPeerSignalStrengthDbm();
    sendFrame(TRANSMITTER_MAC, reinterpret_cast<const uint8_t*>(&telemetry), sizeof(telemetry));
}

void logCarHealthIfDue(const CarLinkStatus& status, unsigned long longestLoopMs) {
    static unsigned long lastLoggedAtMs = 0;
    if (!DebugLogger::isDue(lastLoggedAtMs, HEALTH_LOG_INTERVAL_MS)) return;
    const RadioDeliveryStats delivery = getRadioDeliveryStats();
    debugLogger.logf("[HEALTH] %s rssi=%ddBm lostCmds=%u failsafes=%u telemetry ok=%lu fail=%lu "
                     "batt=%umV loopMax=%lums",
                     status.isArmed ? "armed" : "disarmed",
                     static_cast<int>(getPeerSignalStrengthDbm()),
                     static_cast<unsigned>(status.lostCommandCount),
                     static_cast<unsigned>(status.failsafeTripCount),
                     static_cast<unsigned long>(delivery.deliveredCount),
                     static_cast<unsigned long>(delivery.undeliveredCount),
                     static_cast<unsigned>(getBatteryMillivolts()), longestLoopMs);
}
