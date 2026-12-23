#pragma once
#include <stdint.h>

// Screens for the wireless firmware update. The choice and car screens are drawn
// from the normal loop; the remote's own update runs in a blocking loop, so its
// screens send their frame immediately.
class FirmwareUpdateScreen {
public:
    void showChoice();
    void showCarRequested();
    void showRemoteWaiting();
    void showRemoteReceiving(uint8_t percentComplete);
    void showRemoteFailed();
};

extern FirmwareUpdateScreen firmwareUpdateScreen;
