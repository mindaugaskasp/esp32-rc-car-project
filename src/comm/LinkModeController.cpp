#include "LinkModeController.h"
#include "comm/TelemetryLink.h"
#include "comm/VehicleCommandSender.h"
#include "config/LinkHealthConfig.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/debug/DebugLogger.h"
#include <Arduino.h>

LinkModeController linkModeController;

static const char* getModeName(LinkPhyMode mode) {
    return mode == LinkPhyMode::LongRange ? "Long Range" : "Standard";
}

void LinkModeController::begin(bool bootLongRange) {
    _applied = bootLongRange ? LinkPhyMode::LongRange : LinkPhyMode::Standard;
    _desired = _applied;
    _confirmed = true;
    const unsigned long now = millis();
    _switchAt = now;
    _requestAt = now;
    _lastSeenTelemetryCount = telemetryLink.getReceivedCount();
    setOutgoingLinkMode(_desired);
}

void LinkModeController::setDesired(LinkPhyMode mode, unsigned long now) {
    _desired = mode;
    _requestAt = now;
    setOutgoingLinkMode(_desired);
}

void LinkModeController::requestToggle() {
    setDesired(getToggledLinkMode(_applied), millis());
    debugLogger.logf("[LINKMODE] Requested %s", getModeName(_desired));
}

// A telemetry frame is the receiver reporting the PHY it is actually on. That is
// the only evidence this side ever gets, so the handshake advances here and only
// here.
void LinkModeController::absorbTelemetry(unsigned long now) {
    const uint32_t telemetryCount = telemetryLink.getReceivedCount();
    if (telemetryCount == _lastSeenTelemetryCount) return;
    _lastSeenTelemetryCount = telemetryCount;

    const LinkPhyMode receiverApplied = decodeLinkMode(telemetryLink.getRemoteLinkModeRaw());
    if (shouldTransmitterAdopt(receiverApplied, _desired, _applied)) {
        // The receiver has moved to the desired PHY and said so on the shared PHY;
        // only now is it safe for us to follow it there.
        applyLinkPhyMode(_desired == LinkPhyMode::LongRange);
        _applied = _desired;
        _switchAt = now;
        _confirmed = false;
        debugLogger.logf("[LINKMODE] Switched PHY to %s", getModeName(_applied));
    } else if (receiverApplied == _applied) {
        _confirmed = true; // telemetry consistent with our PHY == the link works here
    }
}

bool LinkModeController::revertIfSilent(unsigned long now, unsigned long silentMs) {
    if (!shouldRevertToStandard(_applied, _confirmed, silentMs, CONFIRM_TIMEOUT_MS)) {
        return false;
    }
    applyLinkPhyMode(false);
    _applied = LinkPhyMode::Standard;
    _confirmed = true;
    _switchAt = now;
    setDesired(LinkPhyMode::Standard, now);
    debugLogger.log("[LINKMODE] Long Range never confirmed — reverted to Standard");
    return true;
}

void LinkModeController::update(unsigned long now) {
    absorbTelemetry(now);

    const unsigned long silentMs = telemetryLink.getMillisSinceLastReport();
    if (revertIfSilent(now, silentMs)) return;

    const bool linkAlive = silentMs < LINK_SILENCE_TIMEOUT_MS;
    if (shouldTransmitterGiveUpRequest(_desired, _applied, linkAlive, now - _requestAt,
                                       REQUEST_GIVE_UP_MS)) {
        setDesired(_applied, now);
        debugLogger.logf("[LINKMODE] Request unacked — staying on %s", getModeName(_applied));
    }
}
