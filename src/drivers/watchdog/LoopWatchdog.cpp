#include "LoopWatchdog.h"
#include <esp_task_wdt.h>

// Must exceed the longest deliberate block in loop(): the one-shot link-up servo
// twitch (SERVO_TWITCH_COUNT x 2 x SERVO_TWITCH_HOLD_MS, about one second).
static constexpr uint32_t LOOP_WATCHDOG_TIMEOUT_SECONDS = 3;
static constexpr bool RESET_ON_TIMEOUT = true;

void initLoopWatchdog() {
    esp_task_wdt_init(LOOP_WATCHDOG_TIMEOUT_SECONDS, RESET_ON_TIMEOUT);
    esp_task_wdt_add(nullptr);
}

void feedLoopWatchdog() {
    esp_task_wdt_reset();
}
