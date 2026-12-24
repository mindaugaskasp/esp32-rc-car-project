#pragma once
#include <stdint.h>
#include "comm/LinkModeLogic.h"
#include "app/SettingScreen.h"

// Link Mode setting screen mode. Lets the user toggle the ESP-NOW radio PHY
// between Standard and Long Range from the remote: a tap requests the switch,
// which the LinkModeController then negotiates with the car. A long press exits.
// The mode itself only drives the UI and the toggle request — the actual
// handshake runs every loop tick in LinkModeController, independent of the
// active mode.
class LinkMode final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    static constexpr unsigned long SEND_INTERVAL_MS = 20; // keep the link warm for snappy negotiation

    void redrawIfChanged(bool force);

    unsigned long _lastSendTime = 0;

    LinkPhyMode _shownApplied = LinkPhyMode::Standard;
    bool _shownSwitching = false;
};

extern LinkMode linkMode;
