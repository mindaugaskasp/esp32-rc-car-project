#include "ConfigsMode.h"
#include "app/persistence/SettingsStore.h"
#include "ui/ConfigsScreen.h"
#include <Arduino.h>

ConfigsMode configsMode;

void ConfigsMode::begin() {
    _firstField = 0;
    _cursorState = MenuCursorState{};
    show();
}

void ConfigsMode::show() const {
    ConfigRow rows[CONFIG_ROW_COUNT];
    for (int8_t row = 0; row < CONFIG_ROW_COUNT; row++) {
        const uint8_t field = static_cast<uint8_t>(_firstField + row);
        rows[row].label = getSettingLabel(field);
        formatSettingValue(field, rows[row].value, sizeof(rows[row].value));
    }
    configsScreen.show(rows, _firstField + 1, getSettingCount());
}

void ConfigsMode::update(int joystickY, NavigationGesture gesture) {
    if (gesture == NavigationGesture::LongPress) requestExit();
    const MenuCursorStep step = detectMenuCursorStep(_cursorState, joystickY, millis());
    if (step == MenuCursorStep::None) return;
    const int8_t scrollPositions = static_cast<int8_t>(getSettingCount() - CONFIG_ROW_COUNT + 1);
    _firstField = applyMenuCursorStep(_firstField, step, scrollPositions);
    show();
}
