#include "DashboardMode.h"
#include "comm/LinkQualityLogic.h"
#include "app/persistence/SettingsStore.h"
#include "comm/ChannelScanner.h"
#include "comm/TelemetryLink.h"
#include "comm/JoystickSender.h"
#include "config/ControlConfig.h"
#include "config/DebugConfig.h"
#include "drivers/controls/StickInput.h"
#include "ui/Screen.h"
#include "drivers/battery/BatteryLogic.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include <Arduino.h>
#include <cmath>

DashboardMode dashboardMode;

HomeState DashboardMode::getCurrentState() const {
    return getHomeStateFor(telemetryLink.isCarLinked(), telemetryLink.getLatest().isArmed != 0,
                           telemetryLink.hasProtocolMismatch(), telemetryLink.getReceivedCount() > 0);
}

void DashboardMode::updateLinkStats(bool newTelemetry) {
    if (newTelemetry) {
        const int latencyMs = telemetryLink.getLatencyMs();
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
    _shownState = getCurrentState();
    _lastRepaintAt = millis();

    const TelemetryData latest = telemetryLink.getLatest();
    const int carCellCount = getActiveSettings().driveTrain.batteryCellCount;
    _carBatteryLow = updateLowVoltageWarning(_carBatteryLow, latest.batteryMillivolts, carCellCount);
    _remoteBatteryLow = updateLowVoltageWarning(_remoteBatteryLow, getBatteryMillivolts(), BATTERY_REMOTE_CELL_COUNT);

    DashboardData dashboard{};
    dashboard.state = _shownState;
    dashboard.hasCarBatteryReading = isCarLinkedIn(_shownState) && isPackReading(latest.batteryMillivolts, carCellCount);
    dashboard.carBatteryVoltage = static_cast<float>(latest.batteryMillivolts) / 1000.0f;
    dashboard.carSignalStrengthDbm = latest.commandRssiDbm;
    dashboard.wifiChannel = getSelectedChannel();
    dashboard.remoteBatteryVoltage = getBatteryVoltage();
    _shownCarBatteryPercent = computeSteadiedBatteryPercent(
        _shownCarBatteryPercent, computeBatteryPercentFromMillivolts(latest.batteryMillivolts, carCellCount),
        BATTERY_PERCENT_HYSTERESIS);
    _shownRemoteBatteryPercent = computeSteadiedBatteryPercent(
        _shownRemoteBatteryPercent, computeBatteryPercentFromMillivolts(getBatteryMillivolts(), BATTERY_REMOTE_CELL_COUNT),
        BATTERY_PERCENT_HYSTERESIS);
    dashboard.carBatteryPercent = _shownCarBatteryPercent;
    dashboard.remoteBatteryPercent = _shownRemoteBatteryPercent;
    dashboard.carBatteryLow = _carBatteryLow;
    dashboard.remoteBatteryLow = _remoteBatteryLow;
    dashboard.driveModeName = getDriveModeName(getActiveSettings().driveMode);
    const int limitPercent = getDriveModeMaxThrottlePercent(getActiveSettings().driveMode, getActiveSettings().driveTrain);
    _needleSweep = buildNeedleSweepTo(_needleSweep, limitPercent, _lastRepaintAt);
    dashboard.throttleLimitPercent = computeNeedlePercent(_needleSweep, _lastRepaintAt);
    dashboard.latencyMs = telemetryLink.getLatencyMs();
    dashboard.lossPercent = _lossPercent;
    dashboard.jitterMs = _jitterMs;
    dashboard.debugMode = DEBUG_MODE_ENABLED;
    screen.showDashboard(dashboard);
}

bool DashboardMode::isRepaintDue(bool newTelemetry, unsigned long now) const {
    if (getCurrentState() != _shownState) return true;
    const unsigned long sinceRepaintMs = now - _lastRepaintAt;
    if (isNeedleSweeping(_needleSweep, _lastRepaintAt)) return sinceRepaintMs >= NEEDLE_REPAINT_INTERVAL_MS;
    if (isCarLinkedIn(_shownState)) return newTelemetry && sinceRepaintMs >= LINKED_REPAINT_INTERVAL_MS;
    return sinceRepaintMs >= UNLINKED_REPAINT_INTERVAL_MS;
}

// Only while the home screen names the mode, so it never changes unseen.
void DashboardMode::switchDriveModeOnClick(int joystickY) {
    const bool isNearRest = isThrottleNearRest(joystickY, getActiveSettings().throttle.centerRaw);
    if (!isDriveModeClick(_clickState, isDriveModeButtonPressed(), isNearRest, millis())) return;
    if (_shownState != HomeState::Ready) return;
    saveDriveMode(getNextDriveMode(getActiveSettings().driveMode));
    show();
}

// Clicking the left stick pushes it a little, which must not move the car.
static int getThrottleDuringClick(int joystickY) {
    const int centerRaw = getActiveSettings().throttle.centerRaw;
    return isDriveModeButtonPressed() && isThrottleNearRest(joystickY, centerRaw) ? centerRaw : joystickY;
}

void DashboardMode::refresh() {
    const bool newTelemetry = telemetryLink.hasFreshReport();
    updateLinkStats(newTelemetry);
    if (isRepaintDue(newTelemetry, millis())) show();
}

bool DashboardMode::update(int joystickX, int joystickY, NavigationGesture gesture) {
    // Dashboard is the root screen, so there is nothing to back out to: only a tap is
    // meaningful here, and it opens the mode menu instead of sending this tick.
    const bool opensMenu = gesture == NavigationGesture::Tap;

    // The command goes out before anything is drawn, so a repaint never delays it.
    if (!opensMenu) joystickSender.send(joystickX, getThrottleDuringClick(joystickY), getActiveSettings());
    switchDriveModeOnClick(joystickY);
    _isDriving = _shownState == HomeState::Ready && !isAxisAtRest(joystickY, buildJoystickRest(getActiveSettings()).throttle);

    refresh();
    return opensMenu;
}
