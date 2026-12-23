#pragma once
#include "comm/ChannelScanner.h"

// Transmitter-side startup channel handshake, split around ESP-NOW init because the
// WiFi scan must run before ESP-NOW is initialized while the broadcast needs it:
//
//   ChannelScanResult scan = scanChannel();      // BEFORE initEspNow()
//   initEspNow();
//   broadcastChannelToReceiver(scan);            // needs ESP-NOW
//   applyWifiChannel(scan.bestChannel);
//
// Mirrors the receiver's single-call waitForChannelAdvertisement().

// Scan for the least congested 2.4GHz channel, showing progress on the WiFi-scan
// screen. MUST be called BEFORE initEspNow() (see ChannelScanner.h).
ChannelScanResult scanChannel();

// Advertise the chosen channel to the receiver on LINK_DISCOVERY_CHANNEL for a fixed
// window, showing scan results. Requires initEspNow() to have run first.
void broadcastChannelToReceiver(const ChannelScanResult& scanResult);

// Call every loop() tick with the operational channel and whether telemetry arrived
// this tick. Runs the shared two-phase fallback in comm/LinkDiscoveryLogic.h so a
// receiver that booted late, moved channel, or lost sync finds us again without the
// transmitter being rebooted: first alternating with the operational channel, then
// camping on LINK_DISCOVERY_CHANNEL and advertising there for as long as the link
// stays down. Non-blocking — the phases advance across loop ticks.
void updateChannelReadvertise(unsigned long now, uint8_t operationalChannel, bool telemetryReceived);
