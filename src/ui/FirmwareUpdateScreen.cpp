#include "FirmwareUpdateScreen.h"
#include "config/FirmwareUpdateConfig.h"
#include "config/LinkSecretsConfig.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

FirmwareUpdateScreen firmwareUpdateScreen;

static constexpr int FOOTER_RULE_Y = 52;
static constexpr int FOOTER_BASELINE = 61;
static constexpr int FIRST_LINE_BASELINE = 27;
static constexpr int LINE_HEIGHT = 10;
static constexpr int BODY_LINE_COUNT = 3;

static bool drawPage(const char* const bodyLines[BODY_LINE_COUNT], const char* footer) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return false;
    driver->clear();
    drawScreenHeader(*driver, "FIRMWARE UPDATE");
    driver->setFont(ScreenFont::Small);
    for (int line = 0; line < BODY_LINE_COUNT; line++) {
        driver->drawText(0, FIRST_LINE_BASELINE + line * LINE_HEIGHT, bodyLines[line]);
    }
    driver->drawHorizontalLine(0, FOOTER_RULE_Y, ScreenDriver::W);
    driver->setFont(ScreenFont::Tiny);
    driver->drawText(0, FOOTER_BASELINE, footer);
    return true;
}

static void drawPageAndSendNow(const char* const bodyLines[BODY_LINE_COUNT], const char* footer) {
    if (drawPage(bodyLines, footer)) getScreenDriver()->sendFrameNow();
}

void FirmwareUpdateScreen::showChoice(bool remoteSelected) {
    const char* const lines[BODY_LINE_COUNT] = {remoteSelected ? "  Car" : "> Car",
                                                remoteSelected ? "> Remote" : "  Remote",
                                                "Update the car first."};
    if (drawPage(lines, "Y:move R2x:start Rhold:back")) getScreenDriver()->queueFrame();
}

void FirmwareUpdateScreen::showCarRequested() {
    const char* const lines[BODY_LINE_COUNT] = {"WiFi: " FIRMWARE_UPDATE_CAR_ACCESS_POINT,
                                                "Pass: " FIRMWARE_UPDATE_ACCESS_POINT_PASSWORD,
                                                "Join, run make ota-rx"};
    if (drawPage(lines, "Rhold:back")) getScreenDriver()->queueFrame();
}

void FirmwareUpdateScreen::showCarUnanswered() {
    const char* const lines[BODY_LINE_COUNT] = {"Car did not answer.", "It is still in", "driving mode."};
    if (drawPage(lines, "Rhold:back")) getScreenDriver()->queueFrame();
}

void FirmwareUpdateScreen::showRemoteWaiting(bool computerJoined) {
    const char* const lines[BODY_LINE_COUNT] = {"WiFi: " FIRMWARE_UPDATE_REMOTE_ACCESS_POINT,
                                                "Pass: " FIRMWARE_UPDATE_ACCESS_POINT_PASSWORD,
                                                computerJoined ? "Joined! Run make ota-tx"
                                                               : "Join, run make ota-tx"};
    drawPageAndSendNow(lines, "Rhold:cancel and reboot");
}

void FirmwareUpdateScreen::showRemoteReceiving(uint8_t percentComplete) {
    char progressLine[24];
    snprintf(progressLine, sizeof(progressLine), "Receiving... %u%%", static_cast<unsigned>(percentComplete));
    const char* const lines[BODY_LINE_COUNT] = {progressLine, "Do not power off.", ""};
    drawPageAndSendNow(lines, "Restarts when done");
}

void FirmwareUpdateScreen::showRemoteFailed() {
    const char* const lines[BODY_LINE_COUNT] = {"Upload failed.", "Run make ota-tx again", "or reboot."};
    drawPageAndSendNow(lines, "Rhold:reboot");
}
