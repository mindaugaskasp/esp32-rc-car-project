#include "DashboardMode.h"
#include "comm/LinkQualityLogic.h"
#include "app/persistence/SettingsStore.h"
#include "comm/ChannelScanner.h"
#include "comm/TelemetryLink.h"
#include "comm/JoystickSender.h"
#include "drivers/controls/DebugModeSwitch.h"
#include "config/ControlConfig.h"
#include "ui/Screen.h"
#include "drivers/battery/BatteryLogic.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include <Arduino.h>
#include <cmath>

DashboardMode dashboardMode;

HomeState DashboardMode::currentState() const {
    return homeStateFor(telemetryLink.isCarLinked(), telemetryLink.getLatest().isArmed != 0,
                        telemetryLink.hasProtocolMismatch(), telemetryLink.getReceivedCount() > 0);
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
    _shownState = currentState();
    _lastRepaintAt = millis();

    const TelemetryData latest = telemetryLink.getLatest();
    _carBatteryLow = updateLowVoltageWarning(_carBatteryLow, latest.batteryMillivolts,
                                             BATTERY_CAR_LOW_MILLIVOLTS, BATTERY_WARNING_HYSTERESIS_MILLIVOLTS);
    _remoteBatteryLow = updateLowVoltageWarning(_remoteBatteryLow, getBatteryMillivolts(),
                                                BATTERY_REMOTE_LOW_MILLIVOLTS, BATTERY_WARNING_HYSTERESIS_MILLIVOLTS);

    DashboardData dashboard;
    dashboard.state = _shownState;
    dashboard.carBatteryVoltage = static_cast<float>(latest.batteryMillivolts) / 1000.0f;
    dashboard.carSignalStrengthDbm = latest.commandRssiDbm;
    dashboard.wifiChannel = getSelectedChannel();
    dashboard.remoteBatteryVoltage = getBatteryVoltage();
    _shownCarBatteryPercent = steadiedBatteryPercent(
        _shownCarBatteryPercent, batteryPercentFromMillivolts(latest.batteryMillivolts, BATTERY_CAR_CELL_COUNT),
        BATTERY_PERCENT_HYSTERESIS);
    _shownRemoteBatteryPercent = steadiedBatteryPercent(
        _shownRemoteBatteryPercent, batteryPercentFromMillivolts(getBatteryMillivolts(), BATTERY_REMOTE_CELL_COUNT),
        BATTERY_PERCENT_HYSTERESIS);
    dashboard.carBatteryPercent = _shownCarBatteryPercent;
    dashboard.remoteBatteryPercent = _shownRemoteBatteryPercent;
    dashboard.carBatteryLow = _carBatteryLow;
    dashboard.remoteBatteryLow = _remoteBatteryLow;
    dashboard.driveModeName = driveModeName(activeSettings().driveMode);
    dashboard.latencyMs = telemetryLink.getLatencyMs();
    dashboard.lossPercent = _lossPercent;
    dashboard.jitterMs = _jitterMs;
    dashboard.debugMode = isDebugModeActive();
    screen.showDashboard(dashboard);
}

bool DashboardMode::isRepaintDue(bool newTelemetry, unsigned long now) const {
    if (currentState() != _shownState) return true;
    const unsigned long sinceRepaintMs = now - _lastRepaintAt;
    if (isCarLinkedIn(_shownState)) return newTelemetry && sinceRepaintMs >= LINKED_REPAINT_INTERVAL_MS;
    return sinceRepaintMs >= UNLINKED_REPAINT_INTERVAL_MS;
}

bool DashboardMode::update(int joystickX, int joystickY, NavigationGesture gesture) {
    // Dashboard is the root screen, so there is nothing to back out to: only a tap is
    // meaningful here, and it opens the mode menu instead of sending this tick.
    const bool opensMenu = gesture == NavigationGesture::Tap;

    // The command goes out before anything is drawn, so a repaint never delays it.
    if (!opensMenu) joystickSender.send(joystickX, joystickY, activeSettings());

    const bool newTelemetry = telemetryLink.hasFreshReport();
    updateLinkStats(newTelemetry);
    if (isRepaintDue(newTelemetry, millis())) show();
    return opensMenu;
}
