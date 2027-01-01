#include "FirmwareVersion.h"
#include "drivers/debug/DebugLogger.h"

// scripts/firmware_version.py defines these for this file on every board build. The
// fallback is what a build without it reports (static analysis, a copy with no git
// history): no release, as far from one as the field can say.
#ifndef FIRMWARE_VERSION_MAJOR
#define FIRMWARE_VERSION_MAJOR 0
#define FIRMWARE_VERSION_MINOR 0
#define FIRMWARE_VERSION_PATCH 0
#define FIRMWARE_VERSION_CHANGES_SINCE_RELEASE 255
#endif

FirmwareVersion getBuiltFirmwareVersion() {
    return FirmwareVersion{FIRMWARE_VERSION_MAJOR, FIRMWARE_VERSION_MINOR, FIRMWARE_VERSION_PATCH,
                           FIRMWARE_VERSION_CHANGES_SINCE_RELEASE};
}

void logFirmwareStart(const char* boardName) {
    char versionText[FIRMWARE_VERSION_TEXT_SIZE];
    formatFirmwareVersion(getBuiltFirmwareVersion(), versionText, sizeof(versionText));
    debugLogger.logBoot(boardName, versionText);
}
