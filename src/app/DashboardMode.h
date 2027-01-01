#pragma once
#include <stdint.h>
#include "drivers/controls/DriveModeClickLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include "ui/HomeStateLogic.h"
#include "ui/SpeedometerLogic.h"

// Drives the home screen and forwards joystick input to the car. The screen is up
// from the end of setup(), with or without the car.
class DashboardMode {
public:
    // Returns true if the user tapped to open the mode menu (caller should switch
    // to ModeSelect; no joystick data was sent this tick).
    bool update(int joystickX, int joystickY, NavigationGesture gesture);

    // True while the throttle is off center and the car obeys it.
    bool isDriving() const { return _isDriving; }

    // Repaints the home screen for the car's current state. Also used externally at
    // the end of setup() and when ModeSelect cancels back into Dashboard.
    void show();
    // Repaints it if something on it has changed. For a tick that drives nothing.
    void refresh();

private:
    HomeState getCurrentState() const;
    bool isRepaintDue(bool newTelemetry, unsigned long now) const;
    void updateLinkStats(bool newTelemetry);
    void switchDriveModeOnClick(int joystickY);

    // Telemetry arrives every TELEMETRY_INTERVAL_MS; nothing on the screen needs
    // redrawing that often, and each redraw costs a panel transfer.
    static constexpr unsigned long LINKED_REPAINT_INTERVAL_MS = 250;
    // Without the car only the remote's own battery changes.
    static constexpr unsigned long UNLINKED_REPAINT_INTERVAL_MS = 1000;
    // While the needle moves: as fast as the panel takes frames.
    static constexpr unsigned long NEEDLE_REPAINT_INTERVAL_MS = 100;
    static constexpr unsigned long LOSS_WINDOW_MS = 5000; // recompute loss% over this rolling window

    NeedleSweep _needleSweep{};
    DriveModeClickState _clickState{};
    bool _isDriving = false;
    HomeState _shownState = HomeState::Searching;
    unsigned long _lastRepaintAt = 0;

    unsigned long _lossWindowStart = 0;
    RadioDeliveryStats _lossWindowBase{};
    int _lossPercent = -1; // -1 = not yet available
    int _jitterMs = -1; // -1 = not yet available
    int _prevRtt = -1;

    bool _carBatteryLow = false; // hysteresis latches (see BatteryLogic.h)
    bool _remoteBatteryLow = false;
    int _shownCarBatteryPercent = -1; // -1 until first shown (see computeSteadiedBatteryPercent)
    int _shownRemoteBatteryPercent = -1;
};

extern DashboardMode dashboardMode;
