#include "SafetyMode.h"
#include "ui/SafetyScreen.h"
#include "comm/DataTypes.h"
#include "config/WifiConfig.h"
#include "drivers/radio/EspNowDriver.h"
#include <Arduino.h>

SafetyMode safetyMode;

void SafetyMode::begin() {
    _lastSendTime = 0;
    _wantsExit = false;
    safetyScreen.show();
}

void SafetyMode::update(NavigationGesture gesture) {
    unsigned long now = millis();

    // Force the ESC to neutral every tick. Sending continuously (not just on the
    // heartbeat cadence) cancels creep immediately and keeps the receiver's
    // packet-loss watchdog from tripping while the stop is engaged.
    if (_lastSendTime == 0 || now - _lastSendTime >= SEND_INTERVAL_MS) {
        VehicleData stop = makeNeutralCommand(static_cast<uint32_t>(now));
        sendData(stop, RECEIVER_MAC);
        _lastSendTime = now;
    }

    if (gesture == NavigationGesture::LongPress) _wantsExit = true;
}

bool SafetyMode::wantsExit() {
    bool result = _wantsExit;
    _wantsExit = false;
    return result;
}
