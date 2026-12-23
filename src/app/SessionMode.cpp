#include "SessionMode.h"
#include "app/SessionTracker.h"
#include "ui/SessionScreen.h"

SessionMode sessionMode;

void SessionMode::begin() {
    _view = View::Stats;
    _needsRedraw = true;
    _wantsExit = false;
}

void SessionMode::draw() {
    if (_view == View::Stats) {
        sessionScreen.showStats(sessionTracker.stats());
    } else {
        sessionScreen.showGraph(sessionTracker.history(), sessionTracker.stats().maxSpeedKmh);
    }
}

void SessionMode::update(NavigationGesture gesture) {
    if (_needsRedraw) {
        draw();
        _needsRedraw = false;
    }

    if (_view == View::Stats) {
        updateStatsView(gesture);
        return;
    }
    if (gesture == NavigationGesture::LongPress) { // graph page backs out one level, to the stats page
        _view = View::Stats;
        _needsRedraw = true;
    }
}

void SessionMode::updateStatsView(NavigationGesture gesture) {
    switch (gesture) {
        case NavigationGesture::Tap:
            _view = View::Graph;
            _needsRedraw = true;
            break;
        case NavigationGesture::DoubleTap:
            sessionTracker.begin();
            _needsRedraw = true;
            break;
        case NavigationGesture::LongPress:
            _wantsExit = true;
            break;
        case NavigationGesture::None:
            break;
    }
}

bool SessionMode::wantsExit() {
    bool result = _wantsExit;
    _wantsExit = false;
    return result;
}
