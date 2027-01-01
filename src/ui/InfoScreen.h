#pragma once

#include "app/persistence/UsageLogic.h"
#include "drivers/storage/ChipSpaceLogic.h"
#include <stdint.h>

enum class InfoPage : uint8_t { OnTime, Remote, ChipTemperature, ChipSpace };

static constexpr uint8_t INFO_PAGE_COUNT = 4;

inline InfoPage getNextInfoPage(InfoPage page) {
    return static_cast<InfoPage>((static_cast<uint8_t>(page) + 1) % INFO_PAGE_COUNT);
}

struct ChipInfo {
    int celsius;
    const char* mac;
    ChipSpace space;
};

class InfoScreen {
public:
    void show(InfoPage page, const Usage& usage, const ChipInfo& chip);
};

extern InfoScreen infoScreen;
