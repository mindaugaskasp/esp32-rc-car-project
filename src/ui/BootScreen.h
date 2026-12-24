#pragma once

// The one screen shown from power-on until the home screen, and again while counting
// down to a restart: what the remote is doing and how far along it is, with the
// firmware version in the corner. hint may be null.
class BootScreen {
public:
    // Sends immediately, for callers in setup() that are about to block.
    void show(const char* activity, int percentComplete, const char* hint = nullptr);
    // Queues the frame, for callers in the loop.
    void queue(const char* activity, int percentComplete, const char* hint);
};

extern BootScreen bootScreen;
