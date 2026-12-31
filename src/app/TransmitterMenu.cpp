#include "TransmitterMenu.h"
#include "app/persistence/SettingsStore.h"
#include "comm/FirmwareVersion.h"
#include "comm/LinkModeController.h"
#include "comm/TelemetryLink.h"
#include "config/DebugConfig.h"
#include "ui/ModeSelectMenu.h"
#include <algorithm>
#include <iterator>
#include <stdio.h>

enum class MenuPage : uint8_t { Top, Motor, Radio, System };
enum class MenuValue : uint8_t { None, DriveMode, Pinion, CarBattery, RadioMode, LongRange, Version };

// Single source of truth for the menu: every row, the page it is on, and what opening
// it does — enter `mode`, or open `opensPage` when that is not the top page.
struct MenuEntry {
    const char* name;
    MenuPage page;
    TransmitterOperatingMode mode;
    MenuPage opensPage;
    MenuValue value;
    bool needsCar;
    bool debugOnly;
};
static constexpr TransmitterOperatingMode NO_MODE = TransmitterOperatingMode::ModeSelect;
static constexpr MenuEntry MENU[] = {
    {"Drive Mode", MenuPage::Top, TransmitterOperatingMode::DriveModeSelect, MenuPage::Top, MenuValue::DriveMode, false, false},
    {"Safety Stop", MenuPage::Top, TransmitterOperatingMode::Safety, MenuPage::Top, MenuValue::None, true, false},
    {"Calibration", MenuPage::Top, TransmitterOperatingMode::Calibration, MenuPage::Top, MenuValue::None, true, false},
    {"Motor", MenuPage::Top, NO_MODE, MenuPage::Motor, MenuValue::Pinion, false, false},
    {"Debug Info", MenuPage::Top, TransmitterOperatingMode::Debug, MenuPage::Top, MenuValue::None, true, true},
    {"Radio", MenuPage::Top, NO_MODE, MenuPage::Radio, MenuValue::RadioMode, true, false},
    {"System", MenuPage::Top, NO_MODE, MenuPage::System, MenuValue::Version, false, false},
    {"Throttle Feel", MenuPage::Motor, TransmitterOperatingMode::ThrottleFeel, MenuPage::Top, MenuValue::None, true, false},
    {"Gearing", MenuPage::Motor, TransmitterOperatingMode::Gearing, MenuPage::Top, MenuValue::Pinion, false, false},
    {"Car Battery", MenuPage::Motor, TransmitterOperatingMode::CarBattery, MenuPage::Top, MenuValue::CarBattery, false, false},
    {"Long Range", MenuPage::Radio, TransmitterOperatingMode::LinkMode, MenuPage::Top, MenuValue::LongRange, true, false},
    {"WiFi Ping", MenuPage::Radio, TransmitterOperatingMode::WifiPing, MenuPage::Top, MenuValue::None, true, false},
    {"Firmware Update", MenuPage::System, TransmitterOperatingMode::FirmwareUpdate, MenuPage::Top, MenuValue::None, false, false},
    {"Version", MenuPage::System, TransmitterOperatingMode::Version, MenuPage::Top, MenuValue::Version, false, false},
    {"Reset Settings", MenuPage::System, TransmitterOperatingMode::SettingsReset, MenuPage::Top, MenuValue::None, false, false},
    {"Reboot", MenuPage::System, TransmitterOperatingMode::Reboot, MenuPage::Top, MenuValue::None, false, false},
};
static constexpr int8_t MENU_COUNT = sizeof(MENU) / sizeof(MENU[0]);

// ModeSelectMenu retains a pointer to pageRows, so it must outlive the page —
// file-scope static satisfies that.
static const MenuEntry* pageEntries[MENU_COUNT];
static MenuRow pageRows[MENU_COUNT];
static int8_t pageRowCount = 0;
static MenuPage currentPage = MenuPage::Top;
static TransmitterOperatingMode chosenMode = TransmitterOperatingMode::Dashboard;
static char versionText[FIRMWARE_VERSION_TEXT_SIZE];
static char pinionText[8];
static char carBatteryText[8];

static const char* pageTitle(MenuPage page) {
    switch (page) {
        case MenuPage::Motor: return "MOTOR";
        case MenuPage::Radio: return "RADIO";
        case MenuPage::System: return "SYSTEM";
        case MenuPage::Top: break;
    }
    return "MENU";
}

static const char* currentValueText(MenuValue value) {
    const bool longRange = linkModeController.applied() == LinkPhyMode::LongRange;
    switch (value) {
        case MenuValue::DriveMode: return driveModeName(activeSettings().driveMode);
        case MenuValue::Pinion: return pinionText;
        case MenuValue::CarBattery: return carBatteryText;
        case MenuValue::RadioMode: return longRange ? "LONG RANGE" : "STANDARD";
        case MenuValue::LongRange: return longRange ? "ON" : "OFF";
        case MenuValue::Version: return versionText;
        case MenuValue::None: break;
    }
    return nullptr;
}

// Returns true when a row's value or availability changed, so the page needs redrawing.
static bool refreshPageRows() {
    const bool carLinked = telemetryLink.isCarLinked();
    bool anyRowChanged = false;
    for (int8_t row = 0; row < pageRowCount; row++) {
        const MenuEntry& entry = *pageEntries[row];
        const bool available = carLinked || !entry.needsCar;
        const char* value = available ? currentValueText(entry.value) : "no car";
        anyRowChanged = anyRowChanged || value != pageRows[row].value || available != pageRows[row].available;
        pageRows[row] = MenuRow{entry.name, value, available};
    }
    return anyRowChanged;
}

static void openPage(MenuPage page, const MenuEntry* cursorEntry) {
    formatFirmwareVersion(builtFirmwareVersion(), versionText, sizeof(versionText));
    snprintf(pinionText, sizeof(pinionText), "%dT", activeSettings().driveTrain.pinionTeeth);
    snprintf(carBatteryText, sizeof(carBatteryText), "%dS", activeSettings().driveTrain.batteryCellCount);
    currentPage = page;
    pageRowCount = 0;
    int8_t cursor = 0;
    for (const MenuEntry& entry : MENU) {
        if (entry.page != page || (entry.debugOnly && !DEBUG_MODE_ENABLED)) continue;
        if (&entry == cursorEntry) cursor = pageRowCount;
        pageEntries[pageRowCount] = &entry;
        pageRows[pageRowCount] = MenuRow{};
        pageRowCount++;
    }
    refreshPageRows();
    modeSelectMenu.openPage(pageTitle(page), pageRows, pageRowCount, cursor);
}

static const MenuEntry* entryOpeningPage(MenuPage page) {
    const MenuEntry* entry = std::find_if(std::begin(MENU), std::end(MENU), [page](const MenuEntry& candidate) {
        return candidate.opensPage == page;
    });
    return entry == std::end(MENU) ? nullptr : entry;
}

void openTransmitterMenu(TransmitterOperatingMode from) {
    for (const MenuEntry& entry : MENU) {
        if (entry.mode != from || entry.mode == NO_MODE) continue;
        openPage(entry.page, &entry);
        return;
    }
    openPage(MenuPage::Top, nullptr);
}

TransmitterMenuResult updateTransmitterMenu(int joystickY, NavigationGesture gesture) {
    if (refreshPageRows()) modeSelectMenu.show();
    const ModeSelectMenu::Result result = modeSelectMenu.update(joystickY, gesture);
    if (result == ModeSelectMenu::Result::Exit) {
        if (currentPage == MenuPage::Top) return TransmitterMenuResult::Closed;
        openPage(MenuPage::Top, entryOpeningPage(currentPage));
        return TransmitterMenuResult::StillOpen;
    }
    if (result != ModeSelectMenu::Result::Selected) return TransmitterMenuResult::StillOpen;

    const MenuEntry& entry = *pageEntries[modeSelectMenu.getCursor()];
    if (entry.opensPage != MenuPage::Top) {
        openPage(entry.opensPage, nullptr);
        return TransmitterMenuResult::StillOpen;
    }
    chosenMode = entry.mode;
    return TransmitterMenuResult::ModeChosen;
}

TransmitterOperatingMode chosenTransmitterMode() {
    return chosenMode;
}
