#include "InfoScreen.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include "ui/TimeTextLogic.h"

InfoScreen infoScreen;

static constexpr int FIRST_ROW_BASELINE = 22;
static constexpr int ROW_PITCH = 8;
static constexpr size_t VALUE_CAPACITY = 20;
static constexpr char DEGREE_SIGN = '\xB0'; // in the fonts' Latin-1 encoding

static void drawRow(ScreenDriver& driver, int row, const char* label, const char* value) {
    const int baseline = FIRST_ROW_BASELINE + row * ROW_PITCH;
    driver.drawText(0, baseline, label);
    drawTextRightAligned(driver, baseline, value);
}

static void drawOnTimes(ScreenDriver& driver, const Usage& usage) {
    driver.setFont(ScreenFont::Small);
    for (int row = 0; row < USAGE_KEPT_COUNT; row++) {
        char value[VALUE_CAPACITY] = "-";
        const bool isRunning = row == 0;
        if (isRunning || usage.sessions[row].minutes > 0) formatMinutes(usage.sessions[row].minutes, value, sizeof(value));
        char label[SESSIONS_AGO_TEXT_SIZE];
        formatSessionsAgo(row, label, sizeof(label));
        drawRow(driver, row, label, value);
    }
}

static void drawRemote(ScreenDriver& driver, const Usage& usage, const ChipInfo& chip) {
    char value[VALUE_CAPACITY];
    driver.setFont(ScreenFont::Small);
    formatMinutes(usage.drivenSeconds / USAGE_SECONDS_PER_MINUTE, value, sizeof(value));
    drawRow(driver, 0, "Driven", value);
    snprintf(value, sizeof(value), "%d %cC", chip.celsius, DEGREE_SIGN);
    drawRow(driver, 1, "Chip now", value);
    snprintf(value, sizeof(value), "%d %cC", usage.sessions[0].medianChipCelsius, DEGREE_SIGN);
    drawRow(driver, 2, "Chip, median", usage.sessions[0].medianChipCelsius == 0 ? "-" : value);
    drawRow(driver, 4, "MAC", chip.mac);
}

static void drawSpaceRow(ScreenDriver& driver, int row, const char* label, const Space& space) {
    char value[VALUE_CAPACITY];
    formatSpace(space, value, sizeof(value));
    drawRow(driver, row, label, value);
}

static void drawChipSpace(ScreenDriver& driver, const ChipSpace& space) {
    driver.setFont(ScreenFont::Small);
    drawSpaceRow(driver, 0, "Firmware", space.firmware);
    drawSpaceRow(driver, 1, "Settings, logs", space.records);
    drawSpaceRow(driver, 2, "Memory", space.memory);
}

static constexpr int COLUMN_WIDTH = ScreenDriver::W / USAGE_KEPT_COUNT;
static constexpr int BAR_WIDTH = 13;
static constexpr int BARS_BOTTOM = 47;
static constexpr int BARS_HEIGHT = 25;
static constexpr int BAR_LABEL_BASELINE = 54;
static constexpr int VALUE_GAP = 2;
// A fixed scale, so bars compare from one look to the next.
static constexpr int SCALE_LOWEST_CELSIUS = 20;
static constexpr int SCALE_HIGHEST_CELSIUS = 80;

static int computeBarHeight(int celsius) {
    if (celsius <= SCALE_LOWEST_CELSIUS) return 1;
    if (celsius > SCALE_HIGHEST_CELSIUS) celsius = SCALE_HIGHEST_CELSIUS;
    return (celsius - SCALE_LOWEST_CELSIUS) * BARS_HEIGHT / (SCALE_HIGHEST_CELSIUS - SCALE_LOWEST_CELSIUS);
}

static void drawCentredIn(ScreenDriver& driver, int column, int baseline, const char* text) {
    driver.drawText(column * COLUMN_WIDTH + (COLUMN_WIDTH - driver.getTextWidth(text)) / 2, baseline, text);
}

// One bar for each session, the oldest on the left.
static void drawChipTemperatures(ScreenDriver& driver, const Usage& usage) {
    driver.setFont(ScreenFont::Tiny);
    driver.drawHorizontalLine(0, BARS_BOTTOM, ScreenDriver::W);
    for (int column = 0; column < USAGE_KEPT_COUNT; column++) {
        const int sessionsAgo = USAGE_KEPT_COUNT - 1 - column;
        const int celsius = usage.sessions[sessionsAgo].medianChipCelsius;
        char text[8];
        snprintf(text, sizeof(text), "%d ago", sessionsAgo);
        drawCentredIn(driver, column, BAR_LABEL_BASELINE, sessionsAgo == 0 ? "now" : text);
        if (celsius == 0) continue;
        const int top = BARS_BOTTOM - computeBarHeight(celsius);
        driver.drawBox(column * COLUMN_WIDTH + (COLUMN_WIDTH - BAR_WIDTH) / 2, top, BAR_WIDTH, BARS_BOTTOM - top);
        snprintf(text, sizeof(text), "%d%c", celsius, DEGREE_SIGN);
        drawCentredIn(driver, column, top - VALUE_GAP, text);
    }
}

void InfoScreen::show(InfoPage page, const Usage& usage, const ChipInfo& chip) {
    static constexpr const char* TITLES[INFO_PAGE_COUNT] = {"ON TIME", "REMOTE", "CHIP BY SESSION", "FREE SPACE"};
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;

    char pageTag[8];
    const uint8_t pageIndex = static_cast<uint8_t>(page);
    snprintf(pageTag, sizeof(pageTag), "%d/%d", pageIndex + 1, INFO_PAGE_COUNT);
    driver->clear();
    drawScreenHeader(*driver, TITLES[pageIndex]);
    drawScreenHeaderCorner(*driver, pageTag);
    switch (page) {
        case InfoPage::OnTime: drawOnTimes(*driver, usage); break;
        case InfoPage::Remote: drawRemote(*driver, usage, chip); break;
        case InfoPage::ChipTemperature: drawChipTemperatures(*driver, usage); break;
        case InfoPage::ChipSpace: drawChipSpace(*driver, chip.space); break;
    }
    drawScreenFooter(*driver, "Rtap:page R<:back", nullptr);
    driver->queueFrame();
}
