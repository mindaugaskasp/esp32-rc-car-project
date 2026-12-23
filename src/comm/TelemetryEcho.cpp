#include "TelemetryEcho.h"
#include "config/DebugConfig.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/hall/HallSensorDriver.h"
#include <esp_now.h>

void sendTelemetryEcho(const uint8_t* mac, const VehicleData& command, LinkPhyMode ackLinkMode) {
    TelemetryData telemetry;
    telemetry.batteryVoltage = getBatteryVoltage();
    telemetry.speedRpm = getMotorRpm();
    telemetry.echoTimestampMs = command.txTimestampMs;
    telemetry.linkMode = linkModeToWire(ackLinkMode);

    if (DEBUG_PACKET_TRACE) {
        debugLogger.logf("Received data: servo=%d esc=%d", command.servoPosition, command.escSpeed);
    }

    const esp_err_t result = esp_now_send(mac, reinterpret_cast<const uint8_t*>(&telemetry),
                                          sizeof(telemetry));
    if (result != ESP_OK) {
        debugLogger.logf("Telemetry send failed: %d", result);
    } else if (DEBUG_PACKET_TRACE) {
        debugLogger.log("Telemetry packet sent back to sender");
    }
}
