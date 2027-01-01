#pragma once
#include "app/SettingScreen.h"
#include "drivers/debug/FaultLogLogic.h"
#include "ui/ModeSelectMenu.h"
#include "ui/TimeTextLogic.h"

// Lists the remote's faults, newest first. A right swipe opens one with its explanation,
// where a double tap clears the whole list.
class FaultsMode final : public SettingScreen {
public:
    void begin() override;
    void update(int joystickY, NavigationGesture gesture) override;

private:
    void showList(int8_t cursor);
    void updateDetail(NavigationGesture gesture);

    enum class View : uint8_t { Empty, List, Detail };
    View _view = View::Empty;
    FaultHistory _history{}; // as it was when the list opened: a new fault would shift the rows
    ModeSelectMenu _list;
    MenuRow _rows[FAULT_KEPT_COUNT]{};
    char _values[FAULT_KEPT_COUNT][SESSIONS_AGO_TEXT_SIZE]{};
};

extern FaultsMode faultsMode;
