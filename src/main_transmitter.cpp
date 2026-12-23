#include <Arduino.h>
#include "app/DashboardMode.h"
#include "app/SessionTracker.h"
#include "app/TransmitterModeMachine.h"
#include "comm/ChannelScanner.h"
#include "comm/ChannelSync.h"
#include "comm/DataTypes.h"
#include "comm/LinkModeController.h"
#include "comm/TelemetryLink.h"
#include "config/DebugConfig.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/controls/DebugModeSwitch.h"
#include "drivers/controls/NavigationInput.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/SessionLog.h"
#include "drivers/debug/StatusLedDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "app/persistence/SettingsStore.h"
#include "ui/Screen.h"

// Transmitter entry point: bring the hardware up, join the car, then run the loop.
// Which mode is active and how modes hand off lives in app/TransmitterModeMachine.

// Channel the link operates on once the startup handshake picks it — kept so the
// loop can re-advertise it if the receiver ever falls out of sync.
static uint8_t operationalChannel = 0;

// Status LED: white booting, red blink once running but with no car linked yet,
// green blink once telemetry is flowing. See docs/status-led.md.
static constexpr uint16_t STATUS_BLINK_PERIOD_MS = 250;

// Keep-alive cadence: if a mode sent nothing this recently (idle stick, or the
// mode menu where the Y axis drives navigation instead of the car), the loop
// emits a neutral command so the receiver keeps hearing a steady frame. That
// lets the receiver treat true silence as a lost link (triggering channel
// resync) rather than mistaking an idle pause for a disconnect.
static constexpr unsigned long HEARTBEAT_INTERVAL_MS = 300;

// Non-blocking loop cadence. The loop body runs at most once per interval and
// returns immediately in between (no delay()), so the framework's WiFi/ESP-NOW
// background tasks and any pending telemetry are serviced promptly instead of
// the loop sitting blocked. Target cycle stays in the 20-50ms window.
static constexpr unsigned long LOOP_INTERVAL_MS = 20;

static void initRemoteHardware() {
    Serial.begin(BAUD_RATE);
    delay(500);  // also lets the RMT/USB settle so the first WS2812 write below isn't dropped

    // Before any log line of this boot: recover what the previous session left in
    // RTC memory and print it, so a reset triggered by plugging in the monitor
    // surrenders the evidence rather than destroying it.
    initSessionLog();
    dumpRetainedSessionLog();

    initStatusLed();
    setStatusLed(StatusColor::White);  // solid white through setup(); stays lit if setup() stalls

    initSettingsStore();  // before anything reads a tuned value
    initNavigationInput();
    initDebugModeSwitch();
    initBatteryMonitor();
    screen.begin();  // shows "Initializing..."
}

// Picks the operational channel and tells the car about it. The scan MUST run
// before ESP-NOW is initialised — an active ESP-NOW session makes it return 0 APs
// on every channel.
static void joinCarOnBestChannel() {
    screen.showStartup("Scanning WiFi...");
    const ChannelScanResult scanResult = scanChannel();

    screen.showStartup("Starting WiFi...");
    initEspNow();

    broadcastChannelToReceiver(scanResult);
    applyWifiChannel(scanResult.bestChannel);
    operationalChannel = scanResult.bestChannel;

    screen.showStartup("Registering peer...");
    addPeer(RECEIVER_MAC);
    printMacAddress();

    screen.showStartup("Sending probe...");
    sendData(makeNeutralCommand(static_cast<uint32_t>(millis())), RECEIVER_MAC);
}

static void startLinkServices() {
    telemetryLink.begin();
    linkModeController.begin(ESP_NOW_LONG_RANGE);
    sessionTracker.begin();
    debugLogger.log("RC Remote ready");
    screen.showStartup("Waiting for car...");
    dashboardMode.markSetupComplete();
    blinkStatusLed(StatusColor::Red, STATUS_BLINK_PERIOD_MS);  // running; no car heard yet
}

void setup() {
    initRemoteHardware();
    joinCarOnBestChannel();
    startLinkServices();
}

// Telemetry arriving is the transmitter's only proof the car is reachable; it
// drives both the status LED and the re-advertise fallback.
static bool pollTelemetryArrival() {
    static uint32_t lastTelemetryCount = 0;
    const uint32_t telemetryCount = telemetryLink.getReceivedCount();
    const bool received = telemetryCount != lastTelemetryCount;
    lastTelemetryCount = telemetryCount;
    return received;
}

// Telemetry silence marking the link down is one fact, shared with the dashboard's
// LINK LOST screen so the light and the screen can never disagree — see
// LINK_SILENCE_TIMEOUT_MS in config/LinkHealthConfig.h.
static void updateLinkStatusLed(unsigned long now, bool telemetryReceived) {
    static unsigned long lastTelemetryMs = 0;
    if (telemetryReceived) lastTelemetryMs = now;
    const bool linkAlive = lastTelemetryMs > 0 && now - lastTelemetryMs < LINK_SILENCE_TIMEOUT_MS;

    // Re-arm only on a state flip, otherwise the blink phase resets every tick.
    static bool lastLinkAlive = false;
    if (linkAlive != lastLinkAlive) {
        lastLinkAlive = linkAlive;
        blinkStatusLed(linkAlive ? StatusColor::Green : StatusColor::Red, STATUS_BLINK_PERIOD_MS);
    }
    updateStatusLed();
}

static void sendHeartbeatIfDue() {
    if (millisSinceLastSend() >= HEARTBEAT_INTERVAL_MS) {
        sendData(makeNeutralCommand(static_cast<uint32_t>(millis())), RECEIVER_MAC);
    }
}

void loop() {
    static unsigned long lastTickMs = 0;
    const unsigned long now = millis();
    if (now - lastTickMs < LOOP_INTERVAL_MS) return;
    lastTickMs = now;

    const bool telemetryReceived = pollTelemetryArrival();
    updateLinkStatusLed(now, telemetryReceived);

    // Without this the receiver can never rejoin on its own: it listens on the
    // discovery channel after a dropout, but the transmitter only advertised once
    // at boot, so recovery used to require rebooting the transmitter.
    updateChannelReadvertise(now, operationalChannel, telemetryReceived);

    updateBatteryMonitor();
    debugLogger.logRemoteBatteryVoltage(getBatteryVoltage());

    // Advance the PHY-switch handshake every tick, regardless of the active mode:
    // a switch requested from the Link Mode screen must keep negotiating (and the
    // revert-to-Standard safety net keep running) after the user returns to driving.
    linkModeController.update(now);

    // Sampled once per tick and handed down, so every mode reads the same gesture
    // stream and none can steal a press edge from another.
    updateNavigationInput();
    updateTransmitterMode(currentNavigationGesture());

    sendHeartbeatIfDue();
}
