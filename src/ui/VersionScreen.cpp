#include "VersionScreen.h"
#include "config/CommandProtocolConfig.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <stdio.h>

VersionScreen versionScreen;

static constexpr int VALUE_COLUMN_X = 45;

static void drawCarVersion(ScreenDriver& driver, int y, CarVersionStatus carStatus, const FirmwareVersion& carVersion) {
    driver.text(0, y, "Car");
    if (carStatus == CarVersionStatus::NotHeard) {
        driver.text(VALUE_COLUMN_X, y, "not connected");
        return;
    }
    if (carStatus == CarVersionStatus::OtherProtocol) {
        driver.text(VALUE_COLUMN_X, y, "other protocol");
        return;
    }
    char versionText[FIRMWARE_VERSION_TEXT_SIZE];
    formatFirmwareVersion(carVersion, versionText, sizeof(versionText));
    driver.text(VALUE_COLUMN_X, y, versionText);
}

void VersionScreen::show(const FirmwareVersion& remoteVersion, CarVersionStatus carStatus,
                         const FirmwareVersion& carVersion) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    drawScreenHeader(*driver, "VERSION");
    driver->font(ScreenFont::Small);

    char text[FIRMWARE_VERSION_TEXT_SIZE];
    formatFirmwareVersion(remoteVersion, text, sizeof(text));
    driver->text(0, 26, "Remote");
    driver->text(VALUE_COLUMN_X, 26, text);
    drawCarVersion(*driver, 36, carStatus, carVersion);
    snprintf(text, sizeof(text), "%d", LINK_PROTOCOL_VERSION);
    driver->text(0, 46, "Protocol");
    driver->text(VALUE_COLUMN_X, 46, text);

    driver->hline(0, 52, ScreenDriver::W);
    driver->font(ScreenFont::Tiny);
    driver->text(0, 61, "Rhold:back");
    driver->queueFrame();
}
