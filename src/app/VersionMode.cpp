#include "VersionMode.h"
#include "comm/FirmwareVersion.h"
#include "comm/TelemetryLink.h"

VersionMode versionMode;

static CarVersionStatus currentCarVersionStatus() {
    if (telemetryLink.hasProtocolMismatch()) return CarVersionStatus::OtherProtocol;
    return telemetryLink.getReceivedCount() > 0 ? CarVersionStatus::Known : CarVersionStatus::NotHeard;
}

void VersionMode::show() {
    _shownCarStatus = currentCarVersionStatus();
    _shownCarVersion = telemetryLink.getLatest().firmwareVersion;
    versionScreen.show(builtFirmwareVersion(), _shownCarStatus, _shownCarVersion);
}

void VersionMode::begin() {
    show();
}

void VersionMode::update(int, NavigationGesture gesture) {
    if (gesture == NavigationGesture::LongPress) {
        requestExit();
        return;
    }
    const bool carChanged = currentCarVersionStatus() != _shownCarStatus
        || !isSameFirmwareVersion(telemetryLink.getLatest().firmwareVersion, _shownCarVersion);
    if (carChanged) show();
}
