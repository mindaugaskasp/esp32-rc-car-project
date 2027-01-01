#include "FaultLog.h"
#include "drivers/debug/ResetReason.h"
#include <Arduino.h>
#include <Preferences.h>

static constexpr char STORAGE_NAMESPACE[] = "faults";
static constexpr char HISTORY_KEY[] = "history";
static constexpr unsigned long MILLIS_PER_MINUTE = 60000;
// Flash wears out with writing, so a fault that keeps coming back is not written each time.
static constexpr unsigned long FAULT_SAVE_INTERVAL_MS = 10000;

static FaultHistory buildEmptyHistory(uint16_t session) {
    FaultHistory empty{};
    empty.session = session;
    empty.layoutVersion = FAULT_LAYOUT_VERSION;
    return empty;
}

static FaultHistory history = buildEmptyHistory(0);
static bool isChanged = false;
static uint16_t sessionMinutesAtBoot = 0;
static unsigned long savedAtMs = 0;

static void loadHistory() {
    Preferences storage;
    if (!storage.begin(STORAGE_NAMESPACE, /*readOnly=*/true)) return;
    if (storage.getBytesLength(HISTORY_KEY) == sizeof(history)) storage.getBytes(HISTORY_KEY, &history, sizeof(history));
    storage.end();
    const bool isReadable = history.layoutVersion == FAULT_LAYOUT_VERSION && history.count <= FAULT_KEPT_COUNT;
    if (!isReadable) history = buildEmptyHistory(0);
}

void initFaultLog(bool isNewSession, uint16_t sessionMinutes) {
    sessionMinutesAtBoot = sessionMinutes;
    loadHistory();
    if (isNewSession) {
        history.session++;
        isChanged = true;
    }
    if (wasResetUnplanned()) logFault(Fault::RemoteRestarted, getCurrentResetReason());
}

void logFault(Fault fault, uint8_t detail) {
    const unsigned long minutes = sessionMinutesAtBoot + millis() / MILLIS_PER_MINUTE;
    addFault(history, fault, detail, minutes > UINT16_MAX ? UINT16_MAX : static_cast<uint16_t>(minutes));
    isChanged = true;
}

bool hasUnsavedFaults() {
    return isChanged;
}

bool isFaultSaveDue() {
    return isChanged && (savedAtMs == 0 || millis() - savedAtMs >= FAULT_SAVE_INTERVAL_MS);
}

void saveFaults() {
    isChanged = false;
    savedAtMs = millis();
    Preferences storage;
    if (!storage.begin(STORAGE_NAMESPACE, /*readOnly=*/false)) return;
    storage.putBytes(HISTORY_KEY, &history, sizeof(history));
    storage.end();
}

void clearFaults() {
    history = buildEmptyHistory(history.session);
    saveFaults();
}

const FaultHistory& getFaultHistory() {
    return history;
}
