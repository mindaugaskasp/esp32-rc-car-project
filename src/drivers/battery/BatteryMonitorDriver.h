#pragma once
#include <stdint.h>

void initBatteryMonitor();
void updateBatteryMonitor(); // call every loop(): non-blocking, samples on an interval
uint16_t getBatteryMillivolts(); // smoothed pack voltage; 0 until the first sample
// Lowest unsmoothed sample since startLowestBatteryWindow(): a sag under load that the
// smoothed value hides.
uint16_t getLowestBatteryMillivolts();
void startLowestBatteryWindow();
float getBatteryVoltage();
