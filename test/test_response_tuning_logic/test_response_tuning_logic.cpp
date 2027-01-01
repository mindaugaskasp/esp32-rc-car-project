#include <string.h>
#include <unity.h>
#include "ui/calibration/ResponseTuningLogic.h"

void setUp() {}
void tearDown() {}

static AxisTuning tuningWith(int expoPerMille, int ratePerMille) {
    AxisTuning tuning = buildDefaultRuntimeSettings().throttle;
    tuning.expoPerMille = expoPerMille;
    tuning.ratePerMille = ratePerMille;
    return tuning;
}

// --- What the screen says each value does ---

void test_without_expo_half_stick_gives_half() {
    TEST_ASSERT_INT_WITHIN(1, 50, computeOutputPercentAt(tuningWith(0, RESPONSE_FULL_SCALE), 50));
}

void test_expo_weakens_half_stick_and_leaves_full_stick_alone() {
    TEST_ASSERT_INT_WITHIN(1, 31, computeOutputPercentAt(tuningWith(RESPONSE_FULL_SCALE / 2, RESPONSE_FULL_SCALE), 50));
    TEST_ASSERT_INT_WITHIN(1, 12, computeOutputPercentAt(tuningWith(RESPONSE_FULL_SCALE, RESPONSE_FULL_SCALE), 50));
    TEST_ASSERT_INT_WITHIN(1, 100, computeOutputPercentAt(tuningWith(RESPONSE_FULL_SCALE, RESPONSE_FULL_SCALE), 100));
}

void test_negative_expo_strengthens_half_stick_and_leaves_full_stick_alone() {
    TEST_ASSERT_INT_WITHIN(1, 69, computeOutputPercentAt(tuningWith(-RESPONSE_FULL_SCALE / 2, RESPONSE_FULL_SCALE), 50));
    TEST_ASSERT_INT_WITHIN(1, 88, computeOutputPercentAt(tuningWith(-RESPONSE_FULL_SCALE, RESPONSE_FULL_SCALE), 50));
    TEST_ASSERT_INT_WITHIN(1, 100, computeOutputPercentAt(tuningWith(-RESPONSE_FULL_SCALE, RESPONSE_FULL_SCALE), 100));
}

void test_every_curve_only_rises() {
    for (int expo = -RESPONSE_FULL_SCALE; expo <= RESPONSE_FULL_SCALE; expo += 250) {
        int before = 0;
        for (int stick = 5; stick <= 100; stick++) {
            const int output = computeOutputPercentAt(tuningWith(expo, RESPONSE_FULL_SCALE), stick);
            TEST_ASSERT_GREATER_OR_EQUAL(before, output);
            before = output;
        }
    }
}

void test_stick_travel_reads_the_same_both_ways() {
    const AxisTuning tuning = tuningWith(0, RESPONSE_FULL_SCALE);
    TEST_ASSERT_EQUAL_INT(0, computeStickPercentOf(tuning, tuning.centerRaw));
    TEST_ASSERT_EQUAL_INT(100, computeStickPercentOf(tuning, tuning.maxRaw));
    TEST_ASSERT_EQUAL_INT(100, computeStickPercentOf(tuning, tuning.minRaw));
}

void test_feel_goes_round_without_the_curve() {
    TEST_ASSERT_TRUE(getNextTuningParameter(TuningParameter::Deadzone) == TuningParameter::Rate);
    TEST_ASSERT_TRUE(getNextTuningParameter(TuningParameter::Rate) == TuningParameter::Deadzone);
    TEST_ASSERT_TRUE(getNextTuningParameter(TuningParameter::Expo) == TuningParameter::Expo);
}

void test_rate_is_what_full_stick_gives() {
    TEST_ASSERT_INT_WITHIN(1, 80, computeOutputPercentAt(tuningWith(0, 800), 100));
}

// The screen must show the stick as it was calibrated, not the firmware's defaults.
void test_a_recalibrated_stick_rests_at_neutral() {
    AxisTuning tuning = tuningWith(0, RESPONSE_FULL_SCALE);
    tuning.centerRaw += 10 * JOY_DEADZONE_Y;
    TEST_ASSERT_EQUAL_INT(COMMAND_CENTER, computeTunedCommand(tuning, tuning.centerRaw));
    TEST_ASSERT_INT_WITHIN(1, 50, computeOutputPercentAt(tuning, 50));
}

// --- The lines themselves ---

static const size_t PANEL_CHARACTERS = 25; // of the small font, 5 px each on 128 px

void test_values_read_in_percent() {
    char text[32];
    formatTuningValue(TuningParameter::Expo, tuningWith(300, 800), text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING("Expo 30%", text);
    formatTuningValue(TuningParameter::Expo, tuningWith(-300, 800), text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING("Expo -30%", text);
    formatTuningValue(TuningParameter::Rate, tuningWith(300, 800), text, sizeof(text));
    TEST_ASSERT_EQUAL_STRING("Rate 80%", text);
}

void test_every_line_fits_the_panel() {
    for (uint8_t index = 0; index < TUNING_PARAMETER_COUNT; index++) {
        const TuningParameter parameter = static_cast<TuningParameter>(index);
        char effect[64];
        formatTuningEffect(parameter, tuningWith(0, RESPONSE_FULL_SCALE), effect, sizeof(effect));
        TEST_ASSERT_LESS_OR_EQUAL(PANEL_CHARACTERS, strlen(effect));
        TEST_ASSERT_LESS_OR_EQUAL(PANEL_CHARACTERS, strlen(getTuningParameterPurpose(parameter)));
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_without_expo_half_stick_gives_half);
    RUN_TEST(test_expo_weakens_half_stick_and_leaves_full_stick_alone);
    RUN_TEST(test_negative_expo_strengthens_half_stick_and_leaves_full_stick_alone);
    RUN_TEST(test_every_curve_only_rises);
    RUN_TEST(test_stick_travel_reads_the_same_both_ways);
    RUN_TEST(test_feel_goes_round_without_the_curve);
    RUN_TEST(test_rate_is_what_full_stick_gives);
    RUN_TEST(test_a_recalibrated_stick_rests_at_neutral);
    RUN_TEST(test_values_read_in_percent);
    RUN_TEST(test_every_line_fits_the_panel);
    return UNITY_END();
}
