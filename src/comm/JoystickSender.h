#pragma once
#include <stdint.h>
#include "comm/DataTypes.h"
#include "drivers/controls/RuntimeSettingsLogic.h"
#include "comm/JoystickSendLogic.h"

// Transmits joystick samples to the car, suppressing repeats while the sticks are
// idle. The send rules — including the repeated return-to-neutral that keeps a
// dropped packet from stranding the car on a stale throttle — live in
// comm/JoystickSendLogic.h.
//
// Every tuned value it shapes a command with (drive mode, deadzones, expo, rate)
// is read from the settings store on each send, so a change made in a menu takes
// effect on the very next command with nothing to keep in sync here.
class JoystickSender {
public:
    void send(int joystickX, int joystickY, const uint8_t* mac);

    uint32_t getSentCount() const { return _sentCount; }

private:
    static VehicleData buildCommand(int joystickX, int joystickY, const RuntimeSettings& settings,
                                    unsigned long now);

    JoystickSendState _sendState{};
    uint32_t _sentCount = 0;
};

extern JoystickSender joystickSender;
