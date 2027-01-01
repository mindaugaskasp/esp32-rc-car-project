#include <string.h>
#include <unity.h>
#include "app/persistence/SettingsSchema.h"

void setUp() {}
void tearDown() {}

static const size_t NVS_KEY_LENGTH = 15;
static const size_t PANEL_CHARACTERS = 32; // of the smallest font, 4 px each on 128 px

static void assertReadsAs(const char* expected, SettingUnit unit, int value) {
    char text[20];
    formatSetting(unit, value, text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING(expected, text);
}

void test_values_carry_their_unit() {
    assertReadsAs("1930", SettingUnit::Raw, 1930);
    assertReadsAs("-30%", SettingUnit::PerMille, -300);
    assertReadsAs("-25 us", SettingUnit::Micros, -25);
    assertReadsAs("24T", SettingUnit::Teeth, 24);
    assertReadsAs("3S", SettingUnit::Cells, 3);
    assertReadsAs("120 s", SettingUnit::Seconds, 120);
    assertReadsAs("on", SettingUnit::OnOff, 1);
    assertReadsAs("Full Power", SettingUnit::DriveModeName, getIndexOfDriveMode(DriveMode::FullPower));
}

void test_every_setting_fits_one_line_with_a_gap() {
    const RuntimeSettings settings = buildDefaultRuntimeSettings();
    for (uint8_t index = 0; index < getSettingsFieldCount(); index++) {
        char value[20];
        formatSetting(SETTINGS_SCHEMA[index].unit, SETTINGS_SCHEMA[index].read(settings), value, sizeof(value));
        TEST_ASSERT_LESS_THAN(PANEL_CHARACTERS, strlen(SETTINGS_SCHEMA[index].label) + strlen(value));
    }
}

void test_every_key_fits_the_storage_and_is_used_once() {
    for (uint8_t index = 0; index < getSettingsFieldCount(); index++) {
        TEST_ASSERT_LESS_OR_EQUAL(NVS_KEY_LENGTH, strlen(SETTINGS_SCHEMA[index].key));
        for (uint8_t other = 0; other < index; other++) {
            TEST_ASSERT_NOT_EQUAL(0, strcmp(SETTINGS_SCHEMA[index].key, SETTINGS_SCHEMA[other].key));
            TEST_ASSERT_NOT_EQUAL(0, strcmp(SETTINGS_SCHEMA[index].label, SETTINGS_SCHEMA[other].label));
        }
    }
}

void test_what_is_written_is_read_back() {
    for (uint8_t index = 0; index < getSettingsFieldCount(); index++) {
        RuntimeSettings settings = buildDefaultRuntimeSettings();
        SETTINGS_SCHEMA[index].write(settings, 1);
        TEST_ASSERT_EQUAL_INT(1, SETTINGS_SCHEMA[index].read(settings));
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_values_carry_their_unit);
    RUN_TEST(test_every_setting_fits_one_line_with_a_gap);
    RUN_TEST(test_every_key_fits_the_storage_and_is_used_once);
    RUN_TEST(test_what_is_written_is_read_back);
    return UNITY_END();
}
