#include "ModeSelectMenu.h"
#include "drivers/display/ScreenDriver.h"
#include "ui/ScreenUtils.h"
#include <Arduino.h>
#include <stdio.h>

ModeSelectMenu modeSelectMenu;

static constexpr int ROW_FIRST_BASELINE = 23;
static constexpr int ROW_HEIGHT = 8;
static constexpr int8_t VISIBLE_ROW_COUNT = 5;

void ModeSelectMenu::openPage(const char* title, const MenuRow* rows, int8_t rowCount, int8_t cursor) {
    _title = title;
    _rows = rows;
    _rowCount = rowCount;
    _cursor = cursor;
    _cursorState = MenuCursorState{};
    show();
}

void ModeSelectMenu::drawRow(int8_t row, int baseline) const {
    ScreenDriver* driver = getScreenDriver();
    char label[28];
    snprintf(label, sizeof(label), row == _cursor ? "> %s" : "  %s", _rows[row].name);
    driver->text(0, baseline, label);
    if (_rows[row].value) drawTextRightAligned(*driver, baseline, _rows[row].value);
}

void ModeSelectMenu::show() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver || !_rows || _rowCount == 0) return;
    char position[8];
    snprintf(position, sizeof(position), "%d/%d", _cursor + 1, _rowCount);

    driver->clear();
    drawScreenHeader(*driver, _title);
    drawScreenHeaderCorner(*driver, position);
    driver->font(ScreenFont::Small);
    const int8_t firstRow = firstVisibleMenuRow(_cursor, _rowCount, VISIBLE_ROW_COUNT);
    for (int8_t line = 0; line < VISIBLE_ROW_COUNT && firstRow + line < _rowCount; line++) {
        drawRow(static_cast<int8_t>(firstRow + line), ROW_FIRST_BASELINE + line * ROW_HEIGHT);
    }
    drawScreenFooter(*driver, _rows[_cursor].available ? "Y:move Rtap:open Rhold:back" : "Not available   Rhold:back",
                     nullptr);
    driver->queueFrame();
}

ModeSelectMenu::Result ModeSelectMenu::update(int joystickY, NavigationGesture gesture) {
    if (!_rows || _rowCount == 0) return Result::Exit;
    const MenuCursorStep step = detectMenuCursorStep(_cursorState, joystickY, millis());
    if (step != MenuCursorStep::None) {
        _cursor = applyMenuCursorStep(_cursor, step, _rowCount);
        show();
    }

    // No joystick send here — menu navigation takes over Y-axis input while menu is open.
    if (gesture == NavigationGesture::Tap && _rows[_cursor].available) return Result::Selected;
    if (gesture == NavigationGesture::LongPress) return Result::Exit;
    return Result::None;
}
