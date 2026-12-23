#include "WifiScanScreen.h"
#include "drivers/display/ScreenDriver.h"
#include <Arduino.h>
#include <stdio.h>
#include "ui/ScreenUtils.h"

WifiScanScreen wifiScanScreen;

static constexpr char SPINNER_CHARS[] = { '|', '/', '-', '\\' };
static constexpr uint8_t SPINNER_COUNT = sizeof(SPINNER_CHARS);

void WifiScanScreen::showScanning() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    char buffer[32];
    driver->clear();

    drawScreenHeader(*driver, "WIFI ANALYSIS");

    driver->font(ScreenFont::Small);
    driver->text(0, 28, "Scanning 2.4GHz...");
    snprintf(buffer, sizeof(buffer), "  [%c] Please wait", SPINNER_CHARS[_spinnerFrame % SPINNER_COUNT]);
    driver->text(0, 40, buffer);
    _spinnerFrame++;

    driver->hline(0, 55, ScreenDriver::W);
    driver->font(ScreenFont::Tiny);
    driver->text(0, 63, "Checking all channels");

    driver->sendFrameNow();
}

// Live spinner: showResult() is called every ~200ms across the broadcast window, so
// advancing the frame here gives a visibly turning indicator while the car is being
// synced. The scan phase is a single blocking call and cannot animate.
void WifiScanScreen::drawSyncRow(ScreenDriver& driver, const ChannelScanResult& result,
                                 bool broadcasting) {
    char buffer[32];
    if (broadcasting) {
        snprintf(buffer, sizeof(buffer), ">Syncing car ch %d [%c]",
                 result.bestChannel, SPINNER_CHARS[_spinnerFrame % SPINNER_COUNT]);
        _spinnerFrame++;
    } else {
        snprintf(buffer, sizeof(buffer), "Ch load:  %d APs", result.channelApCount);
    }
    driver.text(0, 54, buffer);
}

static void drawScanFooter(ScreenDriver& driver, int countdownSecs, bool broadcasting) {
    char buffer[32];
    driver.hline(0, 57, ScreenDriver::W);
    driver.font(ScreenFont::Tiny);
    // Any press of the navigation button skips the wait — a level read, not a
    // gesture, so it is not one of the Rtap/Rhold vocabulary.
    if (broadcasting) {
        snprintf(buffer, sizeof(buffer), "%ds broadcasting Rpress:skip", countdownSecs);
    } else {
        snprintf(buffer, sizeof(buffer), "%ds  Rpress:skip", countdownSecs);
    }
    driver.text(0, 63, buffer);
}

void WifiScanScreen::showResult(const ChannelScanResult& result, int countdownSecs,
                                bool broadcasting) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    char buffer[32];
    driver->clear();
    drawScreenHeader(*driver, "WIFI ANALYSIS");
    driver->font(ScreenFont::Small);

    snprintf(buffer, sizeof(buffer), "Channel:  %d", result.bestChannel);
    driver->text(0, 24, buffer);
    snprintf(buffer, sizeof(buffer), "Quality:  %s", result.qualityLabel);
    driver->text(0, 34, buffer);
    snprintf(buffer, sizeof(buffer), "APs seen: %d total", result.totalApCount);
    driver->text(0, 44, buffer);

    drawSyncRow(*driver, result, broadcasting);
    drawScanFooter(*driver, countdownSecs, broadcasting);
    driver->sendFrameNow();
}
