#include "InfoMode.h"
#include "app/persistence/UsageLog.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/storage/ChipSpaceDriver.h"
#include "drivers/temperature/ChipTemperatureDriver.h"
#include <Arduino.h>

InfoMode infoMode;

void InfoMode::begin() {
    _page = InfoPage::OnTime;
    show();
}

void InfoMode::show() {
    _shownAtMs = millis();
    char mac[MAC_STRING_BUFFER_SIZE];
    formatOwnMac(mac);
    infoScreen.show(_page, buildCurrentUsage(), ChipInfo{readChipCelsius(), mac, readChipSpace()});
}

void InfoMode::update(int, NavigationGesture gesture) {
    if (gesture == NavigationGesture::LongPress) requestExit();
    const bool turnsPage = gesture == NavigationGesture::Tap;
    if (turnsPage) _page = getNextInfoPage(_page);
    if (turnsPage || millis() - _shownAtMs >= REPAINT_INTERVAL_MS) show();
}
