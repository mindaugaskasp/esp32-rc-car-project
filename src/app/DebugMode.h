#pragma once

#include <stdint.h>
#include "drivers/controls/NavigationGestureLogic.h"

// Debug info screen: a set of pages (raw joystick readings, inbound telemetry,
// packet trace) that the user cycles through with a tap. A long press opens the
// mode menu. Joystick input is forwarded to the car every tick regardless of the
// visible page.
class DebugMode {
public:
    // Reset to the first page. Call on mode entry.
    void begin();

    // Returns true if the user long-pressed to open the mode menu (caller should
    // switch to ModeSelect; no joystick data was sent this tick).
    bool update(int joystickX, int joystickY, NavigationGesture gesture);

private:
    // Pages shown in this mode; a tap advances to the next one, wrapping around.
    // Add an entry here and a case in draw() to introduce another page.
    enum class Page : uint8_t { Joystick, Telemetry, PacketTrace };
    static constexpr uint8_t PAGE_COUNT = 3;

    void draw(int joystickX, int joystickY);

    Page _page = Page::Joystick;
};

extern DebugMode debugMode;
