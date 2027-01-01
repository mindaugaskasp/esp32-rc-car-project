#pragma once

#include <stdint.h>
#include "comm/LinkQualityLogic.h"
#include "config/LinkHealthConfig.h"
#include "drivers/debug/FaultLogLogic.h"

// Works out from the car's reports, and from the silence between them, whether something
// went wrong with the car or the link.

// A car that is back from a power-on sooner than this was not switched off and on again:
// its power was gone for a moment, as with a loose battery plug.
static constexpr unsigned long CAR_POWER_GAP_LONGEST_MS = 5000;
static constexpr unsigned long CAR_FAULT_MILLIS_PER_SECOND = 1000;
// A car silent for longer than this may be about to go, so its losses prove nothing.
static constexpr unsigned long CAR_REPORT_RECENT_MS = 3 * TELEMETRY_INTERVAL_MS;

enum class CarStart : uint8_t { Asked, PowerOn, Unplanned };

struct CarState {
    CarStart start;
    uint8_t resetReason;
    uint16_t uptimeSeconds;
    uint16_t failsafeTripCount;
};

struct FaultFinding {
    Fault fault;
    uint8_t detail;
};

class CarFaultMonitor {
public:
    // Call for every report, in the order they arrive. nowMs is the remote's uptime.
    FaultFinding processReport(const CarState& car, unsigned long nowMs) {
        const unsigned long silentMs = nowMs - _lastReportAtMs;
        const FaultFinding finding = _isCarKnown ? findFault(car, silentMs) : findFaultOfNewCar(car, nowMs);
        if (silentMs > _longestSilenceMs) _longestSilenceMs = silentMs;
        _isCarKnown = true;
        _lastReportAtMs = nowMs;
        _car = car;
        return finding;
    }

    // Call at the end of every loss window. Only a window in which the car was there
    // throughout says anything about the channel. Found once for each bad stretch.
    FaultFinding processLossWindow(int lossPercent, unsigned long nowMs) {
        const bool isCarThere = _isCarKnown && nowMs - _lastReportAtMs < CAR_REPORT_RECENT_MS;
        const bool wasCarThere = _wasCarThereAtWindowStart && isCarThere && _longestSilenceMs < LINK_SILENCE_TIMEOUT_MS;
        const bool isBad = wasCarThere && lossPercent >= LINK_LOSS_WARNING_PERCENT;
        const bool isNews = isBad && !_wasChannelBad;
        _wasChannelBad = isBad;
        _wasCarThereAtWindowStart = isCarThere;
        _longestSilenceMs = 0;
        return isNews ? FaultFinding{Fault::BadChannel, static_cast<uint8_t>(lossPercent)} : FaultFinding{Fault::None, 0};
    }

private:
    static FaultFinding findRestartFault(const CarState& car, bool isPowerGap) {
        if (car.start == CarStart::Unplanned) return FaultFinding{Fault::CarRestarted, car.resetReason};
        return FaultFinding{isPowerGap ? Fault::CarLostPower : Fault::None, 0};
    }

    // A car that started before the remote did is not news: a remote that wakes from
    // sleep would log the same restart each time.
    static FaultFinding findFaultOfNewCar(const CarState& car, unsigned long nowMs) {
        const bool startedUnheard = car.uptimeSeconds < nowMs / CAR_FAULT_MILLIS_PER_SECOND;
        return startedUnheard ? findRestartFault(car, false) : FaultFinding{Fault::None, 0};
    }

    // A car that was switched off never comes back, or comes back from a power-on, so a
    // silent car counts as a lost link only once it is back and did not restart.
    FaultFinding findFault(const CarState& car, unsigned long silentMs) const {
        if (hasCarRebooted(_car.uptimeSeconds, car.uptimeSeconds)) {
            return findRestartFault(car, car.start == CarStart::PowerOn && silentMs < CAR_POWER_GAP_LONGEST_MS);
        }
        if (silentMs >= LINK_SILENCE_TIMEOUT_MS) {
            return FaultFinding{Fault::LinkLost, computeCappedDetail(silentMs / CAR_FAULT_MILLIS_PER_SECOND)};
        }
        const bool isMotorCut = car.failsafeTripCount > _car.failsafeTripCount;
        return FaultFinding{isMotorCut ? Fault::CarSignalGap : Fault::None, 0};
    }

    bool _isCarKnown{false};
    CarState _car{};
    unsigned long _lastReportAtMs{0};
    unsigned long _longestSilenceMs{0};
    bool _wasCarThereAtWindowStart{false};
    bool _wasChannelBad{false};
};
