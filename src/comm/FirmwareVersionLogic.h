#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// The release a firmware was built from: the nearest vMAJOR.MINOR.PATCH git tag, and
// how far the build is from it. Travels in TelemetryData, so the layout is wire format.
struct FirmwareVersion {
    uint8_t major;
    uint8_t minor;
    uint8_t patch;
    // 0 for a build of exactly the tagged commit. Otherwise the commits since the tag,
    // plus one when the checkout had uncommitted work, capped at 255.
    uint8_t changesSinceRelease;
};
static_assert(sizeof(FirmwareVersion) == 4, "FirmwareVersion wire size changed");

// Longest text formatFirmwareVersion() writes: "v255.255.255+255" and the terminator.
static constexpr size_t FIRMWARE_VERSION_TEXT_SIZE = 17;

inline bool isReleaseBuild(const FirmwareVersion& version) {
    return version.changesSinceRelease == 0;
}

inline bool isSameFirmwareVersion(const FirmwareVersion& first, const FirmwareVersion& second) {
    return first.major == second.major && first.minor == second.minor && first.patch == second.patch
        && first.changesSinceRelease == second.changesSinceRelease;
}

// "v1.2.0" for a release, "v1.2.0+3" for a build three changes past it.
inline void formatFirmwareVersion(const FirmwareVersion& version, char* text, size_t textSize) {
    if (isReleaseBuild(version)) {
        snprintf(text, textSize, "v%u.%u.%u", static_cast<unsigned>(version.major),
                 static_cast<unsigned>(version.minor), static_cast<unsigned>(version.patch));
        return;
    }
    snprintf(text, textSize, "v%u.%u.%u+%u", static_cast<unsigned>(version.major),
             static_cast<unsigned>(version.minor), static_cast<unsigned>(version.patch),
             static_cast<unsigned>(version.changesSinceRelease));
}
