#pragma once

#include <stddef.h>
#include "drivers/controls/RuntimeSettingsLogic.h"

// NVS-backed settings for the transmitter. Stored format, version and
// read-an-older-record policy: app/persistence/SettingsSchema.h.

// Must run before anything reads a setting; seeds defaults when storage is empty.
void initSettingsStore();

const RuntimeSettings& getActiveSettings();

// Each puts the change in force at once and leaves it to be written to flash, which
// app/persistence/RecordKeeper.h does as soon as the sticks are at rest. Callers must be
// deliberate user actions, never per-tick: NVS is wear-levelled but not free.
void saveDriveMode(DriveMode driveMode);
void saveSteeringTuning(const AxisTuning& tuning);
void saveThrottleTuning(const AxisTuning& tuning);
void saveServoCalibration(const ServoCalibration& calibration);
void savePinionTeeth(int pinionTeeth);
void saveCarBatteryCellCount(int cellCount);
void saveAutoSleep(bool isOn);
void saveSleepIdleSeconds(int idleSeconds);

// Sends a calibration to the car without storing it, so the wheels show it while it
// is tuned; ending the preview puts the saved one back on the wire.
void previewServoCalibration(const ServoCalibration& calibration);
void endServoCalibrationPreview();

bool hasUnsavedSettings();
void writeSettings();

// For the list of all settings, in the order of the schema.
uint8_t getSettingCount();
const char* getSettingLabel(uint8_t index);
void formatSettingValue(uint8_t index, char* text, size_t textSize);

void resetSettingsToDefaults();
void dumpSettings();
