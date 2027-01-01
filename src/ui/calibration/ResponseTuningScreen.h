#pragma once

#include <stdint.h>
#include "comm/DataTypes.h"
#include "ui/calibration/ResponseTuningLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"
#include "drivers/display/ScreenDriver.h"

// Live tuner of one axis: the car follows its stick through the values being tried, while
// the other stick adjusts the selected one. In Feel a tap goes on to the next value. A
// double tap saves, and prints the matching #define lines for JoystickConfig.h.
class ResponseTuningScreen {
public:
    void begin(TuningAxis axis, TuningTopic topic);
    VehicleData update(int rawX, int rawY, NavigationGesture gesture);
    bool isComplete() const;

private:
    enum class State : uint8_t { Adjusting, Confirmed };

    TuningAxis _axis = TuningAxis::Throttle;
    TuningTopic _topic = TuningTopic::Feel;
    State _state = State::Adjusting;
    TuningParameter _selected = TuningParameter::Deadzone;

    AxisTuning _tuning{}; // the saved calibration with the values being tried

    unsigned long _lastAdjustMs = 0;

    static constexpr int DEADZONE_STEP = 2;
    static constexpr int CURVE_STEP = 10; // expo/rate step per adjust tick (per-mille)
    static constexpr int ADJUST_THRESHOLD_RAW = 800; // free-stick deflection to start adjusting
    static constexpr unsigned long ADJUST_INTERVAL_MS = 40; // repeat cadence while held

    int getDriveAxisRaw(int rawX, int rawY) const;
    int getAdjustAxisRaw(int rawX, int rawY) const;
    int getAdjustCenter() const;
    VehicleData buildDriveCommand(int conditionedDrive) const;

    void applyAdjust(int adjustRaw, unsigned long now);
    void confirm();

    void showAdjusting(int driveRaw);
    void drawFeel(ScreenDriver& driver, int command) const;
    void showConfirmed();
    void printResults() const;
};
