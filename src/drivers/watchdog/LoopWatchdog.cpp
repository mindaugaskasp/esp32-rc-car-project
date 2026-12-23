#include "LoopWatchdog.h"
#include <esp_task_wdt.h>

static constexpr bool RESET_ON_TIMEOUT = true;

void setLoopWatchdogTimeout(uint32_t timeoutSeconds) {
    esp_task_wdt_init(timeoutSeconds, RESET_ON_TIMEOUT);
}

void initLoopWatchdog(uint32_t timeoutSeconds) {
    setLoopWatchdogTimeout(timeoutSeconds);
    esp_task_wdt_add(nullptr);
}

void feedLoopWatchdog() {
    esp_task_wdt_reset();
}
