#pragma once

#include <stdint.h>

static constexpr int8_t CONFIG_ROW_COUNT = 5;

struct ConfigRow {
    const char* label;
    char value[14];
};

class ConfigsScreen {
public:
    // firstNumber: the place of the first row in the whole list, counted from 1.
    void show(const ConfigRow (&rows)[CONFIG_ROW_COUNT], int firstNumber, int listLength);
};

extern ConfigsScreen configsScreen;
