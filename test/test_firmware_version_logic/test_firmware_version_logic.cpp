#include <unity.h>
#include "comm/FirmwareVersionLogic.h"

void setUp() {}
void tearDown() {}

void test_a_release_is_shown_as_its_tag() {
    char text[FIRMWARE_VERSION_TEXT_SIZE];
    formatFirmwareVersion(FirmwareVersion{1, 2, 0, 0}, text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING("v1.2.0", text);
}

void test_a_build_past_a_release_shows_how_far_past() {
    char text[FIRMWARE_VERSION_TEXT_SIZE];
    formatFirmwareVersion(FirmwareVersion{1, 2, 0, 3}, text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING("v1.2.0+3", text);
}

void test_the_longest_version_fits_the_text_buffer() {
    char text[FIRMWARE_VERSION_TEXT_SIZE];
    formatFirmwareVersion(FirmwareVersion{255, 255, 255, 255}, text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING("v255.255.255+255", text);
}

void test_only_an_unchanged_tagged_build_is_a_release() {
    TEST_ASSERT_TRUE(isReleaseBuild(FirmwareVersion{1, 0, 0, 0}));
    TEST_ASSERT_FALSE(isReleaseBuild(FirmwareVersion{1, 0, 0, 1}));
}

void test_versions_differing_in_any_field_are_different() {
    const FirmwareVersion version{1, 2, 3, 4};
    TEST_ASSERT_TRUE(isSameFirmwareVersion(version, FirmwareVersion{1, 2, 3, 4}));
    TEST_ASSERT_FALSE(isSameFirmwareVersion(version, FirmwareVersion{2, 2, 3, 4}));
    TEST_ASSERT_FALSE(isSameFirmwareVersion(version, FirmwareVersion{1, 3, 3, 4}));
    TEST_ASSERT_FALSE(isSameFirmwareVersion(version, FirmwareVersion{1, 2, 4, 4}));
    TEST_ASSERT_FALSE(isSameFirmwareVersion(version, FirmwareVersion{1, 2, 3, 5}));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_a_release_is_shown_as_its_tag);
    RUN_TEST(test_a_build_past_a_release_shows_how_far_past);
    RUN_TEST(test_the_longest_version_fits_the_text_buffer);
    RUN_TEST(test_only_an_unchanged_tagged_build_is_a_release);
    RUN_TEST(test_versions_differing_in_any_field_are_different);
    return UNITY_END();
}
