#include "FirmwareUpdateDriver.h"
#include "config/FirmwareUpdateConfig.h"
#include "config/LinkDiscoveryConfig.h"
#include "config/LinkSecretsConfig.h"
#include "drivers/debug/DebugLogger.h"
#include <ArduinoOTA.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

static constexpr unsigned int PERCENT_SCALE = 100;

static_assert(FIRMWARE_UPDATE_ACCESS_POINT_CHANNEL != LINK_DISCOVERY_CHANNEL,
              "an upload must not share a channel with the remote's search for the car");

static FirmwareUpdateState state = FirmwareUpdateState::WaitingForUpload;
static FirmwareUpdateProgressHandler progressHandler = nullptr;

static void onUploadProgress(unsigned int receivedBytes, unsigned int totalBytes) {
    if (!progressHandler || totalBytes == 0) return;
    progressHandler(static_cast<uint8_t>(static_cast<uint64_t>(receivedBytes) * PERCENT_SCALE / totalBytes));
}

void startFirmwareUpdateAccessPoint(const char* accessPointName,
                                    FirmwareUpdateProgressHandler onProgress) {
    progressHandler = onProgress;
    state = FirmwareUpdateState::WaitingForUpload;

    // The radio cannot serve the control link and an access point at once, and
    // signal-strength capture would hand every upload frame to its callback.
    esp_now_deinit();
    esp_wifi_set_promiscuous(false);
    WiFi.mode(WIFI_AP);
    // The control link leaves Long Range enabled on the radio, and an access point
    // that inherits it is not listed by phones or computers.
    esp_wifi_set_protocol(WIFI_IF_AP, WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N);
    if (!WiFi.softAP(accessPointName, FIRMWARE_UPDATE_ACCESS_POINT_PASSWORD, FIRMWARE_UPDATE_ACCESS_POINT_CHANNEL)) {
        debugLogger.logf("[UPDATE] Access point %s failed to start", accessPointName);
    }

    ArduinoOTA.setMdnsEnabled(false);
    ArduinoOTA.onStart([]() { state = FirmwareUpdateState::Receiving; });
    ArduinoOTA.onProgress(onUploadProgress);
    ArduinoOTA.onError([](ota_error_t error) {
        state = FirmwareUpdateState::Failed;
        debugLogger.logf("[UPDATE] Upload failed (error %d)", static_cast<int>(error));
    });
    ArduinoOTA.begin();
    debugLogger.logf("[UPDATE] Waiting for an upload on access point %s", accessPointName);
}

FirmwareUpdateState serviceFirmwareUpdate() {
    ArduinoOTA.handle();
    if (state != FirmwareUpdateState::WaitingForUpload) return state;
    return WiFi.softAPgetStationNum() > 0 ? FirmwareUpdateState::ComputerJoined
                                          : FirmwareUpdateState::WaitingForUpload;
}
