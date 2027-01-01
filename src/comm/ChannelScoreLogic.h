#pragma once

#include <stdint.h>

// A 2.4 GHz network is about 20 MHz wide and channels are 5 MHz apart, so a network
// disturbs its neighbours: fully on its own channel, less with each step away, and
// not at all five channels off (which is why 1, 6 and 11 are the clean set).
static constexpr int WIFI_CHANNEL_OVERLAP_SPAN = 5;

// How much of a network's congestion score lands on a channel this many steps away.
inline int computeOverlapWeightedScore(int networkScore, int channelDistance) {
    if (channelDistance < 0) channelDistance = -channelDistance;
    if (channelDistance >= WIFI_CHANNEL_OVERLAP_SPAN) return 0;
    return networkScore * (WIFI_CHANNEL_OVERLAP_SPAN - channelDistance) / WIFI_CHANNEL_OVERLAP_SPAN;
}

// A network's congestion score grows with its signal strength: -30 dBm scores 70,
// -80 dBm scores 20, and anything at or below -100 dBm scores nothing.
static constexpr int RSSI_SCORE_BASE = 100;

inline int computeCongestionScoreForRssi(int rssiDbm) {
    const int score = RSSI_SCORE_BASE + rssiDbm;
    return score < 0 ? 0 : score;
}

// The quality label rates a channel by the single strongest network disturbing it,
// after overlap weighting, not by the sum the channel is chosen on. A sum grows with
// every faint network in range, so in a built-up area it would call every channel
// poor; one strong neighbour is what actually costs packets. The limits are the
// on-channel signal strength that disturbance is equivalent to: below the first the
// radio barely hears the network, above the second it rivals the car's own signal.
static constexpr int CHANNEL_QUALITY_GOOD_BELOW_DBM = -80;
static constexpr int CHANNEL_QUALITY_FAIR_BELOW_DBM = -60;

enum class ChannelQuality : uint8_t { Excellent, Good, Fair, Poor };

inline ChannelQuality computeChannelQuality(int strongestDisturbanceScore) {
    if (strongestDisturbanceScore <= 0) return ChannelQuality::Excellent;
    if (strongestDisturbanceScore < computeCongestionScoreForRssi(CHANNEL_QUALITY_GOOD_BELOW_DBM)) {
        return ChannelQuality::Good;
    }
    if (strongestDisturbanceScore < computeCongestionScoreForRssi(CHANNEL_QUALITY_FAIR_BELOW_DBM)) {
        return ChannelQuality::Fair;
    }
    return ChannelQuality::Poor;
}
