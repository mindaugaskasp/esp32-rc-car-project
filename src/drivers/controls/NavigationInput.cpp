#include "NavigationInput.h"
#include "config/DebugConfig.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"
#include "drivers/debug/DebugLogger.h"
#include <Arduino.h>

static NavigationGestureState gestureState{};
static NavigationGesture tickGesture = NavigationGesture::None;
static bool loggedPressed = false;

static const char* getGestureName(NavigationGesture gesture) {
    switch (gesture) {
        case NavigationGesture::Tap: return "TAP";
        case NavigationGesture::DoubleTap: return "DOUBLE TAP";
        case NavigationGesture::LongPress: return "LONG PRESS";
        case NavigationGesture::SwipeRight: return "SWIPE RIGHT";
        case NavigationGesture::SwipeLeft: return "SWIPE LEFT";
        case NavigationGesture::None: break;
    }
    return "";
}

// Both halves matter on a bench: the edge is when the contact actually moved, the
// gesture is what the firmware decided to act on, and a tap is deliberately
// reported later than its own release.
static void logNavigationActivity(bool pressed, NavigationGesture gesture) {
    if (!DEBUG_NAVIGATION_TO_SERIAL) return;
    if (pressed != loggedPressed) {
        loggedPressed = pressed;
        debugLogger.logSamplef("[NAV] button %s", pressed ? "PRESSED" : "released");
    }
    if (gesture != NavigationGesture::None) {
        debugLogger.logSamplef("[NAV] gesture: %s", getGestureName(gesture));
    }
}

void initNavigationInput() {
    initButton(STEERING_SW_PIN);
    gestureState = NavigationGestureState{};
    tickGesture = NavigationGesture::None;
    loggedPressed = false;
}

void dropPendingGesture() {
    gestureState = NavigationGestureState{};
    tickGesture = NavigationGesture::None;
}

bool isNavigationButtonPressed() {
    return readButton(STEERING_SW_PIN);
}

void updateNavigationInput() {
    const bool pressed = isNavigationButtonPressed();
    tickGesture = updateNavigationGesture(gestureState, pressed, millis());
    logNavigationActivity(pressed, tickGesture);
}

NavigationGesture getCurrentNavigationGesture() {
    return tickGesture;
}
