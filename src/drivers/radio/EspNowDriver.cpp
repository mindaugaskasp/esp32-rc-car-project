#include "EspNowDriver.h"
#include "config/WifiConfig.h"
#include <esp_now.h>
#include <esp_wifi.h>
#include <WiFi.h>
#include "drivers/debug/DebugLogger.h"
#include "drivers/radio/RadioLinkMonitor.h"

static const char* espNowErrorToString(esp_err_t code) {
    switch (code) {
        case ESP_OK: return "ESP_OK";
        case ESP_ERR_ESPNOW_NOT_INIT: return "ESP_ERR_ESPNOW_NOT_INIT";
        case ESP_ERR_ESPNOW_ARG: return "ESP_ERR_ESPNOW_ARG";
        case ESP_ERR_ESPNOW_NO_MEM: return "ESP_ERR_ESPNOW_NO_MEM";
        case ESP_ERR_ESPNOW_FULL: return "ESP_ERR_ESPNOW_FULL";
        case ESP_ERR_ESPNOW_NOT_FOUND: return "ESP_ERR_ESPNOW_NOT_FOUND";
        case ESP_ERR_ESPNOW_INTERNAL: return "ESP_ERR_ESPNOW_INTERNAL";
        case ESP_ERR_ESPNOW_EXIST: return "ESP_ERR_ESPNOW_EXIST";
        case ESP_ERR_ESPNOW_IF: return "ESP_ERR_ESPNOW_IF";
        default: return "ESP_ERR_UNKNOWN";
    }
}

void applyLinkPhyMode(bool longRange) {
    // Must run after the WiFi driver is started (WiFi.mode() / esp_now_init() have
    // done so). Keep B/G/N alongside LR so the interface still supports standard
    // rates; LR alone would make it LR-only. LR is Espressif-proprietary, so it
    // only interoperates ESP32-to-ESP32.
    uint8_t protocols = WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N;
    if (longRange) protocols |= WIFI_PROTOCOL_LR;
    esp_err_t protocolResult = esp_wifi_set_protocol(WIFI_IF_STA, protocols);
    // The protocol bitmap only decides what this board can receive. ESP-NOW sends at a
    // fixed rate that has to be set separately, or "Long Range" keeps transmitting at
    // the standard 1 Mbps.
    if (protocolResult == ESP_OK) {
        protocolResult = esp_wifi_config_espnow_rate(
            WIFI_IF_STA, longRange ? WIFI_PHY_RATE_LORA_250K : WIFI_PHY_RATE_1M_L);
    }
    if (protocolResult != ESP_OK) {
        debugLogger.logf("Failed to set PHY protocol (LR=%d): %d", longRange ? 1 : 0, protocolResult);
    } else {
        debugLogger.logf("PHY set to %s", longRange ? "Long Range" : "Standard");
    }
}

void initEspNow() {
    WiFi.mode(WIFI_STA);
    // Modem power save lets the radio doze between beacons; a control link wants it
    // listening all the time.
    esp_wifi_set_ps(WIFI_PS_NONE);

    // Boot PHY: ESP_NOW_LONG_RANGE is the compile-time default. Long Range can also
    // be toggled at runtime from the transmitter's Link Mode screen; that state is
    // session-only, so every board comes up on this default ("usual mode").
    applyLinkPhyMode(ESP_NOW_LONG_RANGE);

    esp_err_t initResult = esp_now_init();
    if (initResult != ESP_OK) {
        debugLogger.logf("Failed to initialize ESP-NOW: %d", initResult);
    } else {
        debugLogger.log("ESP-NOW initialized");
    }
    initRadioLinkMonitor();
}

static uint32_t rejectedSendCount = 0;

bool sendFrame(const uint8_t* mac, const uint8_t* payload, size_t payloadLength) {
    if (esp_now_send(mac, payload, payloadLength) == ESP_OK) return true;
    rejectedSendCount++;
    return false;
}

uint32_t getRejectedSendCount() {
    return rejectedSendCount;
}


void formatMac(char* out, const uint8_t* mac) {
    snprintf(out, MAC_STRING_BUFFER_SIZE, "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

void addPeer(const uint8_t* macAddress) {
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, macAddress, MAC_ADDRESS_LENGTH);
    peerInfo.channel = 0;
    peerInfo.ifidx = WIFI_IF_STA;
    peerInfo.encrypt = false;

    esp_err_t peerResult = esp_now_add_peer(&peerInfo);
    char peerMac[MAC_STRING_BUFFER_SIZE];
    formatMac(peerMac, macAddress);
    if (peerResult != ESP_OK) {
        debugLogger.logf("Failed to add peer %s: %s (%d)", peerMac, espNowErrorToString(peerResult), peerResult);
    } else {
        debugLogger.logf("Peer added: %s", peerMac);
    }
}

void printMacAddress() {
#ifdef IS_TRANSMITTER
    debugLogger.logf("Transmitter MAC: %s", WiFi.macAddress().c_str());
#elif defined(IS_RECEIVER)
    debugLogger.logf("Receiver MAC: %s", WiFi.macAddress().c_str());
#else
    debugLogger.logf("Device MAC: %s", WiFi.macAddress().c_str());
#endif
}

#ifdef IS_TRANSMITTER
static unsigned long lastSendTimeMs = 0;
static uint8_t outgoingLinkMode = 0; // LinkPhyMode stamped on every outgoing frame

void setOutgoingLinkMode(uint8_t mode) {
    outgoingLinkMode = mode;
}

static int16_t outgoingServoTrimMicros = SERVO_DEFAULT_TRIM_MICROS;
static int16_t outgoingServoLeftTravelMicros = SERVO_DEFAULT_TRAVEL_MICROS;
static int16_t outgoingServoRightTravelMicros = SERVO_DEFAULT_TRAVEL_MICROS;
static bool outgoingServoDirectionReversed = SERVO_DEFAULT_DIRECTION_REVERSED;

void setOutgoingServoCalibration(int16_t trimMicros, int16_t leftTravelMicros,
                                 int16_t rightTravelMicros, bool isDirectionReversed) {
    outgoingServoDirectionReversed = isDirectionReversed;
    outgoingServoTrimMicros = trimMicros;
    outgoingServoLeftTravelMicros = leftTravelMicros;
    outgoingServoRightTravelMicros = rightTravelMicros;
}

static uint16_t nextSequenceNumber = 0;

void sendData(VehicleData data, const uint8_t* mac) {
    data.protocolVersion = LINK_PROTOCOL_VERSION;
    data.sequenceNumber = nextSequenceNumber++;
    data.linkMode = outgoingLinkMode;
    data.servoTrimMicros = outgoingServoTrimMicros;
    data.servoLeftTravelMicros = outgoingServoLeftTravelMicros;
    data.servoRightTravelMicros = outgoingServoRightTravelMicros;
    data.servoDirectionReversed = outgoingServoDirectionReversed ? 1 : 0;
    sendFrame(mac, reinterpret_cast<const uint8_t*>(&data), sizeof(data));
    lastSendTimeMs = millis();
}

unsigned long millisSinceLastSend() {
    return millis() - lastSendTimeMs;
}
#endif
