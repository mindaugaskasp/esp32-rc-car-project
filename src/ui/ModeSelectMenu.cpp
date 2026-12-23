#include "ModeSelectMenu.h"
#include "drivers/display/ScreenDriver.h"
#include "config/ControlConfig.h"
#include <Arduino.h>
#include <stdio.h>
#include "ui/ScreenUtils.h"

ModeSelectMenu modeSelectMenu;

void ModeSelectMenu::setEntries(const char* const* names, int8_t count) {
    _names = names;
    _count = count;
}

void ModeSelectMenu::show() {
    ScreenDriver* driver = getScreenDriver();
    if (!driver || !_names) return;
    const char* above = (_cursor > 0) ? _names[_cursor - 1] : nullptr;
    const char* below = (_cursor < _count - 1) ? _names[_cursor + 1] : nullptr;
    char selected[32];
    snprintf(selected, sizeof(selected), "> %s", _names[_cursor]);
    driver->clear();
    drawScreenHeader(*driver, "SELECT MODE");
    driver->font(ScreenFont::Small);
    if (above) driver->scrollText(26, above);
    driver->scrollText(37, selected);
    if (below) driver->scrollText(48, below);
    driver->hline(0, 52, ScreenDriver::W);
    driver->font(ScreenFont::Tiny);
    driver->text(0, 60, "Y:nav Rtap:select Rhold:exit");
    driver->queueFrame();
}

ModeSelectMenu::Result ModeSelectMenu::update(int joystickY, NavigationGesture gesture) {
    const MenuCursorStep step = detectMenuCursorStep(_cursorState, joystickY, millis());
    if (step != MenuCursorStep::None) {
        _cursor = applyMenuCursorStep(_cursor, step, _count);
        show();
    }

    // No joystick send here — menu navigation takes over Y-axis input while menu is open.
    if (gesture == NavigationGesture::Tap) return Result::Selected;
    if (gesture == NavigationGesture::LongPress) return Result::Exit;
    return Result::None;
}
