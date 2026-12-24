#pragma once

// Battery voltage sensing: a resistor divider from the pack to BATTERY_SENSE_PIN,
// sharing the ESP32's ground. Vbat = Vpin × (TOP + BOTTOM) / BOTTOM.
// Kept as #define for native-test / Arduino parity — see CLAUDE.md.
//
// The remote's 1S cell runs through a hand-built 100k/100k divider (Vpin × 2): a
// full cell (4.2V) puts 2.1V on the pin. The car's 2S pack runs through the common
// "Voltage Sensor" module (marked VCC<25V), a fixed 30k/7.5k divider (Vpin × 5): a
// full pack (8.4V) puts 1.68V on the pin. Both are inside the ADC's calibrated
// range at the default 11dB attenuation (accurate up to ~2.5V).
//
// The per-mille trim is applied after the divider math: measure the pack with a
// multimeter and scale until the displayed voltage matches (1000 = no correction).
// It absorbs that board's resistor tolerance and any residual ADC calibration
// error. (Native tests take the receiver branch.)
#ifdef IS_TRANSMITTER
#define BATTERY_DIVIDER_TOP_OHMS 100000L
#define BATTERY_DIVIDER_BOTTOM_OHMS 100000L
#define BATTERY_CALIBRATION_PER_MILLE 1017 // multimeter 3.640V with the remote on, against 3.58V displayed
#else
#define BATTERY_DIVIDER_TOP_OHMS 30000L
#define BATTERY_DIVIDER_BOTTOM_OHMS 7500L
#define BATTERY_CALIBRATION_PER_MILLE 1000
#endif

// Sampling cadence and noise handling. Each sample averages a burst of ADC
// reads (motor PWM couples noise onto the rail), then an EMA smooths across
// samples: NUM/DEN = weight of the newest sample. The interval is short so the
// lowest sample of a health window catches a sag under throttle; the weight is
// small so the displayed voltage still settles over about a second and a half.
#define BATTERY_SAMPLE_INTERVAL_MS 100
#define BATTERY_ADC_BURST_READS 8
#define BATTERY_SMOOTHING_NUM 1
#define BATTERY_SMOOTHING_DEN 16

// Cells in series, for the charge percentage (see batteryPercentFromMillivolts in
// BatteryLogic.h). Car: 2S LiPo. Remote: 1S Li-ion.
#define BATTERY_CAR_CELL_COUNT 2
#define BATTERY_REMOTE_CELL_COUNT 1

// The shown percentage only changes once the estimate is this far from it (see
// steadiedBatteryPercent in BatteryLogic.h), so measurement noise does not flip it.
#define BATTERY_PERCENT_HYSTERESIS 2

// Low-voltage warning thresholds (home screen charge reminder, see
// updateLowVoltageWarning in BatteryLogic.h): 3.5V per cell on both boards. Once
// tripped the warning clears only HYSTERESIS above the threshold, so a pack sagging
// under throttle load and rebounding at idle doesn't flicker the alert.
#define BATTERY_CAR_LOW_MILLIVOLTS 7000
#define BATTERY_REMOTE_LOW_MILLIVOLTS 3500
#define BATTERY_WARNING_HYSTERESIS_MILLIVOLTS 150
