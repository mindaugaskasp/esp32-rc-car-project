#pragma once
#include "drivers/radio/RadioLinkMonitor.h"
#include <stdint.h>
#include "ui/WifiPingScreen.h"
#include "drivers/controls/NavigationGestureLogic.h"

// Sends a fixed-rate ping to the car and renders round-trip stats. Mirrors
// CalibrationFlow's begin()/update()/wantsExit() pattern.
class WifiPingMode {
public:
    // Resets all stats. Call both when entering this mode and to manually
    // reset the running stats (a tap) while already in it.
    void begin();
    void update(NavigationGesture gesture);
    // Returns true (once) when the user requests exit with a long press.
    bool wantsExit();

private:
    static constexpr int PING_RTT_UNSET = 9999; // sentinel for minRtt before any reply arrives
    static constexpr unsigned long SEND_INTERVAL_MS = 20;
    static constexpr unsigned long SCREEN_REFRESH_MS = 200; // 5Hz — avoid I2C overhead slowing the send rate

    void sendPingIfDue(unsigned long now);
    void accumulateRttStats();
    void refreshScreenIfDue(unsigned long now);

    PingStats _stats{};
    long _rttSum = 0;
    uint32_t _rttSampleTotal = 0; // valid-RTT samples folded into _rttSum so far
    int _prevRtt = -1;
    RadioDeliveryStats _deliveryAtBegin{};
    unsigned long _lastSendTime = 0;
    unsigned long _lastScreenUpdate = 0;
    bool _wantsExit = false;
};

extern WifiPingMode wifiPingMode;
