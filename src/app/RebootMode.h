#pragma once
#include "drivers/controls/NavigationGestureLogic.h"

// Counts down to a restart of the remote. A double tap, or the long press that goes
// back everywhere, cancels and returns to the menu; the link keeps running until the restart. The receiver re-listens for the
// channel advertisement on link loss, so the car reconnects without a power cycle.
class RebootMode {
public:
    void begin();
    void update(NavigationGesture gesture);
    bool wantsExit();

private:
    void showSecondsRemaining(int secondsRemaining);

    unsigned long _startedAtMs = 0;
    int _shownSecondsRemaining = 0;
    bool _wantsExit = false;
};

extern RebootMode rebootMode;
