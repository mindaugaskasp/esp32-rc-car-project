#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "drivers/controls/DriveModeLogic.h"
#include "drivers/controls/InputConditioningLogic.h"

// How a stored setting reads on the Configs screen.
enum class SettingUnit : uint8_t { Raw, PerMille, Micros, Teeth, Cells, Seconds, OnOff, DriveModeName };

static constexpr int SETTING_PER_MILLE_PER_PERCENT = RESPONSE_FULL_SCALE / 100;

inline void formatSetting(SettingUnit unit, int value, char* text, size_t textSize) {
    switch (unit) {
        case SettingUnit::Raw: snprintf(text, textSize, "%d", value); break;
        case SettingUnit::PerMille: snprintf(text, textSize, "%d%%", value / SETTING_PER_MILLE_PER_PERCENT); break;
        case SettingUnit::Micros: snprintf(text, textSize, "%d us", value); break;
        case SettingUnit::Teeth: snprintf(text, textSize, "%dT", value); break;
        case SettingUnit::Cells: snprintf(text, textSize, "%dS", value); break;
        case SettingUnit::Seconds: snprintf(text, textSize, "%d s", value); break;
        case SettingUnit::OnOff: snprintf(text, textSize, "%s", value != 0 ? "on" : "off"); break;
        case SettingUnit::DriveModeName: snprintf(text, textSize, "%s", getDriveModeName(static_cast<DriveMode>(value))); break;
    }
}
