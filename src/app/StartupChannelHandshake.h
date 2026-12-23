#pragma once
#include "comm/ChannelScanner.h"

// The remote's boot-time channel handshake, with its screens. Split around ESP-NOW
// init because the WiFi scan must run before it while the advertisement needs it:
//
//   const ChannelScanResult scan = scanForQuietestChannel(); // BEFORE initEspNow()
//   initEspNow();
//   advertiseChannelAtStartup(scan);
//
// Both block, which is why they live here and not in the loop-time re-discovery
// (comm/ChannelSync.h) that takes over once setup() is done.

ChannelScanResult scanForQuietestChannel();

// Advertises the chosen channel on LINK_DISCOVERY_CHANNEL for one advertisement
// window, showing the scan result; the navigation button skips the rest of the wait.
void advertiseChannelAtStartup(const ChannelScanResult& scanResult);
