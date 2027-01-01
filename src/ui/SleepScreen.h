#pragma once

// Says how to wake the remote, then goes dark. Shown outside the loop, so it sends its
// frame at once.
class SleepScreen {
public:
    void show();
    void turnOff();
};

extern SleepScreen sleepScreen;
