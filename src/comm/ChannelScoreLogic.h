#pragma once

// A 2.4 GHz network is about 20 MHz wide and channels are 5 MHz apart, so a network
// disturbs its neighbours: fully on its own channel, less with each step away, and
// not at all five channels off (which is why 1, 6 and 11 are the clean set).
static constexpr int WIFI_CHANNEL_OVERLAP_SPAN = 5;

// How much of a network's congestion score lands on a channel this many steps away.
inline int overlapWeightedScore(int networkScore, int channelDistance) {
    if (channelDistance < 0) channelDistance = -channelDistance;
    if (channelDistance >= WIFI_CHANNEL_OVERLAP_SPAN) return 0;
    return networkScore * (WIFI_CHANNEL_OVERLAP_SPAN - channelDistance) / WIFI_CHANNEL_OVERLAP_SPAN;
}
