#include "VersionMode.h"
#include "comm/FirmwareVersion.h"
#include "comm/TelemetryLink.h"

VersionMode versionMode;

static CarVersionStatus getCurrentCarVersionStatus() {
    if (telemetryLink.hasProtocolMismatch()) return CarVersionStatus::OtherProtocol;
    return telemetryLink.getReceivedCount() > 0 ? CarVersionStatus::Known : CarVersionStatus::NotHeard;
}

void VersionMode::show() {
    _shownCarStatus = getCurrentCarVersionStatus();
    _shownCarVersion = telemetryLink.getLatest().firmwareVersion;
    versionScreen.show(getBuiltFirmwareVersion(), _shownCarStatus, _shownCarVersion);
}

void VersionMode::begin() {
    show();
}

void VersionMode::update(int, NavigationGesture gesture) {
    if (gesture == NavigationGesture::LongPress) {
        requestExit();
        return;
    }
    const bool carChanged = getCurrentCarVersionStatus() != _shownCarStatus
        || !isSameFirmwareVersion(telemetryLink.getLatest().firmwareVersion, _shownCarVersion);
    if (carChanged) show();
}
