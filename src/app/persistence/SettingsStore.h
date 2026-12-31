#pragma once

#include "drivers/controls/RuntimeSettingsLogic.h"

// NVS-backed settings for the transmitter. Stored format, version and
// read-an-older-record policy: app/persistence/SettingsSchema.h.

// Must run before anything reads a setting; seeds defaults when storage is empty.
void initSettingsStore();

const RuntimeSettings& activeSettings();

// Each applies the change and writes it. Callers must be deliberate user actions,
// never per-tick: NVS is wear-levelled but not free.
void saveDriveMode(DriveMode driveMode);
void saveSteeringTuning(const AxisTuning& tuning);
void saveThrottleTuning(const AxisTuning& tuning);
void saveServoCalibration(const ServoCalibration& calibration);
void savePinionTeeth(int pinionTeeth);
void saveCarBatteryCellCount(int cellCount);

// Sends a calibration to the car without storing it, so the wheels show it while it
// is tuned; ending the preview puts the saved one back on the wire.
void previewServoCalibration(const ServoCalibration& calibration);
void endServoCalibrationPreview();

void resetSettingsToDefaults();
void dumpSettings();
