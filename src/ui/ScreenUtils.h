#pragma once

#include "drivers/display/ScreenDriver.h"
#include <stdint.h>

// Shared rendering helpers for the transmitter's screens.
// The drawCalibration* functions clear the buffer, draw, and queue the frame.

// Standard screen header: title in Medium font over a full-width rule. Does NOT
// clear or queue the frame, and leaves the font at Medium — call inside an existing
// clear/queueFrame pair and set the body font afterwards.
void drawScreenHeader(ScreenDriver& driver, const char* title);

// Tiny text right-aligned on the header's title line. Call after drawScreenHeader();
// leaves the font at Tiny.
void drawScreenHeaderCorner(ScreenDriver& driver, const char* text);

// Standard footer: a full-width rule over one Tiny line, left and right aligned.
// Either text may be null. Leaves the font at Tiny.
constexpr int SCREEN_FOOTER_RULE_Y = 56;
constexpr int SCREEN_FOOTER_BASELINE = 63;
void drawScreenFooter(ScreenDriver& driver, const char* leftText, const char* rightText);
void drawTextRightAligned(ScreenDriver& driver, int baseline, const char* text);

// barValue fills the bar on the ADC scale (0..ADC_MAX_RAW); negative draws no bar.
// An instruction containing '\n' is drawn as two lines.
void drawCalibrationStep(ScreenDriver& driver, const char* title, uint8_t step,
                   uint8_t totalSteps, const char* instruction, int barValue);

void drawCalibrationResult(ScreenDriver& driver, const char* title,
                     const char* line1, const char* line2, const char* line3);

// Footer of every list whose rows open something.
static constexpr char MENU_FOOTER_HINT[] = "Y:move R>:open R<:back";

// Calibration menu with live RAM/Flash stats in the header and nav hint footer.
void drawCalibrationMenu(ScreenDriver& driver, const char* above,
                   const char* selected, const char* below);

// Draws a one-line "RAM:XX%  FSH:XX%  YYkB" footer at baseline y using Tiny font.
// Does NOT clear or queue the frame — call inside an existing clear/queueFrame pair.
void drawSysInfoFooter(ScreenDriver& driver, int y);
