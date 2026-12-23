#pragma once
#include <stdint.h>
#include "drivers/controls/MenuCursorLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"

// The scrollable top-level mode menu (Dashboard / Drive Mode / Safety / Debug /
// Calibration / WiFi Ping / Long Range / Version / Reboot).
// Deliberately knows nothing about the other mode classes or TransmitterOperatingMode — it only
// reports selection/cancellation; the caller owns the actual mode switch.
class ModeSelectMenu {
public:
    // Supplies the list of row labels to display. Call once during setup before
    // the menu is first shown. The array must outlive the menu — pass a static/
    // constexpr table owned by the caller.
    void setEntries(const char* const* names, int8_t count);

    void show();

    enum class Result : uint8_t { None, Selected, Exit };
    // joystickY drives the up/down tap gesture; tap selects, long press exits to Dashboard.
    Result update(int joystickY, NavigationGesture gesture);

    int8_t getCursor() const { return _cursor; }
    void setCursor(int8_t cursor) { _cursor = cursor; }

private:
    const char* const* _names = nullptr; // caller-owned row labels
    int8_t _count = 0;
    int8_t _cursor = 0;
    MenuCursorState _cursorState{};
};

extern ModeSelectMenu modeSelectMenu;
