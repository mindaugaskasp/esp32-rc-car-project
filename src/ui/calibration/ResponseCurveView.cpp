#include "ResponseCurveView.h"
#include "ui/calibration/ResponseTuningLogic.h"

static constexpr int GRAPH_LEFT = 0;
static constexpr int GRAPH_BOTTOM = 54;
static constexpr int GRAPH_SIZE = 39;
static constexpr int CURVE_STEP_PIXELS = 3;
static constexpr int DOT_SIZE = 3;

static constexpr int TEXT_LEFT = 46;
static constexpr int VALUE_BASELINE = 26;
static constexpr int SHAPE_BASELINE = 38;
static constexpr int EFFECT_BASELINE = 48;
static constexpr size_t LINE_CAPACITY = 24;

static int computePixelsFromPercent(int percent) {
    return percent * GRAPH_SIZE / TUNING_PERCENT_FULL;
}

static int computeCurveHeightAt(const AxisTuning& tuning, int pixelsRight) {
    return computePixelsFromPercent(computeOutputPercentAt(tuning, pixelsRight * TUNING_PERCENT_FULL / GRAPH_SIZE));
}

static void drawGraph(ScreenDriver& driver, const AxisTuning& tuning) {
    driver.drawVerticalLine(GRAPH_LEFT, GRAPH_BOTTOM - GRAPH_SIZE, GRAPH_SIZE);
    driver.drawHorizontalLine(GRAPH_LEFT, GRAPH_BOTTOM, GRAPH_SIZE);
    for (int right = 0; right < GRAPH_SIZE; right += CURVE_STEP_PIXELS) {
        driver.drawBox(GRAPH_LEFT + right, GRAPH_BOTTOM - right, 1, 1);
        const int next = right + CURVE_STEP_PIXELS;
        driver.drawLine(GRAPH_LEFT + right, GRAPH_BOTTOM - computeCurveHeightAt(tuning, right),
                        GRAPH_LEFT + next, GRAPH_BOTTOM - computeCurveHeightAt(tuning, next));
    }
}

static void drawStickDot(ScreenDriver& driver, const AxisTuning& tuning, int stickRaw) {
    const int x = GRAPH_LEFT + computePixelsFromPercent(computeStickPercentOf(tuning, stickRaw));
    const int y = GRAPH_BOTTOM - computePixelsFromPercent(computeOutputPercentOf(computeTunedCommand(tuning, stickRaw)));
    driver.drawBox(x - DOT_SIZE / 2, y - DOT_SIZE / 2, DOT_SIZE, DOT_SIZE);
}

void drawResponseCurve(ScreenDriver& driver, const AxisTuning& tuning, int stickRaw) {
    drawGraph(driver, tuning);
    drawStickDot(driver, tuning, stickRaw);
    char value[LINE_CAPACITY];
    char effect[LINE_CAPACITY];
    formatTuningValue(TuningParameter::Expo, tuning, value, sizeof(value));
    formatTuningEffect(TuningParameter::Expo, tuning, effect, sizeof(effect));
    driver.setFont(ScreenFont::Medium);
    driver.drawText(TEXT_LEFT, VALUE_BASELINE, value);
    driver.setFont(ScreenFont::Small);
    driver.drawText(TEXT_LEFT, SHAPE_BASELINE, getCurveShapeName(tuning.expoPerMille));
    driver.drawText(TEXT_LEFT, EFFECT_BASELINE, effect);
}
