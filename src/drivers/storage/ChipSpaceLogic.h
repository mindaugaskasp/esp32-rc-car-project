#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct Space {
    uint32_t freeBytes;
    uint32_t totalBytes;
};

struct ChipSpace {
    Space firmware; // of the slot the running firmware is in
    Space records; // settings, usage and faults
    Space memory;
};

inline int computeUsedPercent(const Space& space) {
    if (space.totalBytes == 0) return 0;
    return static_cast<int>(static_cast<uint64_t>(space.totalBytes - space.freeBytes) * 100 / space.totalBytes);
}

static constexpr uint32_t BYTES_PER_KILOBYTE = 1024;
static constexpr uint32_t BYTES_PER_MEGABYTE = BYTES_PER_KILOBYTE * BYTES_PER_KILOBYTE;

// Written out without %f: the tenths are rounded down, so free space is never overstated.
inline void formatMegabytes(uint32_t bytes, char* text, size_t textSize) {
    const unsigned tenths = static_cast<unsigned>(static_cast<uint64_t>(bytes) * 10 / BYTES_PER_MEGABYTE);
    snprintf(text, textSize, "%u.%u", tenths / 10, tenths % 10);
}

// "2.1 of 3.1 MB" or "13 of 15 KB".
inline void formatSpace(const Space& space, char* text, size_t textSize) {
    if (space.totalBytes < BYTES_PER_MEGABYTE) {
        snprintf(text, textSize, "%u of %u KB", static_cast<unsigned>(space.freeBytes / BYTES_PER_KILOBYTE),
                 static_cast<unsigned>(space.totalBytes / BYTES_PER_KILOBYTE));
        return;
    }
    char freeText[8];
    char totalText[8];
    formatMegabytes(space.freeBytes, freeText, sizeof(freeText));
    formatMegabytes(space.totalBytes, totalText, sizeof(totalText));
    snprintf(text, textSize, "%s of %s MB", freeText, totalText);
}

// The record store always keeps one page empty to move records into, so that page is
// neither free nor part of the total.
inline Space buildRecordSpace(uint32_t usedEntries, uint32_t totalEntries, uint32_t entriesPerPage, uint32_t bytesPerEntry) {
    const uint32_t usableEntries = totalEntries > entriesPerPage ? totalEntries - entriesPerPage : 0;
    const uint32_t freeEntries = usableEntries > usedEntries ? usableEntries - usedEntries : 0;
    return Space{freeEntries * bytesPerEntry, usableEntries * bytesPerEntry};
}
