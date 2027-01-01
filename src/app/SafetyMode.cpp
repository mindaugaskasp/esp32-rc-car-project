#include "SafetyMode.h"
#include "ui/SafetyScreen.h"
#include "comm/DataTypes.h"
#include "comm/VehicleCommandSender.h"
#include <Arduino.h>

SafetyMode safetyMode;

void SafetyMode::begin() {
    _lastSendTime = 0;
    safetyScreen.show();
}

void SafetyMode::update(int, NavigationGesture gesture) {
    const unsigned long now = millis();

    // Force the ESC to neutral every tick. Sending continuously (not just on the
    // heartbeat cadence) cancels creep immediately and keeps the receiver's
    // packet-loss watchdog from tripping while the stop is engaged.
    if (_lastSendTime == 0 || now - _lastSendTime >= SEND_INTERVAL_MS) {
        const VehicleData stop = buildNeutralCommand();
        sendVehicleCommand(stop);
        _lastSendTime = now;
    }

    if (gesture == NavigationGesture::LongPress) requestExit();
}
