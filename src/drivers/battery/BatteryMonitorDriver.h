#pragma once
#include <stdint.h>

void initBatteryMonitor();
void updateBatteryMonitor(); // call every loop(): non-blocking, samples on an interval
uint16_t getBatteryMillivolts(); // smoothed pack voltage; 0 until the first sample
float getBatteryVoltage();
