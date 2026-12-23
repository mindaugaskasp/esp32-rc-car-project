#pragma once
#include <stdint.h>

// Arithmetic behind the link-quality figures. Pure and header-only so the wrap-around
// and reboot cases are unit-tested.

// A jump this large is the transmitter restarting its counter, not that many frames
// lost in a row: at the command rate it would be several seconds of total silence.
static constexpr uint16_t COMMAND_SEQUENCE_RESYNC_GAP = 500;

// Frames missing between two consecutively received sequence numbers.
inline uint16_t countLostCommands(uint16_t previousSequence, uint16_t receivedSequence) {
    const uint16_t advance = static_cast<uint16_t>(receivedSequence - previousSequence);
    if (advance == 0 || advance > COMMAND_SEQUENCE_RESYNC_GAP) return 0;
    return static_cast<uint16_t>(advance - 1);
}

// Share of frames the radio could not deliver, or -1 when nothing was sent.
inline int computeLossPercent(uint32_t deliveredCount, uint32_t undeliveredCount) {
    const uint32_t attemptedCount = deliveredCount + undeliveredCount;
    if (attemptedCount == 0) return -1;
    return static_cast<int>(static_cast<uint64_t>(undeliveredCount) * 100 / attemptedCount);
}

// Round-trip time of an echoed command, less the time the car held it. -1 when the
// echo carries no usable timestamp.
inline int computeRoundTripMs(uint32_t nowMs, uint32_t echoTimestampMs, uint16_t echoHeldMs) {
    if (echoTimestampMs == 0 || nowMs < echoTimestampMs) return -1;
    const uint32_t elapsedMs = nowMs - echoTimestampMs;
    if (elapsedMs < echoHeldMs) return 0;
    return static_cast<int>(elapsedMs - echoHeldMs);
}
