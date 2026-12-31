#include "SettingsStore.h"
#include "app/persistence/SettingsSchema.h"
#include "drivers/debug/DebugLogger.h"
#include "comm/VehicleCommandSender.h"
#include <Preferences.h>

static Preferences preferences;
static RuntimeSettings settings = defaultRuntimeSettings();
static bool storageOpen = false;

// Writing every field on any save costs nothing: NVS skips a write whose value is
// unchanged, and a save only ever follows a deliberate menu action.
static void writeAllFields() {
    if (!storageOpen) return;
    for (uint8_t field = 0; field < settingsFieldCount(); field++) {
        preferences.putInt(SETTINGS_SCHEMA[field].key, SETTINGS_SCHEMA[field].read(settings));
    }
    preferences.putUInt(SETTINGS_KEY_SCHEMA_VERSION, SETTINGS_SCHEMA_VERSION);
}

// A key that is absent leaves its field at the compiled-in default, which is what
// makes adding a row to the schema backward compatible.
static void readAllFields() {
    settings = defaultRuntimeSettings();
    for (uint8_t field = 0; field < settingsFieldCount(); field++) {
        const SettingsField& stored = SETTINGS_SCHEMA[field];
        if (!preferences.isKey(stored.key)) continue;
        stored.write(settings, preferences.getInt(stored.key, stored.read(settings)));
    }
    settings = sanitizedRuntimeSettings(settings);
}

void previewServoCalibration(const ServoCalibration& calibration) {
    setOutgoingServoCalibration(calibration);
}

void endServoCalibrationPreview() {
    previewServoCalibration(settings.servo);
}

static void seedWithDefaults() {
    settings = defaultRuntimeSettings();
    preferences.clear();
    writeAllFields();
}

static void loadStoredSettings() {
    storageOpen = preferences.begin(SETTINGS_NAMESPACE, /*readOnly=*/false);
    if (!storageOpen) {
        // Without storage the remote still has to fly: run on the compiled defaults.
        settings = defaultRuntimeSettings();
        debugLogger.log("[SETTINGS] NVS unavailable - running on firmware defaults");
        return;
    }

    if (preferences.getUInt(SETTINGS_KEY_SCHEMA_VERSION, 0) != SETTINGS_SCHEMA_VERSION) {
        seedWithDefaults();
        debugLogger.logf("[SETTINGS] No usable record - seeded defaults (schema v%u)",
                         static_cast<unsigned>(SETTINGS_SCHEMA_VERSION));
        return;
    }

    readAllFields();
    dumpSettings();
}

void initSettingsStore() {
    loadStoredSettings();
    endServoCalibrationPreview();
}

const RuntimeSettings& activeSettings() {
    return settings;
}

void dumpSettings() {
    debugLogger.logf("[SETTINGS] schema v%u, %u fields:",
                     static_cast<unsigned>(SETTINGS_SCHEMA_VERSION),
                     static_cast<unsigned>(settingsFieldCount()));
    for (uint8_t field = 0; field < settingsFieldCount(); field++) {
        debugLogger.logf("[SETTINGS]   %-12s = %d", SETTINGS_SCHEMA[field].key,
                         SETTINGS_SCHEMA[field].read(settings));
    }
}

void saveDriveMode(DriveMode driveMode) {
    settings.driveMode = driveMode;
    writeAllFields();
    debugLogger.logf("[SETTINGS] Saved drive mode: %s", driveModeName(driveMode));
}

void saveSteeringTuning(const AxisTuning& tuning) {
    settings.steering = sanitizedAxisTuning(tuning);
    writeAllFields();
    debugLogger.log("[SETTINGS] Saved steering axis");
}

void saveThrottleTuning(const AxisTuning& tuning) {
    settings.throttle = sanitizedAxisTuning(tuning);
    writeAllFields();
    debugLogger.log("[SETTINGS] Saved throttle axis");
}

void saveServoCalibration(const ServoCalibration& calibration) {
    settings.servo = sanitizedServoCalibration(calibration);
    writeAllFields();
    endServoCalibrationPreview();
    debugLogger.logf("[SETTINGS] Saved servo: trim %+d us, left %d us, right %d us, %s",
                     settings.servo.trimMicros, settings.servo.leftTravelMicros,
                     settings.servo.rightTravelMicros,
                     settings.servo.isDirectionReversed ? "reversed" : "normal");
}

void savePinionTeeth(int pinionTeeth) {
    settings.driveTrain.pinionTeeth = clampPinionTeeth(pinionTeeth);
    writeAllFields();
    debugLogger.logf("[SETTINGS] Saved pinion: %dT", settings.driveTrain.pinionTeeth);
}

void saveCarBatteryCellCount(int cellCount) {
    settings.driveTrain.batteryCellCount = clampCarBatteryCellCount(cellCount);
    writeAllFields();
    debugLogger.logf("[SETTINGS] Saved car battery: %dS", settings.driveTrain.batteryCellCount);
}

void resetSettingsToDefaults() {
    seedWithDefaults();
    endServoCalibrationPreview();
    debugLogger.log("[SETTINGS] Reset to firmware defaults");
    dumpSettings();
}
