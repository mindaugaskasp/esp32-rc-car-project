#include <unity.h>
#include "drivers/storage/ChipSpaceLogic.h"

void setUp() {}
void tearDown() {}

static void assertReadsAs(const char* expected, const Space& space) {
    char text[20];
    formatSpace(space, text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING(expected, text);
}

void test_space_reads_in_the_unit_that_fits() {
    assertReadsAs("2.1 of 3.1 MB", Space{2300000, 0x330000});
    assertReadsAs("13 of 15 KB", Space{13 * 1024 + 900, 16128});
    assertReadsAs("0 of 0 KB", Space{});
}

void test_the_spare_page_is_not_counted() {
    const Space space = buildRecordSpace(60, 630, 126, 32);
    TEST_ASSERT_EQUAL_UINT32(504 * 32, space.totalBytes);
    TEST_ASSERT_EQUAL_UINT32(444 * 32, space.freeBytes);
}

void test_a_full_store_has_nothing_free() {
    TEST_ASSERT_EQUAL_UINT32(0, buildRecordSpace(600, 630, 126, 32).freeBytes);
    TEST_ASSERT_EQUAL_UINT32(0, buildRecordSpace(0, 0, 126, 32).totalBytes);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_space_reads_in_the_unit_that_fits);
    RUN_TEST(test_the_spare_page_is_not_counted);
    RUN_TEST(test_a_full_store_has_nothing_free);
    return UNITY_END();
}
