#include "ScreenUtils.h"
#include "config/JoystickConfig.h"
#include "drivers/storage/ChipSpaceDriver.h"
#include <Arduino.h>
#include <stdio.h>
#include <string.h>

// Baselines shared by every screen header so the title and its underline stay
// locked together; changing one here moves all screens at once.
static constexpr int SCREEN_HEADER_TITLE_BASELINE = 10;
static constexpr int SCREEN_HEADER_RULE_Y = 13;

void drawScreenHeader(ScreenDriver& driver, const char* title) {
    driver.setFont(ScreenFont::Medium);
    driver.drawText(0, SCREEN_HEADER_TITLE_BASELINE, title);
    driver.drawHorizontalLine(0, SCREEN_HEADER_RULE_Y, ScreenDriver::W);
}

static constexpr int SCREEN_HEADER_CORNER_BASELINE = 9;

void drawTextRightAligned(ScreenDriver& driver, int baseline, const char* text) {
    driver.drawText(ScreenDriver::W - driver.getTextWidth(text), baseline, text);
}

void drawScreenHeaderCorner(ScreenDriver& driver, const char* text) {
    driver.setFont(ScreenFont::Tiny);
    drawTextRightAligned(driver, SCREEN_HEADER_CORNER_BASELINE, text);
}

void drawScreenFooter(ScreenDriver& driver, const char* leftText, const char* rightText) {
    driver.drawHorizontalLine(0, SCREEN_FOOTER_RULE_Y, ScreenDriver::W);
    driver.setFont(ScreenFont::Tiny);
    if (leftText) driver.drawText(0, SCREEN_FOOTER_BASELINE, leftText);
    if (rightText) drawTextRightAligned(driver, SCREEN_FOOTER_BASELINE, rightText);
}

static constexpr int CALIBRATION_TITLE_BASELINE = 7;
static constexpr int CALIBRATION_STEP_BASELINE = 20;
static constexpr int CALIBRATION_INSTRUCTION_BASELINE = 32;
static constexpr int CALIBRATION_SECOND_LINE_BASELINE = 41;
static constexpr int CALIBRATION_RAW_VALUE_BASELINE = 44;
static constexpr int CALIBRATION_BAR_Y = 55;
static constexpr int CALIBRATION_BAR_HEIGHT = 8;
static constexpr int CALIBRATION_BAR_BORDER = 1;
static constexpr int CALIBRATION_LINE_CAPACITY = 32;

static void drawCalibrationBar(ScreenDriver& driver, int barValue) {
    if (barValue < 0) return;
    const long boundedValue = barValue > ADC_MAX_RAW ? ADC_MAX_RAW : barValue;
    const int innerWidth = ScreenDriver::W - 2 * CALIBRATION_BAR_BORDER;
    const int fillWidth = static_cast<int>(boundedValue * innerWidth / ADC_MAX_RAW);
    driver.drawFrame(0, CALIBRATION_BAR_Y, ScreenDriver::W, CALIBRATION_BAR_HEIGHT);
    if (fillWidth <= 0) return;
    driver.drawBox(CALIBRATION_BAR_BORDER, CALIBRATION_BAR_Y + CALIBRATION_BAR_BORDER, fillWidth,
                   CALIBRATION_BAR_HEIGHT - 2 * CALIBRATION_BAR_BORDER);
}

static void drawTwoLineInstruction(ScreenDriver& driver, const char* instruction,
                                   const char* lineBreak) {
    char firstLine[CALIBRATION_LINE_CAPACITY];
    size_t firstLineLength = static_cast<size_t>(lineBreak - instruction);
    if (firstLineLength >= sizeof(firstLine)) firstLineLength = sizeof(firstLine) - 1;
    memcpy(firstLine, instruction, firstLineLength);
    firstLine[firstLineLength] = '\0';
    driver.drawScrollingText(CALIBRATION_INSTRUCTION_BASELINE, firstLine);
    driver.drawScrollingText(CALIBRATION_SECOND_LINE_BASELINE, lineBreak + 1);
}

// A one-line instruction leaves room to print the bar's value under it.
static void drawInstructionWithRawValue(ScreenDriver& driver, const char* instruction,
                                        int barValue) {
    driver.drawScrollingText(CALIBRATION_INSTRUCTION_BASELINE, instruction);
    if (barValue < 0) return;
    char rawBuffer[16];
    snprintf(rawBuffer, sizeof(rawBuffer), "Raw: %d", barValue);
    driver.drawScrollingText(CALIBRATION_RAW_VALUE_BASELINE, rawBuffer);
}

void drawCalibrationStep(ScreenDriver& driver, const char* title, uint8_t step,
                         uint8_t totalSteps, const char* instruction, int barValue) {
    if (!driver.isReadyForFrame()) return;
    driver.clear();

    driver.setFont(ScreenFont::Small);
    driver.drawText(0, CALIBRATION_TITLE_BASELINE, title);

    char stepBuffer[14];
    snprintf(stepBuffer, sizeof(stepBuffer), "Step %d of %d", step, totalSteps);
    driver.setFont(ScreenFont::Medium);
    driver.drawText(0, CALIBRATION_STEP_BASELINE, stepBuffer);

    driver.setFont(ScreenFont::Small);
    const char* lineBreak = strchr(instruction, '\n');
    if (lineBreak) {
        drawTwoLineInstruction(driver, instruction, lineBreak);
    } else {
        drawInstructionWithRawValue(driver, instruction, barValue);
    }
    drawCalibrationBar(driver, barValue);

    driver.queueFrame();
}

void drawCalibrationResult(ScreenDriver& driver, const char* title,
                           const char* line1, const char* line2, const char* line3) {
    if (!driver.isReadyForFrame()) return;
    driver.clear();

    driver.setFont(ScreenFont::Medium);
    driver.drawText(0, 12, title);

    driver.setFont(ScreenFont::Small);
    if (line1) driver.drawScrollingText(27, line1);
    if (line2) driver.drawScrollingText(38, line2);
    if (line3) driver.drawScrollingText(50, line3);

    driver.queueFrame();
}

void drawSysInfoFooter(ScreenDriver& driver, int y) {
    const ChipSpace space = readChipSpace();
    char buffer[26];
    snprintf(buffer, sizeof(buffer), "RAM:%d%%  FSH:%d%%  %lukB",
             computeUsedPercent(space.memory), computeUsedPercent(space.firmware),
             static_cast<unsigned long>(space.memory.freeBytes / BYTES_PER_KILOBYTE));
    driver.setFont(ScreenFont::Tiny);
    driver.drawText(0, y, buffer);
}
