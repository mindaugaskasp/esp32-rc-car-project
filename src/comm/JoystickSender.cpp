#include "JoystickSender.h"
#include "comm/VehicleCommandSender.h"
#include "config/ControlConfig.h"
#include "drivers/controls/InputConditioningLogic.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/PacketTrace.h"
#include <Arduino.h>

JoystickSender joystickSender;

// The conditioned command: deadzone removed, expo/rate/floor applied, and the
// result normalised onto the fixed wire scale so the car needs to know nothing about
// which sticks are fitted. The drive mode supplies the throttle's rate and floor,
// which is the whole of the speed limit.
VehicleData JoystickSender::buildStickCommand(int joystickX, int joystickY,
                                              const RuntimeSettings& settings) {
    const AxisTuning& steering = settings.steering;
    const AxisTuning& throttle = settings.throttle;
    const ThrottleLimit limit = buildThrottleLimitForDriveMode(settings.driveMode, throttle.ratePerMille,
                                                               settings.driveTrain);
    return buildCommand(
        computeConditionedAxis(joystickX, steering.centerRaw, steering.minRaw, steering.maxRaw,
                               steering.deadzoneRaw, steering.expoPerMille, steering.ratePerMille,
                               RESPONSE_NO_FLOOR),
        computeConditionedAxis(joystickY, throttle.centerRaw, throttle.minRaw, throttle.maxRaw,
                               throttle.deadzoneRaw, throttle.expoPerMille, limit.ratePerMille,
                               limit.floorPerMille));
}

void JoystickSender::send(int joystickX, int joystickY, const RuntimeSettings& settings) {
    const unsigned long now = millis();
    const JoystickRest rest = buildJoystickRest(settings);
    if (!shouldSendJoystickSample(_sendState, joystickX, joystickY, now, rest)) return;

    debugLogger.logJoystick(joystickX, joystickY);
    sendVehicleCommand(buildStickCommand(joystickX, joystickY, settings));
    if (isPacketTraceEnabled()) debugLogger.logSamplef("[TRACE] TX cmd x=%d y=%d", joystickX, joystickY);

    _sendState = buildStateAfterJoystickSend(_sendState, joystickX, joystickY, now, rest);
}
