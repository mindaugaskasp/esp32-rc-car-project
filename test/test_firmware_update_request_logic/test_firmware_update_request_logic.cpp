#include <unity.h>
#include "comm/FirmwareUpdateRequestLogic.h"

void setUp() {}
void tearDown() {}

void test_the_request_command_is_recognised() {
    TEST_ASSERT_TRUE(isFirmwareUpdateRequest(buildFirmwareUpdateRequest()));
}

void test_the_request_command_holds_both_axes_at_centre() {
    const VehicleData request = buildFirmwareUpdateRequest();
    TEST_ASSERT_EQUAL(COMMAND_CENTER, request.servoPosition);
    TEST_ASSERT_EQUAL(COMMAND_CENTER, request.escSpeed);
}

void test_an_ordinary_command_is_not_a_request() {
    TEST_ASSERT_FALSE(isFirmwareUpdateRequest(buildNeutralCommand()));
    TEST_ASSERT_FALSE(isFirmwareUpdateRequest(buildCommand(COMMAND_MAX, COMMAND_MAX)));
}

void test_a_request_with_throttle_applied_is_refused() {
    VehicleData request = buildFirmwareUpdateRequest();
    request.escSpeed = COMMAND_MAX;
    TEST_ASSERT_FALSE(isFirmwareUpdateRequest(request));
}

void test_a_single_request_frame_is_not_enough() {
    FirmwareUpdateRequestRun run{};
    TEST_ASSERT_FALSE(isFirmwareUpdateRequestHeld(run, buildFirmwareUpdateRequest(), 1000));
}

void test_requests_repeated_for_the_hold_time_are_obeyed() {
    FirmwareUpdateRequestRun run{};
    isFirmwareUpdateRequestHeld(run, buildFirmwareUpdateRequest(), 1000);
    TEST_ASSERT_FALSE(isFirmwareUpdateRequestHeld(run, buildFirmwareUpdateRequest(),
                                                  1000 + FIRMWARE_UPDATE_REQUEST_HOLD_MS - 1));
    TEST_ASSERT_TRUE(isFirmwareUpdateRequestHeld(run, buildFirmwareUpdateRequest(),
                                                 1000 + FIRMWARE_UPDATE_REQUEST_HOLD_MS));
}

void test_an_ordinary_command_restarts_the_hold() {
    FirmwareUpdateRequestRun run{};
    isFirmwareUpdateRequestHeld(run, buildFirmwareUpdateRequest(), 1000);
    isFirmwareUpdateRequestHeld(run, buildNeutralCommand(), 1100);
    TEST_ASSERT_FALSE(isFirmwareUpdateRequestHeld(run, buildFirmwareUpdateRequest(),
                                                  1000 + FIRMWARE_UPDATE_REQUEST_HOLD_MS));
}

void test_a_linked_car_that_went_quiet_entered_update_mode() {
    TEST_ASSERT_TRUE(didCarEnterUpdateMode(true, FIRMWARE_UPDATE_CAR_QUIET_MS));
}

void test_a_car_still_sending_telemetry_did_not_enter_update_mode() {
    TEST_ASSERT_FALSE(didCarEnterUpdateMode(true, FIRMWARE_UPDATE_CAR_QUIET_MS - 1));
}

void test_a_car_that_was_never_linked_did_not_enter_update_mode() {
    TEST_ASSERT_FALSE(didCarEnterUpdateMode(false, FIRMWARE_UPDATE_CAR_QUIET_MS * 100));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_the_request_command_is_recognised);
    RUN_TEST(test_the_request_command_holds_both_axes_at_centre);
    RUN_TEST(test_an_ordinary_command_is_not_a_request);
    RUN_TEST(test_a_request_with_throttle_applied_is_refused);
    RUN_TEST(test_a_single_request_frame_is_not_enough);
    RUN_TEST(test_requests_repeated_for_the_hold_time_are_obeyed);
    RUN_TEST(test_an_ordinary_command_restarts_the_hold);
    RUN_TEST(test_a_linked_car_that_went_quiet_entered_update_mode);
    RUN_TEST(test_a_car_still_sending_telemetry_did_not_enter_update_mode);
    RUN_TEST(test_a_car_that_was_never_linked_did_not_enter_update_mode);
    return UNITY_END();
}
