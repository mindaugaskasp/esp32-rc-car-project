#include "ResetReason.h"
#include <esp_system.h>

uint8_t getCurrentResetReason() {
    return static_cast<uint8_t>(esp_reset_reason());
}

const char* getResetReasonName(uint8_t resetReason) {
    switch (static_cast<esp_reset_reason_t>(resetReason)) {
        case ESP_RST_POWERON: return "power-on";
        case ESP_RST_EXT: return "external reset";
        case ESP_RST_SW: return "software restart";
        case ESP_RST_PANIC: return "PANIC";
        case ESP_RST_INT_WDT: return "interrupt watchdog";
        case ESP_RST_TASK_WDT: return "task watchdog";
        case ESP_RST_WDT: return "other watchdog";
        case ESP_RST_BROWNOUT: return "BROWNOUT";
        case ESP_RST_DEEPSLEEP: return "deep sleep wake";
        default: return "unknown";
    }
}

bool isUnplannedReset(uint8_t resetReason) {
    switch (static_cast<esp_reset_reason_t>(resetReason)) {
        case ESP_RST_PANIC:
        case ESP_RST_INT_WDT:
        case ESP_RST_TASK_WDT:
        case ESP_RST_WDT:
        case ESP_RST_BROWNOUT:
            return true;
        default:
            return false;
    }
}

bool wasResetUnplanned() {
    return isUnplannedReset(getCurrentResetReason());
}

bool isPowerOnReset(uint8_t resetReason) {
    return static_cast<esp_reset_reason_t>(resetReason) == ESP_RST_POWERON;
}

bool wasSwitchedOn() {
    return isPowerOnReset(getCurrentResetReason());
}
