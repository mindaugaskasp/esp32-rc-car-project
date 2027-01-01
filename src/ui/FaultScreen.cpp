#include "FaultScreen.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include "ui/TimeTextLogic.h"
#include <stdio.h>

FaultScreen faultScreen;

static constexpr int FIRST_ROW_BASELINE = 22;
static constexpr int ROW_PITCH = 8;

// The small font fits 32 characters on a line. A label stays within 14, so that the list
// has room for "12 sessions ago" next to it.
struct FaultText {
    const char* label;
    const char* meaning;
    const char* advice;
};

static FaultText getTextOf(Fault fault) {
    switch (fault) {
        case Fault::RemoteRestarted: return {"Remote restart", "It restarted by itself.", "On BROWNOUT, charge it."};
        case Fault::CarRestarted: return {"Car restart", "It restarted by itself.", "On BROWNOUT, check its power."};
        case Fault::LinkLost: return {"Link lost", "The motor was held at neutral.", "Check range and antennas."};
        case Fault::CarLostPower: return {"Car lost power", "Its power was gone for a moment.", "Check battery plug and switch."};
        case Fault::CarSignalGap: return {"Car signal gap", "The motor cut out for a moment.", "Check range and antennas."};
        case Fault::BadChannel: return {"Bad channel", "Many commands got lost.", "Switch both off and on."};
        case Fault::NotCompatible: return {"Not compatible", "Remote and car do not match.", "Update the older one."};
        case Fault::None: break;
    }
    return {"", "", ""};
}

const char* getFaultLabel(Fault fault) {
    return getTextOf(fault).label;
}

// Empty for a fault that has nothing to add.
static void formatDetail(const FaultRecord& record, char* text, size_t textSize) {
    switch (record.fault) {
        case Fault::RemoteRestarted:
        case Fault::CarRestarted: snprintf(text, textSize, "Reason: %s", getResetReasonName(record.detail)); break;
        case Fault::LinkLost: snprintf(text, textSize, "No signal for %d s", record.detail); break;
        case Fault::BadChannel: snprintf(text, textSize, "%d%% did not arrive", record.detail); break;
        default: text[0] = '\0'; break;
    }
}

static void drawTextRow(ScreenDriver& driver, int row, const char* text) {
    driver.drawText(0, FIRST_ROW_BASELINE + row * ROW_PITCH, text);
}

static void drawOccurrence(ScreenDriver& driver, const FaultRecord& record, int sessionsAgo) {
    char session[SESSIONS_AGO_TEXT_SIZE];
    char line[48];
    formatSessionsAgo(sessionsAgo, session, sizeof(session));
    snprintf(line, sizeof(line), "%s, after %d min", session, record.minutesAfterStart);
    drawTextRow(driver, 0, line);
    int row = 1;
    formatDetail(record, line, sizeof(line));
    if (line[0] != '\0') drawTextRow(driver, row++, line);
    if (record.times == 1) return;
    snprintf(line, sizeof(line), "Seen %d times", record.times);
    drawTextRow(driver, row, line);
}

void FaultScreen::showEmpty() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    driver->clear();
    drawScreenHeader(*driver, "FAULTS");
    driver->setFont(ScreenFont::Small);
    driver->drawText(0, 32, "No faults logged.");
    drawScreenFooter(*driver, "R<:back", nullptr);
    driver->queueFrame();
}

void FaultScreen::showDetail(const FaultRecord& record, int sessionsAgo) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    const FaultText text = getTextOf(record.fault);
    driver->clear();
    drawScreenHeader(*driver, text.label);
    driver->setFont(ScreenFont::Small);
    drawOccurrence(*driver, record, sessionsAgo);
    drawTextRow(*driver, 3, text.meaning);
    drawTextRow(*driver, 4, text.advice);
    drawScreenFooter(*driver, "R2x:clear all R<:back", nullptr);
    driver->queueFrame();
}
