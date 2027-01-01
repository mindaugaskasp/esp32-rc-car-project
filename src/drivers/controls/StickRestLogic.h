#pragma once

#include "config/JoystickConfig.h"
#include "drivers/controls/RuntimeSettingsLogic.h"

// Whether the sticks are at rest. Passed in rather than read from config: both values are
// tunable at runtime, and every caller must use the same ones the conditioning does.

struct AxisRest {
    int centerRaw;
    int deadzoneRaw;
};

struct JoystickRest {
    AxisRest steering;
    AxisRest throttle;
};

inline JoystickRest buildJoystickRest(const RuntimeSettings& settings) {
    return {{settings.steering.centerRaw, settings.steering.deadzoneRaw},
            {settings.throttle.centerRaw, settings.throttle.deadzoneRaw}};
}

inline bool isAxisAtRest(int raw, const AxisRest& rest) {
    const int deflection = raw > rest.centerRaw ? raw - rest.centerRaw : rest.centerRaw - raw;
    return deflection <= rest.deadzoneRaw;
}

// Each stick is a separate part with its own measured rest point, so neutrality is
// judged per axis against its own centre. Sharing one centre across both axes
// misclassifies a deflected throttle as neutral whenever the two differ.
inline bool isJoystickAtRest(int joystickX, int joystickY, const JoystickRest& rest) {
    return isAxisAtRest(joystickX, rest.steering) && isAxisAtRest(joystickY, rest.throttle);
}

// The rest a stick must leave to count as touched on purpose. Well past the jitter a
// deadzone covers, but never inside the deadzone of a worn stick.
inline AxisRest buildTouchRest(const AxisRest& rest) {
    return {rest.centerRaw, rest.deadzoneRaw > STICK_TOUCH_DEFLECTION_RAW ? rest.deadzoneRaw : STICK_TOUCH_DEFLECTION_RAW};
}

inline JoystickRest buildTouchRest(const JoystickRest& rest) {
    return {buildTouchRest(rest.steering), buildTouchRest(rest.throttle)};
}

// The left stick moves the menu and drives the car. One still held when a driving screen
// opens reads as at rest until it has been let go once.
struct ThrottleGate {
    bool isWaitingForRelease;
};

inline int applyThrottleGate(ThrottleGate& gate, int throttleRaw, const AxisRest& throttleRest) {
    if (isAxisAtRest(throttleRaw, buildTouchRest(throttleRest))) gate.isWaitingForRelease = false;
    return gate.isWaitingForRelease ? throttleRest.centerRaw : throttleRaw;
}
