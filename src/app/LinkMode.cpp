#include "LinkMode.h"
#include "ui/LinkModeScreen.h"
#include "comm/LinkModeController.h"
#include "comm/DataTypes.h"
#include "comm/VehicleCommandSender.h"
#include <Arduino.h>

LinkMode linkMode;

void LinkMode::begin() {
    _lastSendTime = 0;
    redrawIfChanged(/*force=*/true);
}

void LinkMode::redrawIfChanged(bool force) {
    const LinkPhyMode applied = linkModeController.getApplied();
    const bool switching = linkModeController.isSwitching();
    if (force || applied != _shownApplied || switching != _shownSwitching) {
        _shownApplied = applied;
        _shownSwitching = switching;
        linkModeScreen.show(applied, switching);
    }
}

void LinkMode::update(int, NavigationGesture gesture) {
    const unsigned long now = millis();

    // Send neutral continuously (not just on the loop heartbeat) so the handshake
    // has a steady stream of frames to ride and settles quickly. This mode never
    // drives the car.
    if (_lastSendTime == 0 || now - _lastSendTime >= SEND_INTERVAL_MS) {
        const VehicleData neutral = buildNeutralCommand();
        sendVehicleCommand(neutral);
        _lastSendTime = now;
    }

    if (gesture == NavigationGesture::Tap) linkModeController.requestToggle();
    if (gesture == NavigationGesture::LongPress) requestExit();

    redrawIfChanged(/*force=*/false);
}
