#include "Controls.h"

// Removes essentially the same ADC jitter as a much larger burst; more samples only
// add latency to the control path.
static constexpr int STICK_ADC_BURST_READS = 16;

int readInput(int pin) {
    long sum = 0;
    for (int sampleIndex = 0; sampleIndex < STICK_ADC_BURST_READS; sampleIndex++) {
        sum += analogRead(pin);
    }
    return static_cast<int>(sum / STICK_ADC_BURST_READS);
}

int applyAxisInvert(int raw, bool invert, int maxRaw) {
    return invert ? (maxRaw - raw) : raw;
}

void initButton(int pin) {
    pinMode(pin, INPUT_PULLUP);
}

bool readButton(int pin) {
    return digitalRead(pin) == LOW;
}
