#pragma once
#include <stdint.h>
#include "drivers/controls/MenuCursorLogic.h"
#include "drivers/controls/NavigationGestureLogic.h"

// One row of a menu page. value is drawn right-aligned and may be null; a row that
// is not available cannot be selected, and its value should say why.
struct MenuRow {
    const char* name;
    const char* value;
    bool available;
};

// A titled, scrollable list of rows: the mode menu and its sub-menus. Deliberately
// knows nothing about the modes — it reports selection and exit, and the caller owns
// what a row means.
class ModeSelectMenu {
public:
    // Shows a page with the cursor on the given row. rows must outlive the page — pass
    // a static table owned by the caller. The caller may change a row's value or
    // availability at any time and call show() to redraw.
    void openPage(const char* title, const MenuRow* rows, int8_t rowCount, int8_t cursor);

    void show();

    enum class Result : uint8_t { None, Selected, Exit };
    // joystickY moves the cursor; a right swipe selects an available row, a left swipe
    // or a long press exits.
    Result update(int joystickY, NavigationGesture gesture);

    int8_t getCursor() const { return _cursor; }

private:
    void drawRow(int8_t row, int baseline) const;

    const char* _title = nullptr;
    const MenuRow* _rows = nullptr;
    int8_t _rowCount = 0;
    int8_t _cursor = 0;
    MenuCursorState _cursorState{};
};

extern ModeSelectMenu modeSelectMenu;
