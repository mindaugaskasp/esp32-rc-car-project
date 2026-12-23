#include "DashboardMode.h"
#include "app/SessionTracker.h"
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
#include "drivers/hall/SpeedLogic.h"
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
    driver->flush();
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
    driver->flush();
}

// Link freshness comes from the packet COUNT, never from process(): process()
// dedups on (voltage, RPM), so a car standing still with a steady battery yields
// false for every packet while the link is perfectly alive. The status LED already
// counts packets, so keying off the same source makes the light and this screen
// agree by construction rather than by coincidence.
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

    unsigned long now = millis();
    uint32_t sentCount = joystickSender.getSentCount();
    uint32_t receivedCount = telemetryLink.getReceivedCount();

    if (_lossWindowStart == 0) {
        _lossWindowStart = now;
        _lossWindowSentBase = sentCount;
        _lossWindowReceivedBase = receivedCount;
        return;
    }
    if (now - _lossWindowStart >= LOSS_WINDOW_MS) {
        uint32_t sentInWindow = sentCount - _lossWindowSentBase;
        uint32_t receivedInWindow = receivedCount - _lossWindowReceivedBase;
        if (sentInWindow > 0) {
            uint32_t lostInWindow = (receivedInWindow < sentInWindow) ? (sentInWindow - receivedInWindow) : 0;
            _lossPercent = static_cast<int>(lostInWindow * 100 / sentInWindow);
        }
        _lossWindowStart = now;
        _lossWindowSentBase = sentCount;
        _lossWindowReceivedBase = receivedCount;
    }
}

static int millivoltsFromVolts(float volts) {
    return static_cast<int>(volts * 1000.0f + 0.5f);
}

void DashboardMode::show() {
    // Re-arm the silence check: a repaint requested from outside (returning here
    // from the menu) must not leave a stale LINK LOST latched, nor hide a link that
    // is still down — the next tick re-evaluates either way.
    _linkLostShown = false;

    TelemetryData latest = telemetryLink.getLatest();
    float remoteBatteryVoltage = getBatteryVoltage();

    _carBatteryLow = updateLowVoltageWarning(_carBatteryLow, millivoltsFromVolts(latest.batteryVoltage),
                                             BATTERY_CAR_LOW_MILLIVOLTS, BATTERY_WARNING_HYSTERESIS_MILLIVOLTS);
    _remoteBatteryLow = updateLowVoltageWarning(_remoteBatteryLow, millivoltsFromVolts(remoteBatteryVoltage),
                                                BATTERY_REMOTE_LOW_MILLIVOLTS, BATTERY_WARNING_HYSTERESIS_MILLIVOLTS);

    DashboardData dashboard;
    dashboard.carBatteryVoltage = latest.batteryVoltage;
    dashboard.remoteBatteryVoltage = remoteBatteryVoltage;
    dashboard.carBatteryLow = _carBatteryLow;
    dashboard.remoteBatteryLow = _remoteBatteryLow;
    dashboard.speedRpm = latest.speedRpm;
    dashboard.speedKmh = motorRpmToKmh(latest.speedRpm);
    dashboard.maxSpeedKmh = sessionTracker.stats().maxSpeedKmh;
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
        sessionTracker.recordSpeed(telemetryLink.getLatest().speedRpm);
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

    if (awaitingFirstContact(now)) {
        joystickSender.send(joystickX, joystickY, RECEIVER_MAC);
        return false;
    }

    const bool newTelemetry = telemetryLink.process();
    advanceConnectionScreens(newTelemetry, now);

    updateLinkStats(newTelemetry);
    refreshLinkFreshness(now);
    showLinkLostIfSilent(now);

    // Dashboard is the root screen, so there is nothing to back out to: only a
    // tap is meaningful here, and it opens the mode menu.
    if (gesture == NavigationGesture::Tap) return true;

    joystickSender.send(joystickX, joystickY, RECEIVER_MAC);
    return false;
}
