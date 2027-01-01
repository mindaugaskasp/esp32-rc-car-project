#include <unity.h>
#include "config/BatteryConfig.h"
#include "drivers/battery/BatteryLogic.h"

void setUp() {}
void tearDown() {}

// --- Divider scaling (module is 30k/7.5k → ×5) ---

void test_divider_scales_by_module_ratio() {
    // Literal 5x divider (40k/10k), so rewiring the real resistors cannot fail this.
    TEST_ASSERT_EQUAL(7400, computeBatteryMillivoltsFromAdc(1480, 40000, 10000));
    TEST_ASSERT_EQUAL(8400, computeBatteryMillivoltsFromAdc(1680, 40000, 10000));
}

void test_zero_input_reads_zero() {
    TEST_ASSERT_EQUAL(0, computeBatteryMillivoltsFromAdc(0, BATTERY_DIVIDER_TOP_OHMS, BATTERY_DIVIDER_BOTTOM_OHMS));
}

void test_negative_input_clamps_to_zero() {
    TEST_ASSERT_EQUAL(0, computeBatteryMillivoltsFromAdc(-100, BATTERY_DIVIDER_TOP_OHMS, BATTERY_DIVIDER_BOTTOM_OHMS));
}

void test_invalid_divider_reads_zero() {
    TEST_ASSERT_EQUAL(0, computeBatteryMillivoltsFromAdc(1500, BATTERY_DIVIDER_TOP_OHMS, 0));
    TEST_ASSERT_EQUAL(0, computeBatteryMillivoltsFromAdc(1500, -1, BATTERY_DIVIDER_BOTTOM_OHMS));
}

// --- Calibration trim ---

void test_identity_calibration_is_unchanged() {
    TEST_ASSERT_EQUAL(7400, applyBatteryCalibration(7400, 1000));
}

void test_calibration_scales_per_mille() {
    TEST_ASSERT_EQUAL(7770, applyBatteryCalibration(7400, 1050));
    TEST_ASSERT_EQUAL(7030, applyBatteryCalibration(7400, 950));
}

void test_invalid_calibration_reads_zero() {
    TEST_ASSERT_EQUAL(0, applyBatteryCalibration(7400, 0));
    TEST_ASSERT_EQUAL(0, applyBatteryCalibration(-1, 1000));
}

// --- EMA smoothing ---

void test_first_sample_primes_filter() {
    TEST_ASSERT_EQUAL(7400, computeSmoothedBatteryMillivolts(-1, 7400, 1, 4));
}

void test_smoothing_moves_fractionally_toward_sample() {
    // NUM/DEN = 1/4 → moves a quarter of the way: 8000 + (7000-8000)/4 = 7750
    TEST_ASSERT_EQUAL(7750, computeSmoothedBatteryMillivolts(8000, 7000, 1, 4));
    TEST_ASSERT_EQUAL(8250, computeSmoothedBatteryMillivolts(8000, 9000, 1, 4));
}

void test_smoothing_converges_on_steady_input() {
    int smoothed = 8400;
    for (int sample = 0; sample < 100; sample++) {
        smoothed = computeSmoothedBatteryMillivolts(smoothed, 7000, BATTERY_SMOOTHING_NUM, BATTERY_SMOOTHING_DEN);
    }
    TEST_ASSERT_EQUAL(7000, smoothed);
}

void test_degenerate_smoothing_config_passes_sample_through() {
    TEST_ASSERT_EQUAL(7000, computeSmoothedBatteryMillivolts(8000, 7000, 1, 0));
    TEST_ASSERT_EQUAL(7000, computeSmoothedBatteryMillivolts(8000, 7000, 0, 4));
    TEST_ASSERT_EQUAL(7000, computeSmoothedBatteryMillivolts(8000, 7000, 4, 4));
}

// --- Low-voltage warning latch ---

static int lowMillivolts(int cellCount) { return cellCount * BATTERY_LOW_CELL_MILLIVOLTS; }

static void forEveryPack(void (*check)(int cellCount)) {
    for (int cellCount = BATTERY_REMOTE_CELL_COUNT; cellCount <= BATTERY_CAR_CELL_COUNT_MAX; cellCount++) check(cellCount);
}

void test_warning_trips_below_threshold() {
    forEveryPack([](int cellCount) {
        TEST_ASSERT_TRUE(updateLowVoltageWarning(false, lowMillivolts(cellCount) - 1, cellCount));
    });
}

void test_no_warning_at_or_above_threshold() {
    forEveryPack([](int cellCount) {
        TEST_ASSERT_FALSE(updateLowVoltageWarning(false, lowMillivolts(cellCount), cellCount));
    });
}

void test_a_full_smaller_pack_is_low_for_a_bigger_one() {
    const int fullSmallPack = BATTERY_CAR_CELL_COUNT_MIN * LITHIUM_CELL_CHARGE_CURVE[LITHIUM_CELL_CHARGE_POINT_COUNT - 1].cellMillivolts;
    TEST_ASSERT_FALSE(updateLowVoltageWarning(false, fullSmallPack, BATTERY_CAR_CELL_COUNT_MIN));
    TEST_ASSERT_TRUE(updateLowVoltageWarning(false, fullSmallPack, BATTERY_CAR_CELL_COUNT_MAX));
}

void test_warning_holds_through_hysteresis_band() {
    forEveryPack([](int cellCount) {
        const int recovered = lowMillivolts(cellCount) + BATTERY_WARNING_HYSTERESIS_MILLIVOLTS;
        TEST_ASSERT_TRUE(updateLowVoltageWarning(true, recovered - 1, cellCount));
        TEST_ASSERT_FALSE(updateLowVoltageWarning(true, recovered, cellCount));
    });
}

void test_a_reading_below_any_pack_never_warns() {
    forEveryPack([](int cellCount) {
        const int lowestPack = cellCount * BATTERY_LOWEST_CELL_MILLIVOLTS;
        TEST_ASSERT_TRUE(isPackReading(lowestPack, cellCount));
        TEST_ASSERT_FALSE(isPackReading(lowestPack - 1, cellCount));
        TEST_ASSERT_FALSE(updateLowVoltageWarning(true, lowestPack - 1, cellCount));
        TEST_ASSERT_FALSE(updateLowVoltageWarning(true, 0, cellCount));
        TEST_ASSERT_FALSE(updateLowVoltageWarning(true, -100, cellCount));
    });
}

static const CellChargePoint& emptyCell() { return LITHIUM_CELL_CHARGE_CURVE[0]; }
static const CellChargePoint& fullCell() { return LITHIUM_CELL_CHARGE_CURVE[LITHIUM_CELL_CHARGE_POINT_COUNT - 1]; }

void test_percent_is_pinned_at_both_ends_of_the_curve() {
    TEST_ASSERT_EQUAL(emptyCell().percent, computeBatteryPercentFromMillivolts(emptyCell().cellMillivolts - 500, 1));
    TEST_ASSERT_EQUAL(emptyCell().percent, computeBatteryPercentFromMillivolts(0, 1));
    TEST_ASSERT_EQUAL(fullCell().percent, computeBatteryPercentFromMillivolts(fullCell().cellMillivolts, 1));
    TEST_ASSERT_EQUAL(fullCell().percent, computeBatteryPercentFromMillivolts(fullCell().cellMillivolts + 500, 1));
}

void test_percent_matches_every_point_on_the_curve() {
    for (int index = 0; index < LITHIUM_CELL_CHARGE_POINT_COUNT; index++) {
        const CellChargePoint& point = LITHIUM_CELL_CHARGE_CURVE[index];
        TEST_ASSERT_EQUAL(point.percent, computeBatteryPercentFromMillivolts(point.cellMillivolts, 1));
    }
}

void test_percent_lies_between_neighbouring_points() {
    const CellChargePoint& lower = LITHIUM_CELL_CHARGE_CURVE[1];
    const CellChargePoint& upper = LITHIUM_CELL_CHARGE_CURVE[2];
    const int between = computeBatteryPercentFromMillivolts((lower.cellMillivolts + upper.cellMillivolts) / 2, 1);
    TEST_ASSERT_TRUE(between >= lower.percent && between <= upper.percent);
}

void test_percent_never_falls_as_voltage_rises() {
    int previous = 0;
    for (int millivolts = emptyCell().cellMillivolts; millivolts <= fullCell().cellMillivolts; millivolts += 10) {
        const int percent = computeBatteryPercentFromMillivolts(millivolts, 1);
        TEST_ASSERT_TRUE(percent >= previous);
        previous = percent;
    }
}

void test_a_pack_reads_as_its_cells_do() {
    const int cellMillivolts = LITHIUM_CELL_CHARGE_CURVE[3].cellMillivolts;
    TEST_ASSERT_EQUAL(computeBatteryPercentFromMillivolts(cellMillivolts, 1), computeBatteryPercentFromMillivolts(cellMillivolts * 2, 2));
}

void test_a_pack_with_no_cells_reads_empty() {
    TEST_ASSERT_EQUAL(0, computeBatteryPercentFromMillivolts(fullCell().cellMillivolts, 0));
}

static const int MID_PERCENT = 50;

void test_the_first_estimate_is_shown_as_it_is() {
    TEST_ASSERT_EQUAL(MID_PERCENT, computeSteadiedBatteryPercent(-1, MID_PERCENT, BATTERY_PERCENT_HYSTERESIS));
}

void test_an_estimate_hovering_within_the_hysteresis_does_not_move_the_shown_value() {
    int shown = MID_PERCENT;
    for (int pass = 0; pass < 10; pass++) {
        const int wobble = (pass % 2 == 0) ? BATTERY_PERCENT_HYSTERESIS - 1 : -(BATTERY_PERCENT_HYSTERESIS - 1);
        shown = computeSteadiedBatteryPercent(shown, MID_PERCENT + wobble, BATTERY_PERCENT_HYSTERESIS);
    }
    TEST_ASSERT_EQUAL(MID_PERCENT, shown);
}

void test_a_full_hysteresis_step_moves_the_shown_value_either_way() {
    TEST_ASSERT_EQUAL(MID_PERCENT - BATTERY_PERCENT_HYSTERESIS,
                      computeSteadiedBatteryPercent(MID_PERCENT, MID_PERCENT - BATTERY_PERCENT_HYSTERESIS, BATTERY_PERCENT_HYSTERESIS));
    TEST_ASSERT_EQUAL(MID_PERCENT + BATTERY_PERCENT_HYSTERESIS,
                      computeSteadiedBatteryPercent(MID_PERCENT, MID_PERCENT + BATTERY_PERCENT_HYSTERESIS, BATTERY_PERCENT_HYSTERESIS));
}

void test_empty_and_full_are_always_reached() {
    TEST_ASSERT_EQUAL(emptyCell().percent,
                      computeSteadiedBatteryPercent(emptyCell().percent + 1, emptyCell().percent, BATTERY_PERCENT_HYSTERESIS));
    TEST_ASSERT_EQUAL(fullCell().percent,
                      computeSteadiedBatteryPercent(fullCell().percent - 1, fullCell().percent, BATTERY_PERCENT_HYSTERESIS));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_divider_scales_by_module_ratio);
    RUN_TEST(test_zero_input_reads_zero);
    RUN_TEST(test_negative_input_clamps_to_zero);
    RUN_TEST(test_invalid_divider_reads_zero);
    RUN_TEST(test_identity_calibration_is_unchanged);
    RUN_TEST(test_calibration_scales_per_mille);
    RUN_TEST(test_invalid_calibration_reads_zero);
    RUN_TEST(test_first_sample_primes_filter);
    RUN_TEST(test_smoothing_moves_fractionally_toward_sample);
    RUN_TEST(test_smoothing_converges_on_steady_input);
    RUN_TEST(test_degenerate_smoothing_config_passes_sample_through);
    RUN_TEST(test_warning_trips_below_threshold);
    RUN_TEST(test_no_warning_at_or_above_threshold);
    RUN_TEST(test_warning_holds_through_hysteresis_band);
    RUN_TEST(test_a_full_smaller_pack_is_low_for_a_bigger_one);
    RUN_TEST(test_a_reading_below_any_pack_never_warns);
    RUN_TEST(test_percent_is_pinned_at_both_ends_of_the_curve);
    RUN_TEST(test_percent_matches_every_point_on_the_curve);
    RUN_TEST(test_percent_lies_between_neighbouring_points);
    RUN_TEST(test_percent_never_falls_as_voltage_rises);
    RUN_TEST(test_a_pack_reads_as_its_cells_do);
    RUN_TEST(test_a_pack_with_no_cells_reads_empty);
    RUN_TEST(test_the_first_estimate_is_shown_as_it_is);
    RUN_TEST(test_an_estimate_hovering_within_the_hysteresis_does_not_move_the_shown_value);
    RUN_TEST(test_a_full_hysteresis_step_moves_the_shown_value_either_way);
    RUN_TEST(test_empty_and_full_are_always_reached);
    return UNITY_END();
}
