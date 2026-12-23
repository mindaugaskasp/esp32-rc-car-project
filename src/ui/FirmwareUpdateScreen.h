#pragma once
#include <stdint.h>

// Screens for the wireless firmware update. The choice and car screens are drawn
// from the normal loop; the remote's own update runs in a blocking loop, so its
// screens send their frame immediately.
class FirmwareUpdateScreen {
public:
    // remoteSelected marks which board a double tap would put into update mode.
    void showChoice(bool remoteSelected);
    void showCarRequested();
    void showRemoteWaiting();
    void showRemoteReceiving(uint8_t percentComplete);
    void showRemoteFailed();
};

extern FirmwareUpdateScreen firmwareUpdateScreen;
