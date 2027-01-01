#pragma once

#include <stdint.h>
#include "comm/DataTypes.h"
#include "drivers/controls/HeldAxisRepeatLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"
#include "drivers/display/ScreenDriver.h"
#include "drivers/servo/ServoLogic.h"

// Servo calibration wizard: confirm the wheels are straight, trim the center, check
// the steering direction, then set how far the servo travels to each side. From the
// direction step on the servo is held at full lock, so a wrong direction and every
// limit adjustment are seen on the linkage. The left stick's Y steps the value (held,
// it keeps stepping), a double tap swaps the direction, a tap advances, and nothing
// is stored until the last step is confirmed.
class ServoCalibrationScreen {
public:
    void begin();
    VehicleData update(int rawY, NavigationGesture gesture);
    bool isComplete() const;

private:
    enum class State : uint8_t { AlignCenter, TrimCenter, Direction, LeftLimit, RightLimit, Complete };
    State _state = State::AlignCenter;

    ServoCalibration _calibration{};
    HeldAxisRepeatState _stepState{};
    bool _isPictureOutdated = true;

    void stepActiveValue(int direction);
    void advanceToNextStep();
    int getHeldSteeringCommand() const;

    void sendPictureIfOutdated();
    void showActiveStep() const;
    void showTravelLimit(ScreenDriver& driver, uint8_t step, const char* side,
                         int travelMicros, const char* tapAction) const;
    void showResult(ScreenDriver& driver) const;
};
