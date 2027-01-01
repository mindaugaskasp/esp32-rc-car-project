#include "WifiPingScreen.h"
#include "drivers/display/ScreenDriver.h"
#include <Arduino.h>
#include <stdio.h>
#include "ui/ScreenUtils.h"

WifiPingScreen wifiPingScreen;

// Every stat row is "label:value" pairs on one line, and an unmeasured value shows
// as dashes rather than a misleading zero.
static void drawRttRow(ScreenDriver& driver, int baseline, const char* leftLabel, int leftMs,
                       const char* rightLabel, int rightMs, bool measured) {
    char buffer[32];
    if (measured) {
        snprintf(buffer, sizeof(buffer), "%s:%4dms %s:%4dms", leftLabel, leftMs, rightLabel, rightMs);
    } else {
        snprintf(buffer, sizeof(buffer), "%s:  ---  %s:  ---", leftLabel, rightLabel);
    }
    driver.drawText(0, baseline, buffer);
}

static uint32_t computeLossPercentOf(const PingStats& stats) {
    if (stats.sent == 0 || stats.sent < stats.received) return 0;
    return (stats.sent - stats.received) * 100 / stats.sent;
}

void WifiPingScreen::show(const PingStats& stats) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    char buffer[32];
    driver->clear();
    drawScreenHeader(*driver, "WIFI PING");
    driver->setFont(ScreenFont::Small);

    snprintf(buffer, sizeof(buffer), "Sent:%-5lu Loss:%2lu%%",
             static_cast<unsigned long>(stats.sent),
             static_cast<unsigned long>(computeLossPercentOf(stats)));
    driver->drawText(0, 24, buffer);

    drawRttRow(*driver, 34, "RTT", stats.currentRtt, "Avg", stats.avgRttMs, stats.currentRtt >= 0);
    drawRttRow(*driver, 44, "Min", stats.minRtt, "Max", stats.maxRtt, stats.maxRtt >= 0);

    snprintf(buffer, sizeof(buffer), "Jitter:%3dms", stats.jitter);
    driver->drawText(0, 54, buffer);

    driver->drawHorizontalLine(0, 57, ScreenDriver::W);
    driver->setFont(ScreenFont::Tiny);
    driver->drawText(0, 63, "Rtap:reset  Rhold:exit");
    driver->queueFrame();
}
