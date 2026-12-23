#pragma once
#include <stdint.h>
#include "drivers/controls/NavigationGestureLogic.h"
#include "drivers/radio/RadioLinkMonitor.h"

// Drives the primary driving screen: connection-established transition, the
// no-connection safety warning, the rotating latency/loss/jitter indicator,
// and forwarding joystick input to the car.
class DashboardMode {
public:
    // Call once, right after setup() finishes bringing up ESP-NOW, so the
    // no-connection timeout has a reference point.
    void markSetupComplete();

    // Returns true if the user tapped to open the mode menu (caller should switch
    // to ModeSelect; no joystick data was sent this tick).
    bool update(int joystickX, int joystickY, NavigationGesture gesture);

    // Repaints the dashboard from the latest telemetry. Also used externally
    // when ModeSelect cancels back into Dashboard.
    void show();

private:
    void showSyncWarning();
    void showLinkLost();
    bool awaitingFirstContact(unsigned long now);
    void advanceConnectionScreens(bool newTelemetry, unsigned long now);
    void refreshLinkFreshness(unsigned long now);
    void showLinkLostIfSilent(unsigned long now);
    void updateLinkStats(bool newTelemetry);

    static constexpr unsigned long CONNECTION_MESSAGE_MS = 3000;
    // Telemetry arrives every TELEMETRY_INTERVAL_MS; nothing on the dashboard needs
    // redrawing that often, and each redraw costs a panel transfer.
    static constexpr unsigned long DASHBOARD_REPAINT_INTERVAL_MS = 250;
    static constexpr unsigned long NO_CONNECTION_TIMEOUT_MS = 15000;
    static constexpr unsigned long LOSS_WINDOW_MS = 5000; // recompute loss% over this rolling window

    bool _connectionEstablished = false;
    unsigned long _connectionEstablishedAt = 0;
    bool _dashboardShown = false;
    unsigned long _setupCompletedAt = 0;
    bool _syncWarningShown = false;

    // The dashboard repaints only when telemetry arrives, so a dropped link would
    // otherwise leave the last frame up looking live. Latched so the I2C panel is
    // not rewritten on every tick the link stays down.
    unsigned long _lastTelemetryAt = 0;
    uint32_t _lastTelemetryCount = 0;
    bool _linkLostShown = false;
    unsigned long _lastRepaintAt = 0;

    unsigned long _lossWindowStart = 0;
    RadioDeliveryStats _lossWindowBase{};
    int _lossPercent = -1; // -1 = not yet available
    int _jitterMs = -1; // -1 = not yet available
    int _prevRtt = -1;

    bool _carBatteryLow = false; // hysteresis latches (see BatteryLogic.h)
    bool _remoteBatteryLow = false;
};

extern DashboardMode dashboardMode;
