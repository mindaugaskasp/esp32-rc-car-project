#include "DashboardMode.h"
#include "comm/LinkQualityLogic.h"
#include "app/persistence/SettingsStore.h"
#include "comm/TelemetryLink.h"
#include "comm/JoystickSender.h"
#include "drivers/controls/DebugModeSwitch.h"
#include "config/ControlConfig.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include "ui/Screen.h"
#include "drivers/display/ScreenDriver.h"
#include "drivers/battery/BatteryLogic.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include <Arduino.h>
#include <cmath>

DashboardMode dashboardMode;

void DashboardMode::markSetupComplete() {
    _setupCompletedAt = millis();
}

void DashboardMode::showSyncWarning() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    driver->font(ScreenFont::Medium);
    driver->text(0, 10, "NO CONNECTION");
    driver->hline(0, 13, ScreenDriver::W);
    driver->font(ScreenFont::Small);
    driver->text(0, 25, "Searching for car");
    driver->text(0, 35, "on discovery channel.");
    driver->text(0, 45, "Power the car on -");
    driver->text(0, 55, "it will be found.");
    driver->queueFrame();
}

void DashboardMode::showLinkLost() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    driver->font(ScreenFont::Medium);
    driver->text(0, 10, "LINK LOST");
    driver->hline(0, 13, ScreenDriver::W);
    driver->font(ScreenFont::Small);
    driver->text(0, 27, "Car not responding.");
    driver->text(0, 37, "Motor held neutral.");
    driver->text(0, 47, "Reconnecting...");
    driver->font(ScreenFont::Tiny);
    driver->text(0, 62, "Rtap:menu");
    driver->queueFrame();
}

// Link freshness comes from the packet COUNT: process() is only called while this
// mode is active, so it would miss reports taken by another mode. The status LED
// counts packets too, so the light and this screen agree by construction.
void DashboardMode::refreshLinkFreshness(unsigned long now) {
    const uint32_t telemetryCount = telemetryLink.getReceivedCount();
    if (telemetryCount == _lastTelemetryCount) return;
    _lastTelemetryCount = telemetryCount;
    _lastTelemetryAt = now;
    if (_linkLostShown) show(); // telemetry is back; show() clears the latch and repaints
}

void DashboardMode::showLinkLostIfSilent(unsigned long now) {
    if (!_dashboardShown || _linkLostShown) return;
    if (now - _lastTelemetryAt <= LINK_SILENCE_TIMEOUT_MS) return;
    showLinkLost();
    _linkLostShown = true;
}

void DashboardMode::updateLinkStats(bool newTelemetry) {
    if (newTelemetry) {
        int latencyMs = telemetryLink.getLatencyMs();
        if (latencyMs >= 0) {
            if (_prevRtt >= 0) _jitterMs = abs(latencyMs - _prevRtt);
            _prevRtt = latencyMs;
        }
    }

    // Loss is what the radio could not deliver, judged by its own acknowledgements,
    // so it covers every frame sent, heartbeats included.
    const unsigned long now = millis();
    if (_lossWindowStart != 0 && now - _lossWindowStart < LOSS_WINDOW_MS) return;
    const RadioDeliveryStats delivery = getRadioDeliveryStats();
    if (_lossWindowStart != 0) {
        _lossPercent = computeLossPercent(delivery.deliveredCount - _lossWindowBase.deliveredCount,
                                          delivery.undeliveredCount - _lossWindowBase.undeliveredCount);
    }
    _lossWindowStart = now;
    _lossWindowBase = delivery;
}

void DashboardMode::show() {
    // Re-arm the silence check: a repaint requested from outside (returning here
    // from the menu) must not leave a stale LINK LOST latched, nor hide a link that
    // is still down — the next tick re-evaluates either way.
    _linkLostShown = false;

    TelemetryData latest = telemetryLink.getLatest();
    float remoteBatteryVoltage = getBatteryVoltage();

    _carBatteryLow = updateLowVoltageWarning(_carBatteryLow, latest.batteryMillivolts,
                                             BATTERY_CAR_LOW_MILLIVOLTS, BATTERY_WARNING_HYSTERESIS_MILLIVOLTS);
    _remoteBatteryLow = updateLowVoltageWarning(_remoteBatteryLow, getBatteryMillivolts(),
                                                BATTERY_REMOTE_LOW_MILLIVOLTS, BATTERY_WARNING_HYSTERESIS_MILLIVOLTS);

    DashboardData dashboard;
    dashboard.carBatteryVoltage = static_cast<float>(latest.batteryMillivolts) / 1000.0f;
    dashboard.carSignalStrengthDbm = latest.commandRssiDbm;
    dashboard.carArmed = latest.isArmed != 0;
    dashboard.remoteBatteryVoltage = remoteBatteryVoltage;
    dashboard.carBatteryLow = _carBatteryLow;
    dashboard.remoteBatteryLow = _remoteBatteryLow;
    dashboard.driveModeName = driveModeName(activeSettings().driveMode);
    dashboard.latencyMs = telemetryLink.getLatencyMs();
    dashboard.lossPercent = _lossPercent;
    dashboard.jitterMs = _jitterMs;
    dashboard.debugMode = isDebugModeActive();
    screen.showDashboard(dashboard);
}

// Held until the first telemetry ever arrives. Until then there is no dashboard to
// draw, only the warning that the car has not been heard from.
bool DashboardMode::awaitingFirstContact(unsigned long now) {
    if (_connectionEstablished || _setupCompletedAt == 0) return false;
    // A car switched on after the warning went up still has to end the wait.
    if (telemetryLink.getReceivedCount() > 0) return false;
    if (now - _setupCompletedAt <= NO_CONNECTION_TIMEOUT_MS) return false;
    if (!_syncWarningShown) {
        showSyncWarning();
        _syncWarningShown = true;
    }
    return true;
}

// The "connected" banner holds for CONNECTION_MESSAGE_MS before the dashboard
// itself takes over, so the transition is readable rather than a flicker.
void DashboardMode::advanceConnectionScreens(bool newTelemetry, unsigned long now) {
    if (newTelemetry) {
        if (!_connectionEstablished) {
            _connectionEstablished = true;
            _connectionEstablishedAt = now;
        }
        if (!_dashboardShown) {
            screen.showConnectionEstablished();
        } else {
            show();
        }
    }
    if (_connectionEstablished && !_dashboardShown
            && now - _connectionEstablishedAt >= CONNECTION_MESSAGE_MS) {
        _dashboardShown = true;
        show();
    }
}

bool DashboardMode::update(int joystickX, int joystickY, NavigationGesture gesture) {
    const unsigned long now = millis();

    // Dashboard is the root screen, so there is nothing to back out to: only a tap is
    // meaningful here, and it opens the mode menu instead of sending this tick.
    const bool awaitingContact = awaitingFirstContact(now);
    const bool opensMenu = !awaitingContact && gesture == NavigationGesture::Tap;

    // The command goes out before anything is drawn, so a repaint never delays it.
    if (!opensMenu) joystickSender.send(joystickX, joystickY, RECEIVER_MAC);
    if (awaitingContact) return false;

    const bool newTelemetry = telemetryLink.process();
    advanceConnectionScreens(newTelemetry, now);

    updateLinkStats(newTelemetry);
    refreshLinkFreshness(now);
    showLinkLostIfSilent(now);
    return opensMenu;
}
