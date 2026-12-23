#pragma once

#include <stdint.h>
#include "comm/DataTypes.h"
#include "ui/calibration/ResponseTuningLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"



// Live "feel" tuner: the tuned actuator moves in real time while you shape its
// response. The drive stick commands the actuator through the in-progress deadzone
// + expo + rate; the free stick nudges the selected parameter; a tap cycles
// Deadzone -> Expo -> Rate and a double tap confirms. On confirm it prints the
// resulting #define lines to serial for copying into JoystickConfig.h.
class ResponseTuningScreen {
public:
    void begin(TuningAxis axis);
    VehicleData update(int rawX, int rawY, NavigationGesture gesture);
    bool isComplete() const;

private:
    enum class State : uint8_t { Adjusting, Confirmed };

    TuningAxis _axis = TuningAxis::Throttle;
    State _state = State::Adjusting;
    TuningParameter _selected = TuningParameter::Deadzone;

    int _deadzone = 0;
    int _expo = 0;
    int _rate = 0;

    unsigned long _lastAdjustMs = 0;

    static constexpr int DEADZONE_STEP = 2;
    static constexpr int CURVE_STEP = 10; // expo/rate step per adjust tick (per-mille)
    static constexpr int ADJUST_THRESHOLD_RAW = 800; // free-stick deflection to start adjusting
    static constexpr unsigned long ADJUST_INTERVAL_MS = 40; // repeat cadence while held

    int driveAxisRaw(int rawX, int rawY) const;
    int adjustAxisRaw(int rawX, int rawY) const;
    int driveCenter() const;
    int adjustCenter() const;
    int conditionedCommand(int driveRaw) const;
    VehicleData buildCommand(int conditionedDrive, uint32_t now) const;

    void applyAdjust(int adjustRaw, unsigned long now);
    void confirm();

    void showAdjusting(int conditionedDrive);
    void showConfirmed();
    void printResults() const;

    int selectedValue() const;
};
