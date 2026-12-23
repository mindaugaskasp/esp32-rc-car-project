#include <Arduino.h>
#include "app/DashboardMode.h"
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
#include "drivers/radio/RadioLinkMonitor.h"
#include "app/persistence/SettingsStore.h"
#include "ui/Screen.h"

// Transmitter entry point: bring the hardware up, join the car, then run the loop.
// Which mode is active and how modes hand off lives in app/TransmitterModeMachine.

// Channel the link operates on once the startup handshake picks it — kept so the
// loop can re-advertise it if the receiver ever falls out of sync.
static uint8_t operationalChannel = 0;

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

// Status LED: white booting, red blink with no car linked, green blink once telemetry
// is flowing, magenta blink when the car speaks another protocol version. Telemetry
// silence marking the link down is one fact, shared with the dashboard's LINK LOST
// screen — see LINK_SILENCE_TIMEOUT_MS. LED reference: docs/status-led.md.
static void updateLinkStatusLed(unsigned long now, bool telemetryReceived) {
    static unsigned long lastTelemetryMs = 0;
    if (telemetryReceived) lastTelemetryMs = now;
    const bool linkAlive = lastTelemetryMs > 0 && now - lastTelemetryMs < LINK_SILENCE_TIMEOUT_MS;

    StatusColor color = linkAlive ? StatusColor::Green : StatusColor::Red;
    if (telemetryLink.hasProtocolMismatch()) color = StatusColor::Magenta;
    blinkStatusLedOnChange(color, STATUS_BLINK_PERIOD_MS);
    updateStatusLed();
}

// If the active mode sent nothing this tick (the mode menu, where the stick drives
// navigation instead of the car), a neutral command keeps the car hearing a steady
// stream, so it can treat real silence as a lost link.
static void sendHeartbeatIfDue() {
    if (millisSinceLastSend() >= COMMAND_HEARTBEAT_INTERVAL_MS) {
        sendData(makeNeutralCommand(static_cast<uint32_t>(millis())), RECEIVER_MAC);
    }
}

static void updateLinkHealth(unsigned long now) {
    const bool telemetryReceived = pollTelemetryArrival();
    updateLinkStatusLed(now, telemetryReceived);

    // Without this the receiver can never rejoin on its own: it listens on the
    // discovery channel after a dropout. An acknowledged command proves the car is
    // still on this channel even when its telemetry is not getting back, and leaving
    // the channel then would cut off a car that is still being driven.
    const bool carHeard = telemetryReceived
        || millisSinceLastDeliveredFrame() < LINK_SILENCE_TIMEOUT_MS;
    updateChannelReadvertise(now, operationalChannel, carHeard);
}

void loop() {
    static unsigned long lastTickMs = 0;
    const unsigned long now = millis();
    if (now - lastTickMs < LOOP_INTERVAL_MS) return;
    lastTickMs = now;

    updateLinkHealth(now);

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

    // Last, so the slow panel transfer never sits between a stick read and its command.
    screen.sendQueuedFrameIfDue();
    telemetryLink.logHealthIfDue();
}
