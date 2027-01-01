#pragma once

#include <stdint.h>
#include "app/persistence/SettingFormatLogic.h"
#include "drivers/controls/RuntimeSettingsLogic.h"

// The on-flash layout, as a table of named keys rather than a struct blob. Adding a
// row is therefore backward compatible: an older record lacks that key and the field
// keeps its default. Nothing depends on struct layout or padding, and a value absent
// from this table is not persisted at all.
//
// ── Version history ─────────────────────────────────────────────────────────────
//   v1  blob layout: drive mode; per-axis deadzone, expo, rate.
//   v2  blob layout: per-axis centre and travel added, after commands moved onto
//       the fixed wire scale and stick calibration became the transmitter's alone.
//   v3  this table. Fields are keyed individually, so later additions no longer
//       need a bump at all.
//
// ── Compatibility policy ────────────────────────────────────────────────────────
// Bump SETTINGS_SCHEMA_VERSION only when the MEANING of an existing key changes —
// different units, a different reference point. A record at another version is
// replaced with the defaults, never migrated: a wrong guess at what an older
// firmware's numbers meant is a miscalibrated throttle.
static constexpr uint32_t SETTINGS_SCHEMA_VERSION = 3;

// NVS caps a key at 15 characters, so these are short by necessity. Renaming a key
// orphans its value, which then reads as absent and falls back to the default.
static constexpr const char* SETTINGS_NAMESPACE = "rcsettings";
static constexpr const char* SETTINGS_KEY_SCHEMA_VERSION = "schema";

// Accessors rather than offsets, so the compiler checks every row.
struct SettingsField {
    const char* key;
    const char* label; // on the Configs screen
    SettingUnit unit;
    int (*read)(const RuntimeSettings& settings);
    void (*write)(RuntimeSettings& settings, int value);
};

// Longhand rows invite a copy-paste slip between getter and setter that compiles
// cleanly, so the repeated shape is generated instead.
#define SETTINGS_MEMBER_FIELD(keyName, label, unit, group, member) \
    {keyName, label, SettingUnit::unit, \
     [](const RuntimeSettings& settings) { return settings.group.member; }, \
     [](RuntimeSettings& settings, int value) { settings.group.member = value; }}

static const SettingsField SETTINGS_SCHEMA[] = {
    // Was "drive" while the list had three modes; renamed when modes were added in
    // front, so an old record's index is not read as a different mode.
    {"drivemode", "Drive mode", SettingUnit::DriveModeName,
     [](const RuntimeSettings& settings) { return static_cast<int>(settings.driveMode); },
     [](RuntimeSettings& settings, int value) {
         settings.driveMode = isValidDriveMode(value)
             ? getDriveModeAtIndex(static_cast<int8_t>(value))
             : buildDefaultRuntimeSettings().driveMode;
     }},

    SETTINGS_MEMBER_FIELD("st.center", "Steering center", Raw, steering, centerRaw),
    SETTINGS_MEMBER_FIELD("st.min", "Steering lowest", Raw, steering, minRaw),
    SETTINGS_MEMBER_FIELD("st.max", "Steering highest", Raw, steering, maxRaw),
    SETTINGS_MEMBER_FIELD("st.deadzone", "Steering deadzone", Raw, steering, deadzoneRaw),
    SETTINGS_MEMBER_FIELD("st.expo", "Steering expo", PerMille, steering, expoPerMille),
    SETTINGS_MEMBER_FIELD("st.rate", "Steering rate", PerMille, steering, ratePerMille),

    SETTINGS_MEMBER_FIELD("th.center", "Throttle center", Raw, throttle, centerRaw),
    SETTINGS_MEMBER_FIELD("th.min", "Throttle lowest", Raw, throttle, minRaw),
    SETTINGS_MEMBER_FIELD("th.max", "Throttle highest", Raw, throttle, maxRaw),
    SETTINGS_MEMBER_FIELD("th.deadzone", "Throttle deadzone", Raw, throttle, deadzoneRaw),
    SETTINGS_MEMBER_FIELD("th.expo", "Throttle expo", PerMille, throttle, expoPerMille),
    SETTINGS_MEMBER_FIELD("th.rate", "Throttle rate", PerMille, throttle, ratePerMille),

    SETTINGS_MEMBER_FIELD("sv.trim", "Servo trim", Micros, servo, trimMicros),
    SETTINGS_MEMBER_FIELD("sv.left", "Servo left travel", Micros, servo, leftTravelMicros),
    SETTINGS_MEMBER_FIELD("sv.right", "Servo right travel", Micros, servo, rightTravelMicros),
    {"sv.reversed", "Servo reversed", SettingUnit::OnOff,
     [](const RuntimeSettings& settings) { return settings.servo.isDirectionReversed ? 1 : 0; },
     [](RuntimeSettings& settings, int value) { settings.servo.isDirectionReversed = value != 0; }},

    SETTINGS_MEMBER_FIELD("pinion", "Pinion", Teeth, driveTrain, pinionTeeth),
    SETTINGS_MEMBER_FIELD("car.cells", "Car battery", Cells, driveTrain, batteryCellCount),

    {"autosleep", "Auto sleep", SettingUnit::OnOff,
     [](const RuntimeSettings& settings) { return settings.autoSleep.isOn ? 1 : 0; },
     [](RuntimeSettings& settings, int value) { settings.autoSleep.isOn = value != 0; }},
    SETTINGS_MEMBER_FIELD("sleep.seconds", "Sleep after", Seconds, autoSleep, idleSeconds),
};

static_assert(sizeof(SETTINGS_SCHEMA) / sizeof(SETTINGS_SCHEMA[0]) >= 5, "the Configs screen shows five rows");

// Derived, not counted by hand: a row added above is a row the store reads and
// writes, with nothing else to remember to update.
inline uint8_t getSettingsFieldCount() {
    return static_cast<uint8_t>(sizeof(SETTINGS_SCHEMA) / sizeof(SETTINGS_SCHEMA[0]));
}
