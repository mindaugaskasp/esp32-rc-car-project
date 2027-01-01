#pragma once
#include "drivers/esc/EscLogic.h"

// The car has no speed sensor, so it estimates when it has rolled to a stop from the
// pulses it wrote to the ESC. See ESC_COAST_TO_STANDSTILL_MS_PER_MICRO.

inline int computeEscOffsetFromNeutral(int micros) {
    return micros < ESC_NEUTRAL_MICROS ? ESC_NEUTRAL_MICROS - micros : micros - ESC_NEUTRAL_MICROS;
}

inline bool isOutsideEscNeutralBand(int micros) {
    return computeEscOffsetFromNeutral(micros) >= ESC_NEUTRAL_BAND_MICROS;
}

// How much longer the car would have to coast before it is taken as standing still.
struct StandstillEstimate {
    unsigned long coastMsUntilStandstill = 0;
};

inline bool isAtStandstill(const StandstillEstimate& estimate) {
    return estimate.coastMsUntilStandstill == 0;
}

inline void creditStoppingTime(StandstillEstimate& estimate, unsigned long coastEquivalentMs) {
    estimate.coastMsUntilStandstill = estimate.coastMsUntilStandstill > coastEquivalentMs
        ? estimate.coastMsUntilStandstill - coastEquivalentMs : 0;
}

// Speed builds toward what the written pulse holds, so a flick of the stick owes
// little. A lighter pulse than the car is running at lets it slow at the coasting
// rate, down to the speed that pulse holds.
inline void noteDriving(StandstillEstimate& estimate, int drivePulseMicros, unsigned long elapsedMs) {
    const unsigned long coastMsHeldByPulse =
        static_cast<unsigned long>(computeEscOffsetFromNeutral(drivePulseMicros)) * ESC_COAST_TO_STANDSTILL_MS_PER_MICRO;
    if (estimate.coastMsUntilStandstill > coastMsHeldByPulse) {
        creditStoppingTime(estimate, elapsedMs);
        if (estimate.coastMsUntilStandstill < coastMsHeldByPulse) estimate.coastMsUntilStandstill = coastMsHeldByPulse;
        return;
    }
    const unsigned long coastMsBuilt = estimate.coastMsUntilStandstill + elapsedMs * ESC_SPEED_BUILD_FACTOR;
    estimate.coastMsUntilStandstill = coastMsBuilt < coastMsHeldByPulse ? coastMsBuilt : coastMsHeldByPulse;
}

// How many times sooner than coasting this brake pulse stops the car: 1 at the edge
// of the neutral band, ESC_BRAKE_STOPPING_FACTOR at full brake. Rounded down, which
// only holds the brake a little longer.
inline unsigned long computeBrakeStoppingFactor(int brakePulseMicros) {
    const int fullBrakeOffset = ESC_NEUTRAL_MICROS - ESC_MIN_MICROS;
    int brakeOffset = computeEscOffsetFromNeutral(brakePulseMicros);
    if (brakeOffset < ESC_NEUTRAL_BAND_MICROS) brakeOffset = ESC_NEUTRAL_BAND_MICROS;
    if (brakeOffset > fullBrakeOffset) brakeOffset = fullBrakeOffset;
    return 1 + static_cast<unsigned long>((ESC_BRAKE_STOPPING_FACTOR - 1) * (brakeOffset - ESC_NEUTRAL_BAND_MICROS)
                                          / (fullBrakeOffset - ESC_NEUTRAL_BAND_MICROS));
}

inline void noteBraking(StandstillEstimate& estimate, int brakePulseMicros, unsigned long elapsedMs) {
    creditStoppingTime(estimate, elapsedMs * computeBrakeStoppingFactor(brakePulseMicros));
}
