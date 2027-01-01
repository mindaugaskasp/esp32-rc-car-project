#include <unity.h>
#include "comm/CarFaultLogic.h"

static const uint8_t BROWNOUT = 9;
static const uint8_t POWER_ON = 1;
static const unsigned long START_MS = 600000;
static const int HEAVY_LOSS = LINK_LOSS_WARNING_PERCENT;
static const CarState RUNNING{CarStart::PowerOn, POWER_ON, 700, 2};
static const CarState SWITCHED_ON{CarStart::PowerOn, POWER_ON, 1, 0};

static CarFaultMonitor monitor;
static unsigned long nowMs;

void setUp() {
    monitor = CarFaultMonitor();
    nowMs = START_MS;
}
void tearDown() {}

static FaultFinding hearAfter(unsigned long silentMs, const CarState& car) {
    nowMs += silentMs;
    return monitor.processReport(car, nowMs);
}

static void hearSteadilyFor(unsigned long durationMs) {
    for (unsigned long heardMs = 0; heardMs < durationMs; heardMs += TELEMETRY_INTERVAL_MS) hearAfter(TELEMETRY_INTERVAL_MS, RUNNING);
}

// --- The car ---

void test_a_healthy_car_has_no_fault() {
    TEST_ASSERT_TRUE(hearAfter(0, RUNNING).fault == Fault::None);
    TEST_ASSERT_TRUE(hearAfter(TELEMETRY_INTERVAL_MS, RUNNING).fault == Fault::None);
}

void test_a_restart_nobody_asked_for_keeps_its_reason() {
    hearAfter(0, RUNNING);
    const FaultFinding finding = hearAfter(900, CarState{CarStart::Unplanned, BROWNOUT, 1, 0});
    TEST_ASSERT_TRUE(finding.fault == Fault::CarRestarted);
    TEST_ASSERT_EQUAL_INT(BROWNOUT, finding.detail);
}

void test_a_short_loss_of_power_is_told_from_switching_off() {
    hearAfter(0, RUNNING);
    TEST_ASSERT_TRUE(hearAfter(CAR_POWER_GAP_LONGEST_MS - 1, SWITCHED_ON).fault == Fault::CarLostPower);
    hearAfter(TELEMETRY_INTERVAL_MS, RUNNING);
    TEST_ASSERT_TRUE(hearAfter(CAR_POWER_GAP_LONGEST_MS, SWITCHED_ON).fault == Fault::None);
}

void test_a_restart_someone_asked_for_is_no_fault() {
    hearAfter(0, RUNNING);
    TEST_ASSERT_TRUE(hearAfter(2000, CarState{CarStart::Asked, 3, 1, 0}).fault == Fault::None);
}

void test_an_unheard_restart_counts_only_if_the_remote_was_on() {
    const uint16_t remoteSeconds = START_MS / CAR_FAULT_MILLIS_PER_SECOND;
    TEST_ASSERT_TRUE(hearAfter(0, CarState{CarStart::Unplanned, BROWNOUT, 10, 0}).fault == Fault::CarRestarted);
    monitor = CarFaultMonitor();
    TEST_ASSERT_TRUE(hearAfter(0, CarState{CarStart::Unplanned, BROWNOUT, remoteSeconds, 0}).fault == Fault::None);
}

void test_a_first_switch_on_is_no_loss_of_power() {
    TEST_ASSERT_TRUE(hearAfter(0, SWITCHED_ON).fault == Fault::None);
}

void test_silence_without_a_restart_is_a_lost_link() {
    hearAfter(0, RUNNING);
    CarState back = RUNNING;
    back.failsafeTripCount++;
    const FaultFinding finding = hearAfter(3500, back);
    TEST_ASSERT_TRUE(finding.fault == Fault::LinkLost);
    TEST_ASSERT_EQUAL_INT(3, finding.detail);
}

void test_a_failsafe_with_the_link_up_is_a_signal_gap() {
    hearAfter(0, RUNNING);
    CarState cut = RUNNING;
    cut.failsafeTripCount++;
    TEST_ASSERT_TRUE(hearAfter(400, cut).fault == Fault::CarSignalGap);
}

// --- The channel ---

static Fault faultOfWindow(int lossPercent) { return monitor.processLossWindow(lossPercent, nowMs).fault; }

void test_losses_with_the_car_there_throughout_are_the_channels() {
    hearSteadilyFor(1000);
    faultOfWindow(0);
    hearSteadilyFor(5000);
    TEST_ASSERT_TRUE(faultOfWindow(HEAVY_LOSS) == Fault::BadChannel);
}

void test_a_bad_stretch_is_found_once() {
    hearSteadilyFor(1000);
    faultOfWindow(0);
    hearSteadilyFor(5000);
    faultOfWindow(HEAVY_LOSS);
    hearSteadilyFor(5000);
    TEST_ASSERT_TRUE(faultOfWindow(HEAVY_LOSS) == Fault::None);
}

void test_losses_before_the_car_was_switched_on_do_not_count() {
    faultOfWindow(100);
    hearSteadilyFor(1000);
    TEST_ASSERT_TRUE(faultOfWindow(80) == Fault::None);
}

void test_losses_of_a_dropout_do_not_count_twice() {
    hearSteadilyFor(1000);
    faultOfWindow(0);
    hearAfter(2000, RUNNING);
    hearSteadilyFor(3000);
    TEST_ASSERT_TRUE(faultOfWindow(40) == Fault::None);
}

void test_losses_of_a_car_being_switched_off_do_not_count() {
    hearSteadilyFor(1000);
    faultOfWindow(0);
    hearSteadilyFor(4000);
    nowMs += CAR_REPORT_RECENT_MS;
    TEST_ASSERT_TRUE(faultOfWindow(HEAVY_LOSS) == Fault::None);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_a_healthy_car_has_no_fault);
    RUN_TEST(test_a_restart_nobody_asked_for_keeps_its_reason);
    RUN_TEST(test_a_short_loss_of_power_is_told_from_switching_off);
    RUN_TEST(test_a_restart_someone_asked_for_is_no_fault);
    RUN_TEST(test_an_unheard_restart_counts_only_if_the_remote_was_on);
    RUN_TEST(test_a_first_switch_on_is_no_loss_of_power);
    RUN_TEST(test_silence_without_a_restart_is_a_lost_link);
    RUN_TEST(test_a_failsafe_with_the_link_up_is_a_signal_gap);
    RUN_TEST(test_losses_with_the_car_there_throughout_are_the_channels);
    RUN_TEST(test_a_bad_stretch_is_found_once);
    RUN_TEST(test_losses_before_the_car_was_switched_on_do_not_count);
    RUN_TEST(test_losses_of_a_dropout_do_not_count_twice);
    RUN_TEST(test_losses_of_a_car_being_switched_off_do_not_count);
    return UNITY_END();
}
