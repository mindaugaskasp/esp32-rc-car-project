#pragma once
#include <stdint.h>

// Arithmetic behind the link-quality figures. Pure and header-only so the wrap-around
// and reboot cases are unit-tested.

// A jump this large is the sender restarting its counter, not that many frames lost
// in a row: at either board's send rate it would be many seconds of total silence.
static constexpr uint16_t FRAME_SEQUENCE_RESYNC_GAP = 500;

// Frames missing between two consecutively received sequence numbers.
inline uint16_t countLostFrames(uint16_t previousSequence, uint16_t receivedSequence) {
    const uint16_t advance = static_cast<uint16_t>(receivedSequence - previousSequence);
    if (advance == 0 || advance > FRAME_SEQUENCE_RESYNC_GAP) return 0;
    return static_cast<uint16_t>(advance - 1);
}

// Share of frames the radio could not deliver, or -1 when nothing was sent.
inline int computeLossPercent(uint32_t deliveredCount, uint32_t undeliveredCount) {
    const uint32_t attemptedCount = deliveredCount + undeliveredCount;
    if (attemptedCount == 0) return -1;
    return static_cast<int>(static_cast<uint64_t>(undeliveredCount) * 100 / attemptedCount);
}

// An echo older than this is a stale timestamp, not a round trip. Also what lets the
// subtraction below work across the 71-minute wrap of a microsecond counter.
static constexpr uint32_t LONGEST_ROUND_TRIP_MICROS = 10000000;

// Round-trip time of an echoed command, less the time the car held it. -1 when the
// echo carries no usable timestamp. Microseconds, because the real figure is one to
// three milliseconds and whole milliseconds would be mostly rounding.
inline int32_t computeRoundTripMicros(uint32_t nowMicros, uint32_t echoTimestampMicros,
                                      uint32_t echoHeldMicros) {
    if (echoTimestampMicros == 0) return -1;
    const uint32_t elapsedMicros = nowMicros - echoTimestampMicros;
    if (elapsedMicros > LONGEST_ROUND_TRIP_MICROS) return -1;
    if (elapsedMicros < echoHeldMicros) return 0;
    return static_cast<int32_t>(elapsedMicros - echoHeldMicros);
}

inline int roundedMillisFromMicros(int32_t micros) {
    return static_cast<int>((micros + 500) / 1000);
}

// How much a counter that only grows has grown since the previous call.
inline uint32_t takeCounterIncrease(uint32_t& previousCount, uint32_t currentCount) {
    const uint32_t increase = currentCount - previousCount;
    previousCount = currentCount;
    return increase;
}

// The car reports its uptime capped at the top of the field, never wrapped, so a
// smaller value can only mean it restarted.
inline bool hasCarRebooted(uint16_t previousUptimeSeconds, uint16_t uptimeSeconds) {
    return uptimeSeconds < previousUptimeSeconds;
}

// Signal strength as bars for the home screen. A car that is heard at all shows one
// bar; 0 dBm means not yet known and shows none.
static constexpr int SIGNAL_BAR_COUNT = 4;
static constexpr int SIGNAL_TWO_BARS_DBM = -80;
static constexpr int SIGNAL_THREE_BARS_DBM = -70;
static constexpr int SIGNAL_FOUR_BARS_DBM = -60;

inline int signalBarCount(int signalStrengthDbm) {
    if (signalStrengthDbm == 0) return 0;
    if (signalStrengthDbm >= SIGNAL_FOUR_BARS_DBM) return SIGNAL_BAR_COUNT;
    if (signalStrengthDbm >= SIGNAL_THREE_BARS_DBM) return 3;
    return signalStrengthDbm >= SIGNAL_TWO_BARS_DBM ? 2 : 1;
}
