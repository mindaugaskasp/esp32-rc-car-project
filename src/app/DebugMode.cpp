#include "DebugMode.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include "comm/TelemetryLink.h"
#include "comm/JoystickSender.h"
#include "config/ControlConfig.h"
#include "app/persistence/SettingsStore.h"
#include "drivers/debug/PacketTrace.h"
#include "ui/DebugScreen.h"
#include <stdio.h>

DebugMode debugMode;

void DebugMode::begin() {
    _page = Page::Joystick;
}

bool DebugMode::update(int joystickX, int joystickY, NavigationGesture gesture) {
    if (gesture == NavigationGesture::Tap) {
        _page = static_cast<Page>((static_cast<uint8_t>(_page) + 1) % PAGE_COUNT);
    }
    // The trace flag is a per-page action, so it is only offered where its state
    // is on screen; every other page ignores a double tap.
    if (gesture == NavigationGesture::DoubleTap && _page == Page::PacketTrace) {
        togglePacketTrace();
    }

    // The command goes out before anything is drawn, so a repaint never delays it.
    const bool exits = gesture == NavigationGesture::LongPress;
    if (!exits) joystickSender.send(joystickX, joystickY, getActiveSettings());
    draw(joystickX, joystickY);
    return exits;
}

void DebugMode::draw(int joystickX, int joystickY) {
    char pageTag[8];
    snprintf(pageTag, sizeof(pageTag), "%u/%u",
             static_cast<unsigned>(_page) + 1, static_cast<unsigned>(PAGE_COUNT));

    switch (_page) {
        case Page::Joystick:
            debugScreen.showJoystickData(joystickX, joystickY, pageTag);
            break;
        case Page::Telemetry:
            debugScreen.showTelemetry(telemetryLink.getLatest(), getPeerSignalStrengthDbm(),
                                      telemetryLink.getLostReportCount(), pageTag);
            break;
        case Page::PacketTrace:
            debugScreen.showPacketTrace(isPacketTraceEnabled(), pageTag);
            break;
    }
}
