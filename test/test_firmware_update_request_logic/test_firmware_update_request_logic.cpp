#include <unity.h>
#include "comm/FirmwareUpdateRequestLogic.h"

void setUp() {}
void tearDown() {}

void test_the_request_command_is_recognised() {
    TEST_ASSERT_TRUE(isFirmwareUpdateRequest(makeFirmwareUpdateRequest(0)));
}

void test_the_request_command_holds_both_axes_at_centre() {
    const VehicleData request = makeFirmwareUpdateRequest(0);
    TEST_ASSERT_EQUAL(COMMAND_CENTER, request.servoPosition);
    TEST_ASSERT_EQUAL(COMMAND_CENTER, request.escSpeed);
}

void test_an_ordinary_command_is_not_a_request() {
    TEST_ASSERT_FALSE(isFirmwareUpdateRequest(makeNeutralCommand(0)));
    TEST_ASSERT_FALSE(isFirmwareUpdateRequest(makeCommand(COMMAND_MAX, COMMAND_MAX, 0)));
}

void test_a_request_with_throttle_applied_is_refused() {
    VehicleData request = makeFirmwareUpdateRequest(0);
    request.escSpeed = COMMAND_MAX;
    TEST_ASSERT_FALSE(isFirmwareUpdateRequest(request));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_the_request_command_is_recognised);
    RUN_TEST(test_the_request_command_holds_both_axes_at_centre);
    RUN_TEST(test_an_ordinary_command_is_not_a_request);
    RUN_TEST(test_a_request_with_throttle_applied_is_refused);
    return UNITY_END();
}
