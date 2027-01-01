#include "FaultsMode.h"
#include "drivers/debug/FaultLog.h"
#include "ui/FaultScreen.h"

FaultsMode faultsMode;

void FaultsMode::begin() {
    showList(0);
}

void FaultsMode::showList(int8_t cursor) {
    _history = getFaultHistory();
    if (_history.count == 0) {
        _view = View::Empty;
        faultScreen.showEmpty();
        return;
    }
    for (int index = 0; index < _history.count; index++) {
        const FaultRecord& record = _history.records[index];
        formatSessionsAgo(getSessionsAgo(_history, record), _values[index], sizeof(_values[index]));
        _rows[index] = MenuRow{getFaultLabel(record.fault), _values[index], true};
    }
    _view = View::List;
    _list.openPage("FAULTS", _rows, static_cast<int8_t>(_history.count), cursor);
}

void FaultsMode::updateDetail(NavigationGesture gesture) {
    if (gesture == NavigationGesture::LongPress) showList(_list.getCursor());
    if (gesture != NavigationGesture::DoubleTap) return;
    clearFaults();
    showList(0);
}

void FaultsMode::update(int joystickY, NavigationGesture gesture) {
    if (_view == View::Detail) {
        updateDetail(gesture);
        return;
    }
    if (_view == View::Empty) {
        if (gesture == NavigationGesture::LongPress) requestExit();
        return;
    }
    const ModeSelectMenu::Result result = _list.update(joystickY, gesture);
    if (result == ModeSelectMenu::Result::Exit) requestExit();
    if (result != ModeSelectMenu::Result::Selected) return;
    _view = View::Detail;
    const FaultRecord& chosen = _history.records[_list.getCursor()];
    faultScreen.showDetail(chosen, getSessionsAgo(_history, chosen));
}
