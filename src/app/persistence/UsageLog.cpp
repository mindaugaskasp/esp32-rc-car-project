#include "UsageLog.h"
#include "app/persistence/TemperatureMedianLogic.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/temperature/ChipTemperatureDriver.h"
#include <Arduino.h>
#include <Preferences.h>

static constexpr char STORAGE_NAMESPACE[] = "usage";
static constexpr char USAGE_KEY[] = "record";

static Usage savedUsage{};
static bool isChanged = false; // beyond the minutes, which change by themselves
static uint16_t minutesAtBoot = 0;
static uint32_t drivenSecondsAtBoot = 0;
static unsigned long drivenMs = 0;
static unsigned long lastUpdatedAtMs = 0;
static unsigned long lastSampledAtMs = 0;
static TemperatureMedian chipTemperature;

static Usage readStoredUsage() {
    Usage stored{};
    Preferences storage;
    if (!storage.begin(STORAGE_NAMESPACE, /*readOnly=*/true)) return stored;
    if (storage.getBytesLength(USAGE_KEY) == sizeof(stored)) storage.getBytes(USAGE_KEY, &stored, sizeof(stored));
    storage.end();
    return stored.layoutVersion == USAGE_LAYOUT_VERSION ? stored : Usage{};
}

static void storeUsage(const Usage& usage) {
    Preferences storage;
    if (!storage.begin(STORAGE_NAMESPACE, /*readOnly=*/false)) return;
    storage.putBytes(USAGE_KEY, &usage, sizeof(usage));
    storage.end();
}

bool initUsageLog() {
    savedUsage = readStoredUsage();
    const bool isNewSession = wasSwitchedOn() && isSessionKept(savedUsage);
    if (wasSwitchedOn()) {
        savedUsage = buildUsageAfterSwitchOn(savedUsage);
        isChanged = true;
    }
    minutesAtBoot = savedUsage.sessions[0].minutes;
    drivenSecondsAtBoot = savedUsage.drivenSeconds;
    // After a restart the minutes before it count with the median they had.
    const uint32_t samplesBefore = minutesAtBoot * (USAGE_MILLIS_PER_MINUTE / CHIP_TEMPERATURE_SAMPLE_INTERVAL_MS);
    if (savedUsage.sessions[0].medianChipCelsius != 0) chipTemperature.add(savedUsage.sessions[0].medianChipCelsius, samplesBefore);
    return isNewSession;
}

Usage buildCurrentUsage() {
    Usage usage = savedUsage;
    usage.sessions[0].minutes = computeRunningMinutes(minutesAtBoot, millis());
    usage.sessions[0].medianChipCelsius = chipTemperature.getCelsius();
    usage.drivenSeconds = drivenSecondsAtBoot + drivenMs / USAGE_MILLIS_PER_SECOND;
    return usage;
}

bool isUsageSaveDue() {
    return isChanged || computeRunningMinutes(minutesAtBoot, millis()) != savedUsage.sessions[0].minutes;
}

void saveUsage() {
    isChanged = false;
    savedUsage = buildCurrentUsage();
    storeUsage(savedUsage);
}

void updateUsageLog(bool isCarDriven) {
    const unsigned long now = millis();
    if (isCarDriven) drivenMs += now - lastUpdatedAtMs;
    lastUpdatedAtMs = now;
    if (now - lastSampledAtMs >= CHIP_TEMPERATURE_SAMPLE_INTERVAL_MS) {
        lastSampledAtMs = now;
        chipTemperature.add(readChipCelsius());
    }
}

bool isScreenCleanedThisSession() {
    return savedUsage.sessions[0].isScreenCleaned != 0;
}

void setScreenCleaned() {
    savedUsage.sessions[0].isScreenCleaned = 1;
    isChanged = true;
}
