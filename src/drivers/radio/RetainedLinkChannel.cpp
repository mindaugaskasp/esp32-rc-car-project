#include "RetainedLinkChannel.h"
#include <Preferences.h>

static constexpr char STORAGE_NAMESPACE[] = "link";
static constexpr char CHANNEL_KEY[] = "channel";
static constexpr uint8_t NO_CHANNEL = 0;
static constexpr uint8_t HIGHEST_WIFI_CHANNEL = 14;

// Flash is only written when the channel differs from the stored one: NVS skips a
// write whose value is unchanged.
void setRetainedLinkChannel(uint8_t channel) {
    Preferences storage;
    if (!storage.begin(STORAGE_NAMESPACE, /*readOnly=*/false)) return;
    storage.putUChar(CHANNEL_KEY, channel);
    storage.end();
}

uint8_t getRetainedLinkChannel() {
    Preferences storage;
    if (!storage.begin(STORAGE_NAMESPACE, /*readOnly=*/true)) return NO_CHANNEL;
    const uint8_t channel = storage.getUChar(CHANNEL_KEY, NO_CHANNEL);
    storage.end();
    return channel <= HIGHEST_WIFI_CHANNEL ? channel : NO_CHANNEL;
}
