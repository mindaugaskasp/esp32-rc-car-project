#pragma once
#include <stdint.h>

// What the home screen's middle says. One layout serves all five, so the car linking
// or dropping changes a word and not the page.
enum class HomeState : uint8_t { Searching, OtherFirmware, NotArmed, Ready, LinkLost };

inline HomeState homeStateFor(bool carLinked, bool carArmed, bool carSpeaksOtherProtocol, bool carEverHeard) {
    if (carLinked) return carArmed ? HomeState::Ready : HomeState::NotArmed;
    if (carSpeaksOtherProtocol) return HomeState::OtherFirmware;
    return carEverHeard ? HomeState::LinkLost : HomeState::Searching;
}

inline bool isCarLinkedIn(HomeState state) {
    return state == HomeState::Ready || state == HomeState::NotArmed;
}
