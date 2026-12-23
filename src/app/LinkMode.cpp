#include "LinkMode.h"
#include "ui/LinkModeScreen.h"
#include "comm/LinkModeController.h"
#include "comm/DataTypes.h"
#include "config/WifiConfig.h"
#include "drivers/radio/EspNowDriver.h"
#include <Arduino.h>

LinkMode linkMode;

void LinkMode::begin() {
    _lastSendTime = 0;
    _wantsExit = false;
    redrawIfChanged(/*force=*/true);
}

void LinkMode::redrawIfChanged(bool force) {
    LinkPhyMode applied = linkModeController.applied();
    bool switching = linkModeController.switching();
    if (force || applied != _shownApplied || switching != _shownSwitching) {
        _shownApplied = applied;
        _shownSwitching = switching;
        linkModeScreen.show(applied, switching);
    }
}

void LinkMode::update(NavigationGesture gesture) {
    unsigned long now = millis();

    // Send neutral continuously (not just on the loop heartbeat) so the handshake
    // has a steady stream of frames to ride and settles quickly. This mode never
    // drives the car.
    if (_lastSendTime == 0 || now - _lastSendTime >= SEND_INTERVAL_MS) {
        VehicleData neutral = makeNeutralCommand(static_cast<uint32_t>(now));
        sendData(neutral, RECEIVER_MAC);
        _lastSendTime = now;
    }

    if (gesture == NavigationGesture::Tap) linkModeController.requestToggle();
    if (gesture == NavigationGesture::LongPress) _wantsExit = true;

    redrawIfChanged(/*force=*/false);
}

bool LinkMode::wantsExit() {
    bool result = _wantsExit;
    _wantsExit = false;
    return result;
}
