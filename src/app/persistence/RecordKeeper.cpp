#include "RecordKeeper.h"
#include "app/RemoteTouch.h"
#include "app/persistence/SettingsStore.h"
#include "app/persistence/UsageLog.h"
#include "drivers/debug/FaultLog.h"
#include <Arduino.h>

// One look at the sticks costs a burst of ADC reads on each, so not every tick.
static constexpr unsigned long STICK_CHECK_INTERVAL_MS = 250;

static unsigned long sticksCheckedAtMs = 0;

void initRecords() {
    initSettingsStore();
    const bool isNewSession = initUsageLog();
    initFaultLog(isNewSession, buildCurrentUsage().sessions[0].minutes);
}

void saveRecords() {
    if (hasUnsavedSettings()) writeSettings();
    if (isUsageSaveDue()) saveUsage();
    if (hasUnsavedFaults()) saveFaults();
}

void updateRecords(bool isCarDriven) {
    updateUsageLog(isCarDriven);
    if (!hasUnsavedSettings() && !isUsageSaveDue() && !isFaultSaveDue()) return;
    const unsigned long now = millis();
    if (now - sticksCheckedAtMs < STICK_CHECK_INTERVAL_MS) return;
    sticksCheckedAtMs = now;
    if (isRemoteTouched(buildTouchRest(buildJoystickRest(getActiveSettings())))) return;
    if (hasUnsavedSettings()) writeSettings();
    if (isUsageSaveDue()) saveUsage();
    if (isFaultSaveDue()) saveFaults();
}
