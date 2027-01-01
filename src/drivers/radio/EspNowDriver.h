#pragma once
#include <Arduino.h>

// Queues one frame for the peer. Returns false when the radio refused to queue it;
// whether a queued frame was then acknowledged is reported by RadioLinkMonitor.
bool sendFrame(const uint8_t* mac, const uint8_t* payload, size_t payloadLength);

// Frames the radio refused to queue since boot.
uint32_t getRejectedSendCount();

// Switch this board's ESP-NOW transmit rate between Standard and Long Range (LR).
// Reception of both is always on. Both boards call this; the coordination that keeps them in step lives in
// comm/LinkModeController (transmitter) and VehicleCommandReceiver (receiver).
void applyLinkPhyMode(bool longRange);

void initEspNow();

// Ends the ESP-NOW session and forgets every peer; initEspNow() starts a new one.
void stopEspNow();

// Also switches the radio itself off, for the rest of this boot.
void stopRadio();
void addPeer(const uint8_t* macAddress);
void printMacAddress();

// Bytes needed to hold a MAC formatted as "AA:BB:CC:DD:EE:FF" plus the null
// terminator (17 characters + 1).
static constexpr size_t MAC_STRING_BUFFER_SIZE = 18;

// Formats a 6-byte MAC into out as "AA:BB:CC:DD:EE:FF". out must hold at least
// MAC_STRING_BUFFER_SIZE bytes.
void formatMac(char* out, const uint8_t* mac);

// This board's own MAC, the one its peer must know, formatted the same way.
void formatOwnMac(char* out);
