#pragma once
#include <stdint.h>
#include "drivers/controls/NavigationGestureLogic.h"

// Session Data mode: shows the accumulated session stats (distance, time,
// average/max speed) and, on a tap, a speed-over-time graph page. On the stats
// page a double tap resets the session and a long press exits to the mode menu;
// on the graph page a long press steps back to the stats page. Reads its data
// from sessionTracker; drives nothing. Mirrors WifiPingMode's begin()/update()/
// wantsExit() pattern.
class SessionMode {
public:
    void begin();
    void update(NavigationGesture gesture);
    // Returns true (once) when the user exits with a long press from the stats page.
    bool wantsExit();

private:
    enum class View : uint8_t { Stats, Graph };

    void draw();
    void updateStatsView(NavigationGesture gesture);

    View _view = View::Stats;
    bool _needsRedraw = true;
    bool _wantsExit = false;
};

extern SessionMode sessionMode;
