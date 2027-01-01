#include "Screen.h"
#include "comm/LinkQualityLogic.h"
#include "config/DebugConfig.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/BootScreen.h"
#include "ui/ScreenUtils.h"
#include "ui/SpeedometerView.h"
#include <Arduino.h>
#include <stdio.h>

Screen screen;

static constexpr int BATTERY_BASELINE = 10;
static constexpr int BATTERY_RULE_Y = 14;
static constexpr int BATTERY_TEXT_INSET = 2;
static constexpr int BATTERY_PART_COUNT = 3;
static constexpr int BATTERY_PART_GAP = 4;
static constexpr int LOW_BATTERY_BOX_Y = 1;
static constexpr int LOW_BATTERY_BOX_HEIGHT = 12;
static constexpr int STATE_LABEL_BASELINE = 27;
static constexpr int STATE_BASELINE = 45;

static constexpr int SIGNAL_BAR_WIDTH = 2;
static constexpr int SIGNAL_BAR_PITCH = 3;
static constexpr int SIGNAL_BAR_HEIGHTS[SIGNAL_BAR_COUNT] = {2, 3, 5, 6};
static constexpr int LINK_STAT_X = SIGNAL_BAR_COUNT * SIGNAL_BAR_PITCH + 3;

// In debug mode latency / loss / jitter / signal share the stat slot, cycling every
// DASHBOARD_STAT_DWELL_MS.
static constexpr int DEBUG_STAT_SLOT_COUNT = 4;

void Screen::begin() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->init();
    bootScreen.show("Starting up", 0);
}

void Screen::sendQueuedFrameIfDue() {
    ScreenDriver* driver = getScreenDriver();
    if (driver) driver->sendQueuedFrameIfDue();
}

struct ReadingPart {
    ScreenFont font;
    const char* text;
};

static int computeReadingWidth(ScreenDriver& driver, const ReadingPart* parts) {
    int width = -BATTERY_PART_GAP;
    for (int index = 0; index < BATTERY_PART_COUNT; index++) {
        driver.setFont(parts[index].font);
        width += driver.getTextWidth(parts[index].text) + BATTERY_PART_GAP;
    }
    return width;
}

// The voltage is the large part, with its name and charge beside it. A low reading
// stays readable and is boxed, so a glance always finds the number.
static void drawBatteryReading(ScreenDriver& driver, const ReadingPart* parts, bool alignRight, bool isLow) {
    const int width = computeReadingWidth(driver, parts);
    const int left = alignRight ? ScreenDriver::W - width - BATTERY_TEXT_INSET : BATTERY_TEXT_INSET;
    int x = left;
    for (int index = 0; index < BATTERY_PART_COUNT; index++) {
        driver.setFont(parts[index].font);
        driver.drawText(x, BATTERY_BASELINE, parts[index].text);
        x += driver.getTextWidth(parts[index].text) + BATTERY_PART_GAP;
    }
    if (isLow) driver.drawFrame(left - BATTERY_TEXT_INSET, LOW_BATTERY_BOX_Y, width + 2 * BATTERY_TEXT_INSET, LOW_BATTERY_BOX_HEIGHT);
}

static void drawCarBattery(ScreenDriver& driver, const DashboardData& dashboard) {
    char voltage[8] = "--.--V";
    char percent[8] = "";
    if (dashboard.hasCarBatteryReading) {
        snprintf(voltage, sizeof(voltage), "%.2fV", dashboard.carBatteryVoltage);
        snprintf(percent, sizeof(percent), "%d%%", dashboard.carBatteryPercent);
    }
    const BatteryToCharge toCharge = getBatteryToCharge(dashboard.state, dashboard.carBatteryLow, dashboard.remoteBatteryLow);
    const bool isLow = toCharge == BatteryToCharge::Car || toCharge == BatteryToCharge::Both;
    const ReadingPart parts[BATTERY_PART_COUNT] = {{ScreenFont::Tiny, "CAR"}, {ScreenFont::Small, voltage}, {ScreenFont::Tiny, percent}};
    drawBatteryReading(driver, parts, /*alignRight=*/false, isLow);
}

static void drawRemoteBattery(ScreenDriver& driver, const DashboardData& dashboard) {
    char voltage[8];
    char percent[8];
    snprintf(voltage, sizeof(voltage), "%.2fV", dashboard.remoteBatteryVoltage);
    snprintf(percent, sizeof(percent), "%d%%", dashboard.remoteBatteryPercent);
    const ReadingPart parts[BATTERY_PART_COUNT] = {{ScreenFont::Tiny, percent}, {ScreenFont::Small, voltage}, {ScreenFont::Tiny, "RMT"}};
    drawBatteryReading(driver, parts, /*alignRight=*/true, dashboard.remoteBatteryLow);
}

static void drawBatteryRow(ScreenDriver& driver, const DashboardData& dashboard) {
    drawCarBattery(driver, dashboard);
    drawRemoteBattery(driver, dashboard);
    driver.drawHorizontalLine(0, BATTERY_RULE_Y, ScreenDriver::W);
}

struct HomeStateText { const char* label; const char* state; };

static const char* getChargeReminder(BatteryToCharge toCharge) {
    switch (toCharge) {
        case BatteryToCharge::Car: return "CHARGE THE CAR";
        case BatteryToCharge::Remote: return "CHARGE THE REMOTE";
        case BatteryToCharge::Both: return "CHARGE CAR AND REMOTE";
        case BatteryToCharge::None: break;
    }
    return nullptr;
}

static HomeStateText buildHomeStateText(const DashboardData& dashboard) {
    switch (dashboard.state) {
        case HomeState::Searching: return {"SWITCH THE CAR ON", "SEARCHING"};
        case HomeState::Incompatible: return {"CAR IS NOT COMPATIBLE", "UPDATE"};
        case HomeState::NotArmed: return {"CENTRE THE THROTTLE", "NOT ARMED"};
        case HomeState::LinkLost: return {"MOTOR HELD NEUTRAL", "LINK LOST"};
        case HomeState::Ready: break;
    }
    return {"DRIVE MODE", dashboard.driveModeName};
}

static void drawCentred(ScreenDriver& driver, int baseline, const char* text) {
    driver.drawText((ScreenDriver::W - driver.getTextWidth(text)) / 2, baseline, text);
}

static void drawSignalBars(ScreenDriver& driver, int litBarCount) {
    for (int bar = 0; bar < SIGNAL_BAR_COUNT; bar++) {
        const int x = bar * SIGNAL_BAR_PITCH;
        if (bar < litBarCount) {
            driver.drawBox(x, SCREEN_FOOTER_BASELINE - SIGNAL_BAR_HEIGHTS[bar], SIGNAL_BAR_WIDTH, SIGNAL_BAR_HEIGHTS[bar]);
        } else {
            driver.drawHorizontalLine(x, SCREEN_FOOTER_BASELINE - 1, SIGNAL_BAR_WIDTH);
        }
    }
}

static void formatLinkStat(const DashboardData& dashboard, char* text, size_t textSize) {
    if (!isCarLinkedIn(dashboard.state)) {
        snprintf(text, textSize, "ch %u", static_cast<unsigned>(dashboard.wifiChannel));
        return;
    }
    const int slot = dashboard.debugMode
        ? static_cast<int>((millis() / DASHBOARD_STAT_DWELL_MS) % DEBUG_STAT_SLOT_COUNT)
        : 0;
    if (slot == 1 && dashboard.lossPercent >= 0) {
        snprintf(text, textSize, "L:%d%%", dashboard.lossPercent);
    } else if (slot == 2 && dashboard.jitterMs >= 0) {
        snprintf(text, textSize, "J:%dms", dashboard.jitterMs);
    } else if (slot == 3 && dashboard.carSignalStrengthDbm != 0) {
        snprintf(text, textSize, "%ddBm", dashboard.carSignalStrengthDbm);
    } else if (dashboard.latencyMs >= 0) {
        snprintf(text, textSize, "%dms", dashboard.latencyMs);
    } else {
        snprintf(text, textSize, "--");
    }
}

static void drawLinkFooter(ScreenDriver& driver, const DashboardData& dashboard) {
    char stat[16];
    formatLinkStat(dashboard, stat, sizeof(stat));
    drawScreenFooter(driver, nullptr, "Rtap:menu");
    drawSignalBars(driver, isCarLinkedIn(dashboard.state) ? getSignalBarCount(dashboard.carSignalStrengthDbm) : 0);
    driver.drawText(LINK_STAT_X, SCREEN_FOOTER_BASELINE, stat);
    const char* const middle = dashboard.state == HomeState::Ready ? "Ltap:mode" : dashboard.debugMode ? "DEBUG" : nullptr;
    if (middle) drawCentred(driver, SCREEN_FOOTER_BASELINE, middle);
}

void Screen::showDashboard(const DashboardData& dashboard) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    const HomeStateText text = buildHomeStateText(dashboard);
    const char* const reminder =
        getChargeReminder(getBatteryToCharge(dashboard.state, dashboard.carBatteryLow, dashboard.remoteBatteryLow));
    driver->clear();
    drawBatteryRow(*driver, dashboard);
    if (dashboard.state == HomeState::Ready && !reminder) {
        drawSpeedometer(*driver, dashboard.throttleLimitPercent, dashboard.driveModeName);
    } else {
        driver->setFont(ScreenFont::Small);
        drawCentred(*driver, STATE_LABEL_BASELINE, reminder ? reminder : text.label);
        driver->setFont(ScreenFont::Large);
        drawCentred(*driver, STATE_BASELINE, text.state);
    }
    drawLinkFooter(*driver, dashboard);
    driver->queueFrame();
}
