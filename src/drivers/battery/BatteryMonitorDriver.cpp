#include "BatteryMonitorDriver.h"
#include "BatteryLogic.h"
#include <config/controller/Esp32Pins.h>
#include <config/ControlConfig.h>
#include <Arduino.h>

static unsigned long lastSampleTimeMs = 0;
static int smoothedMillivolts = -1; // negative = filter not primed (see BatteryLogic.h)
static int lowestMillivolts = 0;

static int readBatteryMillivolts() {
    // Burst-average: motor PWM couples noise onto the battery rail, and
    // analogReadMilliVolts already applies the factory ADC calibration.
    long burstSumMillivolts = 0;
    for (int readIndex = 0; readIndex < BATTERY_ADC_BURST_READS; readIndex++) {
        burstSumMillivolts += static_cast<long>(analogReadMilliVolts(BATTERY_SENSE_PIN));
    }
    const int adcMillivolts = static_cast<int>(burstSumMillivolts / BATTERY_ADC_BURST_READS);
    const int packMillivolts = computeBatteryMillivoltsFromAdc(adcMillivolts,
                                                               BATTERY_DIVIDER_TOP_OHMS, BATTERY_DIVIDER_BOTTOM_OHMS);
    return applyBatteryCalibration(packMillivolts, BATTERY_CALIBRATION_PER_MILLE);
}

void initBatteryMonitor() {
    // Prime the filter so the very first telemetry frame carries a real voltage
    // instead of 0.0 for the first sample interval.
    smoothedMillivolts = readBatteryMillivolts();
    lowestMillivolts = smoothedMillivolts;
    lastSampleTimeMs = millis();
}

void updateBatteryMonitor() {
    const unsigned long now = millis();
    if (now - lastSampleTimeMs < BATTERY_SAMPLE_INTERVAL_MS) return;
    lastSampleTimeMs = now;
    const int sampleMillivolts = readBatteryMillivolts();
    if (sampleMillivolts < lowestMillivolts) lowestMillivolts = sampleMillivolts;
    smoothedMillivolts = computeSmoothedBatteryMillivolts(smoothedMillivolts, sampleMillivolts,
                                                          BATTERY_SMOOTHING_NUM, BATTERY_SMOOTHING_DEN);
}

uint16_t getLowestBatteryMillivolts() {
    return static_cast<uint16_t>(lowestMillivolts);
}

void startLowestBatteryWindow() {
    lowestMillivolts = getBatteryMillivolts();
}

uint16_t getBatteryMillivolts() {
    if (smoothedMillivolts < 0) return 0;
    return static_cast<uint16_t>(smoothedMillivolts);
}

float getBatteryVoltage() {
    return static_cast<float>(getBatteryMillivolts()) / 1000.0f;
}
