#pragma once

// Longest time between two passes of a loop, over a window the caller starts. Header-
// only and free of hardware so it is unit-tested; both boards report it as the one
// figure that shows a stalled control loop.
class LoopGapMonitor {
public:
    void notePass(unsigned long nowMs) {
        if (_hasPreviousPass && nowMs - _previousPassAtMs > _longestGapMs) {
            _longestGapMs = nowMs - _previousPassAtMs;
        }
        _previousPassAtMs = nowMs;
        _hasPreviousPass = true;
    }

    unsigned long getLongestGapMs() const { return _longestGapMs; }

    void startWindow() { _longestGapMs = 0; }

private:
    unsigned long _previousPassAtMs = 0;
    unsigned long _longestGapMs = 0;
    bool _hasPreviousPass = false;
};
