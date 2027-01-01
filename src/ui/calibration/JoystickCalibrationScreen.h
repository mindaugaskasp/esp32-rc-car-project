#pragma once

#include <stdint.h>
#include "comm/DataTypes.h"
#include "drivers/controls/NavigationGestureLogic.h"

class JoystickCalibrationScreen {
public:
    void begin();
    VehicleData update(int rawX, int rawY, NavigationGesture gesture);
    bool isComplete() const;

private:
    // Per-axis flow: measure center, then sweep X, then sweep Y as separate steps
    // so each axis is calibrated on its own and its low/high is shown in isolation.
    // The two sweep steps are advanced manually with a tap (no timer) so the user
    // can take their time hitting each extreme.
    enum class State : uint8_t { Release, MeasureCenter, SweepX, SweepY, Complete };
    State _state = State::Release;
    unsigned long _stateEnteredAt = 0;
    long _sumX = 0, _sumY = 0;
    int _sampleCount = 0;
    int _centerX = ADC_MIDPOINT_RAW, _centerY = ADC_MIDPOINT_RAW;
    int _minX = ADC_MAX_RAW, _maxX = 0;
    int _minY = ADC_MAX_RAW, _maxY = 0;
    // Resting jitter captured during MeasureCenter — drives the suggested deadzone.
    int _restMinX = ADC_MAX_RAW, _restMaxX = 0;
    int _restMinY = ADC_MAX_RAW, _restMaxY = 0;

    void enterState(State next, unsigned long now);
    static void sampleRest(int raw, int& restMin, int& restMax);
    void updateRelease(unsigned long elapsed, unsigned long now);
    void updateMeasureCenter(int rawX, int rawY, unsigned long elapsed, unsigned long now);
    void updateSweepX(int rawX, bool advance, unsigned long now);
    void updateSweepY(int rawY, bool advance, unsigned long now);

    void showRelease(int secondsLeft);
    void showMeasuring(int progressRaw);
    void showSweepX(int rawX) const;
    void showSweepY(int rawY) const;
    void showResult() const;
    void saveResults() const;
    void printResults() const;
};
