#include "ChipSpaceDriver.h"
#include <Arduino.h>
#include <esp_image_format.h>
#include <esp_ota_ops.h>
#include <nvs.h>

// Fixed by the format of ESP-IDF's record store (NVS).
static constexpr uint32_t RECORD_ENTRIES_PER_PAGE = 126;
static constexpr uint32_t RECORD_ENTRY_BYTES = 32;

// Reads only the headers of the image. ESP.getSketchSize() checks every byte of it, which
// holds up the loop long enough to lose the car.
static Space readFirmwareSpace() {
    const esp_partition_t* slot = esp_ota_get_running_partition();
    if (!slot) return Space{};
    const esp_partition_pos_t position = {slot->address, slot->size};
    esp_image_metadata_t image{};
    if (esp_image_get_metadata(&position, &image) != ESP_OK) return Space{};
    return Space{slot->size - image.image_len, slot->size};
}

static Space readRecordSpace() {
    nvs_stats_t stats{};
    if (nvs_get_stats(nullptr, &stats) != ESP_OK) return Space{};
    return buildRecordSpace(stats.used_entries, stats.total_entries, RECORD_ENTRIES_PER_PAGE, RECORD_ENTRY_BYTES);
}

ChipSpace readChipSpace() {
    static const Space firmware = readFirmwareSpace();
    return ChipSpace{firmware, readRecordSpace(), Space{ESP.getFreeHeap(), ESP.getHeapSize()}};
}
