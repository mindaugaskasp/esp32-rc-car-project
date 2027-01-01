#pragma once
#include <stdint.h>
#include "config/CommandProtocolConfig.h"

// Pure joystick input-conditioning — no Arduino/hardware deps so it can be unit
// tested natively. The transmitter runs a raw axis reading through here before
// sending, so the command on the wire already has its deadzone removed and an
// expo + rate + floor response curve applied. The receiver then only needs a linear
// command -> PWM endpoint map. All math is integer per-mille.

// Denominator for the per-mille expo/rate/floor parameters: 1000 == full scale.
static constexpr int RESPONSE_FULL_SCALE = 1000;

// The floor an axis whose output starts at zero deflection passes — steering, and
// any throttle mode that is not speed-limited (see DriveModeLogic.h).
static constexpr int RESPONSE_NO_FLOOR = 0;

// d^3 in per-mille.
inline long computeCubedPerMille(long normalized) {
    return normalized * normalized / RESPONSE_FULL_SCALE * normalized / RESPONSE_FULL_SCALE;
}

// The curve a full expo of that sign bends the straight line toward.
inline long computeFullyBentPerMille(long normalized, bool isSharper) {
    if (!isSharper) return computeCubedPerMille(normalized);
    return RESPONSE_FULL_SCALE - computeCubedPerMille(RESPONSE_FULL_SCALE - normalized);
}

// Shapes a raw deflection magnitude (0..span) with an expo curve into the output
// band [floor, rate], returning a magnitude in the same raw units (0..span).
//
//   normalized d = magnitude / span (in per-mille)
//   expo > 0:     (1 - expo) * d + expo * d^3               gentler near center
//   expo < 0:     (1 - |expo|) * d + |expo| * (1 - (1-d)^3)  sharper near center
//                 both keep the endpoints
//   output band:  floor + blend * (rate - floor)  scales into the usable band
//
// rate and floor are per-mille (0..RESPONSE_FULL_SCALE), expo runs from
// -RESPONSE_FULL_SCALE to RESPONSE_FULL_SCALE. expo=0 is linear; neither sign changes
// what full deflection gives.
// rate=RESPONSE_FULL_SCALE passes full output; a lower rate caps the top output.
// floor lifts the smallest non-zero output off zero, which is what keeps a capped
// rate from spending most of the stick's throw inside an actuator's own dead band;
// a floor above the rate would invert the curve, so it is clamped to it.
//
// A zero magnitude always returns zero, floor or not: the caller has already decided
// the axis is at rest, and lifting that would move the actuator with no stick input.
//
// Fast-path identity when expo=0, rate=full and floor=none: returns the magnitude
// untouched so the default (linear, full-range) behavior is byte-exact and free of
// the extra rounding the normalize/denormalize round-trip would introduce.
inline int computeShapedDeflection(int magnitude, int span, int expoPerMille, int ratePerMille,
                                   int floorPerMille) {
    if (span <= 0) return 0;
    if (magnitude <= 0) return 0;
    if (magnitude > span) magnitude = span;
    if (expoPerMille < -RESPONSE_FULL_SCALE) expoPerMille = -RESPONSE_FULL_SCALE;
    if (expoPerMille > RESPONSE_FULL_SCALE) expoPerMille = RESPONSE_FULL_SCALE;
    if (ratePerMille < 0) ratePerMille = 0;
    if (ratePerMille > RESPONSE_FULL_SCALE) ratePerMille = RESPONSE_FULL_SCALE;
    if (floorPerMille < RESPONSE_NO_FLOOR) floorPerMille = RESPONSE_NO_FLOOR;
    if (floorPerMille > ratePerMille) floorPerMille = ratePerMille;

    if (expoPerMille == 0 && ratePerMille == RESPONSE_FULL_SCALE
            && floorPerMille == RESPONSE_NO_FLOOR) {
        return magnitude;
    }

    const long normalized = static_cast<long>(magnitude) * RESPONSE_FULL_SCALE / span;
    const long bend = expoPerMille < 0 ? -expoPerMille : expoPerMille;
    long shaped = ((RESPONSE_FULL_SCALE - bend) * normalized
                   + bend * computeFullyBentPerMille(normalized, expoPerMille < 0)) / RESPONSE_FULL_SCALE;
    shaped = floorPerMille
        + shaped * static_cast<long>(ratePerMille - floorPerMille) / RESPONSE_FULL_SCALE;
    return static_cast<int>(shaped * span / RESPONSE_FULL_SCALE);
}

// Conditions a raw axis reading into the command the transmitter sends: clamped to
// [minRaw, maxRaw], a symmetric deadzone around center forced to neutral, and each
// side shaped independently by computeShapedDeflection.
//
// The result is NORMALISED onto the fixed wire scale (COMMAND_MIN..COMMAND_MAX about
// COMMAND_CENTER) rather than left in this stick's raw units. That is the whole
// reason stick calibration can live in the remote's storage: the car receives the
// same command for "half throttle" whatever the stick's rest point or travel happens
// to be, so a recalibration on the remote needs no matching change on the car.
inline int computeConditionedAxis(int raw, int center, int minRaw, int maxRaw,
                                  int deadzone, int expoPerMille, int ratePerMille, int floorPerMille) {
    if (raw < minRaw) raw = minRaw;
    if (raw > maxRaw) raw = maxRaw;

    const int deflection = raw - center;
    const int magnitude = deflection < 0 ? -deflection : deflection;
    if (magnitude <= deadzone) return COMMAND_CENTER;

    const int span = deflection < 0 ? (center - minRaw) : (maxRaw - center);
    if (span <= 0) return COMMAND_CENTER;

    const int shaped = computeShapedDeflection(magnitude, span, expoPerMille, ratePerMille, floorPerMille);
    const int commandSpan = deflection < 0 ? (COMMAND_CENTER - COMMAND_MIN)
                                           : (COMMAND_MAX - COMMAND_CENTER);
    const int scaled = static_cast<int>(static_cast<long>(shaped) * commandSpan / span);
    return deflection < 0 ? COMMAND_CENTER - scaled : COMMAND_CENTER + scaled;
}
