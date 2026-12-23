#include "JoystickSender.h"
#include "config/ControlConfig.h"
#include "drivers/controls/InputConditioningLogic.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/PacketTrace.h"
#include "drivers/radio/EspNowDriver.h"
#include "app/persistence/SettingsStore.h"
#include <Arduino.h>

JoystickSender joystickSender;

// The conditioned command: deadzone removed, expo/rate/floor applied, and the
// result normalised onto the fixed wire scale so the car needs to know nothing about
// which sticks are fitted. The drive mode supplies the throttle's rate and floor,
// which is the whole of the speed limit.
VehicleData JoystickSender::buildCommand(int joystickX, int joystickY,
                                         const RuntimeSettings& settings, unsigned long now) {
    const AxisTuning& steering = settings.steering;
    const AxisTuning& throttle = settings.throttle;
    const ThrottleLimit limit = throttleLimitForDriveMode(settings.driveMode,
                                                          throttle.ratePerMille);
    return VehicleData{
        conditionAxis(joystickX, steering.centerRaw, steering.minRaw, steering.maxRaw,
                      steering.deadzoneRaw, steering.expoPerMille, steering.ratePerMille,
                      RESPONSE_NO_FLOOR),
        conditionAxis(joystickY, throttle.centerRaw, throttle.minRaw, throttle.maxRaw,
                      throttle.deadzoneRaw, throttle.expoPerMille, limit.ratePerMille,
                      limit.floorPerMille),
        static_cast<uint32_t>(now),
        0,
    };
}

void JoystickSender::send(int joystickX, int joystickY, const uint8_t* mac) {
    const unsigned long now = millis();
    const RuntimeSettings& settings = activeSettings();

    const JoystickRest rest{{settings.steering.centerRaw, settings.steering.deadzoneRaw},
                            {settings.throttle.centerRaw, settings.throttle.deadzoneRaw}};
    if (!shouldSendJoystickSample(_sendState, joystickX, joystickY, now, rest)) return;

    debugLogger.logJoystick(joystickX, joystickY);
    const VehicleData data = buildCommand(joystickX, joystickY, settings, now);
    sendData(data, mac);

    if (isPacketTraceEnabled()) {
        debugLogger.logf("[TRACE] TX cmd x=%d y=%d ts=%lu",
                         joystickX, joystickY, static_cast<unsigned long>(data.txTimestampMs));
    }

    _sentCount++;
    _sendState = afterJoystickSend(_sendState, joystickX, joystickY, now, rest);
}
