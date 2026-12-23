#include "RetainedLinkChannel.h"
#include "drivers/debug/ResetReason.h"
#include <Arduino.h>

// RTC_NOINIT memory is not zeroed at boot, so the magic word is what tells a retained
// channel from whatever the SRAM powered up holding.
static constexpr uint32_t RETAINED_CHANNEL_MAGIC = 0x52434348;
static constexpr uint8_t HIGHEST_WIFI_CHANNEL = 14;

RTC_NOINIT_ATTR static uint32_t retainedMagic;
RTC_NOINIT_ATTR static uint8_t retainedChannel;

void retainLinkChannel(uint8_t channel) {
    retainedChannel = channel;
    retainedMagic = RETAINED_CHANNEL_MAGIC;
}

uint8_t linkChannelRetainedAcrossUnplannedReset() {
    if (!wasResetUnplanned() || retainedMagic != RETAINED_CHANNEL_MAGIC) return 0;
    if (retainedChannel == 0 || retainedChannel > HIGHEST_WIFI_CHANNEL) return 0;
    return retainedChannel;
}
