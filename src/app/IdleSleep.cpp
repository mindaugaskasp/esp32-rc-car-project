#include "IdleSleep.h"
#include "app/IdleSleepLogic.h"
#include "app/RemoteTouch.h"
#include "app/persistence/RecordKeeper.h"
#include "config/SleepConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/StatusLedDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/sleep/LightSleepDriver.h"
#include "drivers/update/FirmwareRollback.h"
#include "drivers/watchdog/LoopWatchdog.h"
#include "ui/SleepScreen.h"
#include <Arduino.h>

static unsigned long lastUsedAtMs = 0;
static unsigned long lastCheckedAtMs = 0;

[[noreturn]] static void sleepUntilTouched(const JoystickRest& wakeRest) {
    debugLogger.log("[SLEEP] Nobody is using the remote - going to sleep");
    saveRecords();
    stopRadio();
    setStatusLed(StatusColor::Off);
    sleepScreen.show();

    const unsigned long noticeShownAtMs = millis();
    bool isScreenOn = true;
    while (!isRemoteTouched(wakeRest)) {
        if (isScreenOn && millis() - noticeShownAtMs >= SLEEP_NOTICE_MS) {
            sleepScreen.turnOff();
            isScreenOn = false;
        }
        feedLoopWatchdog();
        enterLightSleepFor(SLEEP_WAKE_CHECK_INTERVAL_MS);
    }
    ESP.restart();
    while (true) {}
}

void updateIdleSleep(NavigationGesture gesture, bool maySleep, const RuntimeSettings& settings) {
    const unsigned long now = millis();
    if (gesture != NavigationGesture::None || !maySleep) lastUsedAtMs = now;
    if (now - lastCheckedAtMs < SLEEP_IDLE_CHECK_INTERVAL_MS) return;
    lastCheckedAtMs = now;

    const JoystickRest rest = buildJoystickRest(settings);
    if (isRemoteTouched(rest)) lastUsedAtMs = now;
    // Waking restarts the board, which would bring the previous firmware back.
    if (!settings.autoSleep.isOn || isFirmwareOnProbation()) return;
    if (isSleepDue(now, lastUsedAtMs, settings.autoSleep.idleSeconds)) sleepUntilTouched(buildTouchRest(rest));
}
