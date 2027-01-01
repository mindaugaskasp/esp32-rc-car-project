#include "FirmwareRollback.h"
#include "config/FirmwareUpdateConfig.h"
#include <Arduino.h>
#include <esp_ota_ops.h>
#include <esp_timer.h>

static constexpr uint64_t MICROS_PER_MILLI = 1000;

// The Arduino core calls this at boot and, unless it returns true, marks the running
// firmware valid before any of it has run — which would defeat the rollback. The core
// declares it as a weak C function, so without C linkage this would not replace it.
extern "C" bool verifyRollbackLater() {
    return true;
}

static volatile bool onProbation = true; // cleared by the timer's own task

static void endFirmwareProbation(void* /*unused*/) {
    onProbation = false;
    esp_ota_mark_app_valid_cancel_rollback();
}

void startFirmwareProbation() {
    static esp_timer_handle_t probationTimer = nullptr;
    const esp_timer_create_args_t timerConfig = {endFirmwareProbation, nullptr, ESP_TIMER_TASK,
                                                 "fw-probation", false};
    if (esp_timer_create(&timerConfig, &probationTimer) != ESP_OK) return;
    esp_timer_start_once(probationTimer, FIRMWARE_PROBATION_MS * MICROS_PER_MILLI);
}

bool isFirmwareOnProbation() {
    return onProbation;
}
