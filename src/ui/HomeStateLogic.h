#pragma once
#include <stdint.h>

// What the home screen's middle says. One layout serves all five, so the car linking
// or dropping changes a word and not the page.
enum class HomeState : uint8_t { Searching, Incompatible, NotArmed, Ready, LinkLost };

inline HomeState getHomeStateFor(bool carLinked, bool carArmed, bool carSpeaksOtherProtocol, bool carEverHeard) {
    if (carLinked) return carArmed ? HomeState::Ready : HomeState::NotArmed;
    if (carSpeaksOtherProtocol) return HomeState::Incompatible;
    return carEverHeard ? HomeState::LinkLost : HomeState::Searching;
}

inline bool isCarLinkedIn(HomeState state) {
    return state == HomeState::Ready || state == HomeState::NotArmed;
}

enum class BatteryToCharge : uint8_t { None, Car, Remote, Both };

// The car's reading is only current while it is linked, so a stale low is not shown.
inline BatteryToCharge getBatteryToCharge(HomeState state, bool carBatteryLow, bool remoteBatteryLow) {
    const bool carNeedsCharge = isCarLinkedIn(state) && carBatteryLow;
    if (carNeedsCharge && remoteBatteryLow) return BatteryToCharge::Both;
    if (carNeedsCharge) return BatteryToCharge::Car;
    return remoteBatteryLow ? BatteryToCharge::Remote : BatteryToCharge::None;
}
