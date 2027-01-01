#include "SettingsStore.h"
#include "app/persistence/SettingsSchema.h"
#include "drivers/debug/DebugLogger.h"
#include "comm/VehicleCommandSender.h"
#include <Preferences.h>

static Preferences preferences;
static RuntimeSettings settings = buildDefaultRuntimeSettings();
static bool storageOpen = false;
static bool isUnsaved = false;

// Writing every field on any save costs little: NVS skips a write whose value is
// unchanged, and a save only ever follows a deliberate menu action.
static void writeAllFields() {
    isUnsaved = false;
    if (!storageOpen) return;
    for (uint8_t field = 0; field < getSettingsFieldCount(); field++) {
        preferences.putInt(SETTINGS_SCHEMA[field].key, SETTINGS_SCHEMA[field].read(settings));
    }
    preferences.putUInt(SETTINGS_KEY_SCHEMA_VERSION, SETTINGS_SCHEMA_VERSION);
}

// A key that is absent leaves its field at the compiled-in default, which is what
// makes adding a row to the schema backward compatible.
static void readAllFields() {
    settings = buildDefaultRuntimeSettings();
    for (uint8_t field = 0; field < getSettingsFieldCount(); field++) {
        const SettingsField& stored = SETTINGS_SCHEMA[field];
        if (!preferences.isKey(stored.key)) continue;
        stored.write(settings, preferences.getInt(stored.key, stored.read(settings)));
    }
    settings = buildSanitizedRuntimeSettings(settings);
}

void previewServoCalibration(const ServoCalibration& calibration) {
    setOutgoingServoCalibration(calibration);
}

void endServoCalibrationPreview() {
    previewServoCalibration(settings.servo);
}

static void seedWithDefaults() {
    settings = buildDefaultRuntimeSettings();
    preferences.clear();
    writeAllFields();
}

static void loadStoredSettings() {
    storageOpen = preferences.begin(SETTINGS_NAMESPACE, /*readOnly=*/false);
    if (!storageOpen) {
        // Without storage the remote still has to fly: run on the compiled defaults.
        settings = buildDefaultRuntimeSettings();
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

const RuntimeSettings& getActiveSettings() {
    return settings;
}

bool hasUnsavedSettings() {
    return isUnsaved;
}

void writeSettings() {
    writeAllFields();
}

uint8_t getSettingCount() {
    return getSettingsFieldCount();
}

const char* getSettingLabel(uint8_t index) {
    return SETTINGS_SCHEMA[index].label;
}

void formatSettingValue(uint8_t index, char* text, size_t textSize) {
    formatSetting(SETTINGS_SCHEMA[index].unit, SETTINGS_SCHEMA[index].read(settings), text, textSize);
}

void dumpSettings() {
    debugLogger.logf("[SETTINGS] schema v%u, %u fields:",
                     static_cast<unsigned>(SETTINGS_SCHEMA_VERSION),
                     static_cast<unsigned>(getSettingsFieldCount()));
    for (uint8_t field = 0; field < getSettingsFieldCount(); field++) {
        debugLogger.logf("[SETTINGS]   %-12s = %d", SETTINGS_SCHEMA[field].key,
                         SETTINGS_SCHEMA[field].read(settings));
    }
}

void saveDriveMode(DriveMode driveMode) {
    settings.driveMode = driveMode;
    isUnsaved = true;
    debugLogger.logf("[SETTINGS] Saved drive mode: %s", getDriveModeName(driveMode));
}

void saveSteeringTuning(const AxisTuning& tuning) {
    settings.steering = buildSanitizedAxisTuning(tuning);
    isUnsaved = true;
    debugLogger.log("[SETTINGS] Saved steering axis");
}

void saveThrottleTuning(const AxisTuning& tuning) {
    settings.throttle = buildSanitizedAxisTuning(tuning);
    isUnsaved = true;
    debugLogger.log("[SETTINGS] Saved throttle axis");
}

void saveServoCalibration(const ServoCalibration& calibration) {
    settings.servo = buildSanitizedServoCalibration(calibration);
    isUnsaved = true;
    endServoCalibrationPreview();
    debugLogger.logf("[SETTINGS] Saved servo: trim %+d us, left %d us, right %d us, %s",
                     settings.servo.trimMicros, settings.servo.leftTravelMicros,
                     settings.servo.rightTravelMicros,
                     settings.servo.isDirectionReversed ? "reversed" : "normal");
}

void savePinionTeeth(int pinionTeeth) {
    settings.driveTrain.pinionTeeth = clampPinionTeeth(pinionTeeth);
    isUnsaved = true;
    debugLogger.logf("[SETTINGS] Saved pinion: %dT", settings.driveTrain.pinionTeeth);
}

void saveCarBatteryCellCount(int cellCount) {
    settings.driveTrain.batteryCellCount = clampCarBatteryCellCount(cellCount);
    isUnsaved = true;
    debugLogger.logf("[SETTINGS] Saved car battery: %dS", settings.driveTrain.batteryCellCount);
}

void saveAutoSleep(bool isOn) {
    settings.autoSleep.isOn = isOn;
    isUnsaved = true;
    debugLogger.logf("[SETTINGS] Saved auto sleep: %s", isOn ? "on" : "off");
}

void saveSleepIdleSeconds(int idleSeconds) {
    settings.autoSleep.idleSeconds = clampSleepIdleSeconds(idleSeconds);
    isUnsaved = true;
    debugLogger.logf("[SETTINGS] Saved sleep after: %d s", settings.autoSleep.idleSeconds);
}

void resetSettingsToDefaults() {
    seedWithDefaults();
    endServoCalibrationPreview();
    debugLogger.log("[SETTINGS] Reset to firmware defaults");
    dumpSettings();
}
