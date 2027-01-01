#pragma once
#include "config/ControlConfig.h"

// Pure battery-voltage computation — no Arduino dep, testable natively.
// The driver feeds it calibrated ADC millivolts (analogReadMilliVolts);
// everything here is plain integer arithmetic in millivolts.

// Scales the divider tap voltage back up to battery voltage:
// Vbat = Vpin × (TOP + BOTTOM) / BOTTOM. Guards nonsense divider values.
inline int computeBatteryMillivoltsFromAdc(int adcMillivolts, long dividerTopOhms, long dividerBottomOhms) {
    if (adcMillivolts < 0) adcMillivolts = 0;
    if (dividerTopOhms < 0 || dividerBottomOhms <= 0) return 0;
    return static_cast<int>(static_cast<long>(adcMillivolts) * (dividerTopOhms + dividerBottomOhms)
           / dividerBottomOhms);
}

// Per-board trim for resistor tolerance / residual ADC error (1000 = identity).
inline int applyBatteryCalibration(int millivolts, int calibrationPerMille) {
    if (millivolts < 0 || calibrationPerMille <= 0) return 0;
    return static_cast<int>(static_cast<long>(millivolts) * calibrationPerMille / 1000);
}

// False for a reading no pack of this size can give, and for none at all.
inline bool isPackReading(int packMillivolts, int cellCount) {
    return packMillivolts > 0 && packMillivolts >= cellCount * BATTERY_LOWEST_CELL_MILLIVOLTS;
}

// Low-voltage warning latch with hysteresis: trips below the pack's threshold, clears
// only after recovering above threshold + hysteresis. No pack reading never warns.
inline bool updateLowVoltageWarning(bool wasLow, int packMillivolts, int cellCount) {
    if (!isPackReading(packMillivolts, cellCount)) return false;
    const int lowThresholdMillivolts = cellCount * BATTERY_LOW_CELL_MILLIVOLTS;
    if (wasLow) return packMillivolts < lowThresholdMillivolts + BATTERY_WARNING_HYSTERESIS_MILLIVOLTS;
    return packMillivolts < lowThresholdMillivolts;
}

// EMA across samples; NUM/DEN = weight of the newest sample. A negative
// previous value means "filter not primed yet" and adopts the sample directly.
// A nonzero delta always steps at least 1mV — integer rounding would otherwise
// park the filter 1mV away from a steady input forever.
inline int computeSmoothedBatteryMillivolts(int previousMillivolts, int sampleMillivolts,
                                            int smoothingNum, int smoothingDen) {
    if (previousMillivolts < 0) return sampleMillivolts;
    if (smoothingDen <= 0 || smoothingNum <= 0 || smoothingNum >= smoothingDen) return sampleMillivolts;
    const long weightedDelta = static_cast<long>(sampleMillivolts - previousMillivolts) * smoothingNum;
    const long rounded = weightedDelta >= 0 ? weightedDelta + smoothingDen / 2 : weightedDelta - smoothingDen / 2;
    long step = rounded / smoothingDen;
    if (step == 0 && sampleMillivolts != previousMillivolts) {
        step = sampleMillivolts > previousMillivolts ? 1 : -1;
    }
    return previousMillivolts + static_cast<int>(step);
}

struct CellChargePoint {
    int cellMillivolts;
    int percent;
};

// Resting voltage of one lithium cell against the charge left in it, lowest first.
// An estimate only: a cell under load reads lower than it rests, so the figure dips
// while driving and recovers at idle.
constexpr CellChargePoint LITHIUM_CELL_CHARGE_CURVE[] = {
    {3300, 0}, {3500, 5}, {3600, 12}, {3700, 25}, {3800, 45}, {3900, 65}, {4000, 80}, {4100, 90}, {4200, 100},
};
constexpr int LITHIUM_CELL_CHARGE_POINT_COUNT = sizeof(LITHIUM_CELL_CHARGE_CURVE) / sizeof(LITHIUM_CELL_CHARGE_CURVE[0]);

inline int computeBatteryPercentFromMillivolts(int packMillivolts, int cellCount) {
    if (cellCount <= 0) return 0;
    const int cellMillivolts = packMillivolts / cellCount;
    const CellChargePoint& empty = LITHIUM_CELL_CHARGE_CURVE[0];
    const CellChargePoint& full = LITHIUM_CELL_CHARGE_CURVE[LITHIUM_CELL_CHARGE_POINT_COUNT - 1];
    if (cellMillivolts <= empty.cellMillivolts) return empty.percent;
    if (cellMillivolts >= full.cellMillivolts) return full.percent;
    int upperIndex = 1;
    while (LITHIUM_CELL_CHARGE_CURVE[upperIndex].cellMillivolts < cellMillivolts) upperIndex++;
    const CellChargePoint& lower = LITHIUM_CELL_CHARGE_CURVE[upperIndex - 1];
    const CellChargePoint& upper = LITHIUM_CELL_CHARGE_CURVE[upperIndex];
    return lower.percent + (cellMillivolts - lower.cellMillivolts) * (upper.percent - lower.percent)
                               / (upper.cellMillivolts - lower.cellMillivolts);
}

// Holds the shown percentage until the estimate has moved a full hysteresis step
// away, so a reading hovering between two values does not flicker. A negative shown
// value means nothing is shown yet. Empty and full are always reached.
inline int computeSteadiedBatteryPercent(int shownPercent, int estimatedPercent, int hysteresisPercent) {
    if (shownPercent < 0) return estimatedPercent;
    const int emptyPercent = LITHIUM_CELL_CHARGE_CURVE[0].percent;
    const int fullPercent = LITHIUM_CELL_CHARGE_CURVE[LITHIUM_CELL_CHARGE_POINT_COUNT - 1].percent;
    if (estimatedPercent <= emptyPercent || estimatedPercent >= fullPercent) return estimatedPercent;
    const int change = estimatedPercent > shownPercent ? estimatedPercent - shownPercent : shownPercent - estimatedPercent;
    return change < hysteresisPercent ? shownPercent : estimatedPercent;
}
