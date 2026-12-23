#include "LoopWatchdog.h"
#include <esp_task_wdt.h>

// Far above the 20-50 ms loop cycle, so only a genuine hang trips it, yet short
// enough that a stuck throttle is cut within seconds.
static constexpr uint32_t LOOP_WATCHDOG_TIMEOUT_SECONDS = 3;
static constexpr bool RESET_ON_TIMEOUT = true;

void initLoopWatchdog() {
    esp_task_wdt_init(LOOP_WATCHDOG_TIMEOUT_SECONDS, RESET_ON_TIMEOUT);
    esp_task_wdt_add(nullptr);
}

void feedLoopWatchdog() {
    esp_task_wdt_reset();
}
