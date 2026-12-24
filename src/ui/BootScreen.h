#pragma once

// The one screen shown from power-on until the home screen: what the remote is doing
// and how far along it is, with the firmware version in the corner.
class BootScreen {
public:
    // Sends immediately: every caller is about to block. hint may be null.
    void show(const char* activity, int percentComplete, const char* hint = nullptr);
};

extern BootScreen bootScreen;
