#include "LightSleepDriver.h"
#include <Arduino.h>
#include <esp_sleep.h>

static constexpr uint64_t MICROS_PER_MILLI = 1000;

void enterLightSleepFor(uint32_t sleepMs) {
    Serial.flush(); // the UART stops too, and would cut a log line in half
    esp_sleep_enable_timer_wakeup(sleepMs * MICROS_PER_MILLI);
    esp_light_sleep_start();
}
