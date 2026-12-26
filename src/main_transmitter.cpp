#include <Arduino.h>
#include "app/DashboardMode.h"
#include "app/StartupChannelHandshake.h"
#include "app/TransmitterModeMachine.h"
#include "comm/ChannelScanner.h"
#include "comm/ChannelSync.h"
#include "comm/DataTypes.h"
#include "comm/LinkModeController.h"
#include "comm/RemoteLinkLog.h"
#include "comm/TelemetryLink.h"
#include "comm/VehicleCommandSender.h"
#include "config/DebugConfig.h"
#include "config/LinkHealthConfig.h"
#include "config/WatchdogConfig.h"
#include "config/WifiConfig.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/controls/DebugModeSwitch.h"
#include "drivers/controls/NavigationInput.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/debug/SessionLog.h"
#include "drivers/debug/StatusLedDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include "drivers/radio/RetainedLinkChannel.h"
#include "drivers/update/FirmwareRollback.h"
#include "drivers/watchdog/LoopWatchdog.h"
#include "app/persistence/SettingsStore.h"
#include "ui/BootScreen.h"
#include "ui/Screen.h"

// Transmitter entry point: bring the hardware up, join the car, then run the loop.
// Which mode is active and how modes hand off lives in app/TransmitterModeMachine.

// Channel the link operates on once the startup handshake picks it — kept so the
// loop can re-advertise it if the receiver ever falls out of sync.
static uint8_t operationalChannel = 0;

// Loop cadence. The loop body runs at most once per interval and sleeps a single
// scheduler tick in between, so the framework's WiFi/ESP-NOW background tasks and
// any pending telemetry are serviced promptly. Target cycle stays in the 20-50ms window.
static constexpr unsigned long LOOP_INTERVAL_MS = 20;

static constexpr int BOOT_PERCENT_FULL = 100;

static void initRemoteHardware() {
    Serial.setTxBufferSize(SERIAL_TRANSMIT_BUFFER_BYTES);
    Serial.begin(BAUD_RATE);
    delay(SERIAL_MONITOR_CONNECT_MS);  // also lets the RMT/USB settle so the first WS2812 write below isn't dropped

    // Before any log line of this boot, so the lines that led up to the reset are
    // printed ahead of the ones that follow it.
    initSessionLog();
    dumpRetainedSessionLog();
    debugLogger.logBoot("RC remote");

    initStatusLed();
    setStatusLed(StatusColor::White);  // solid white through setup(); stays lit if setup() stalls

    initSettingsStore();  // before anything reads a tuned value
    initNavigationInput();
    initDebugModeSwitch();
    initBatteryMonitor();
    screen.begin();  // shows the boot screen
}

static void startRadioLinkToCar() {
    initEspNow();
    addPeer(RECEIVER_MAC);
}

// After a crash or brownout the car is still on the channel the link was using, so
// the remote goes straight back to it. After any other start the car may still be
// visiting that channel (LINK_LAST_CHANNEL_HOLD_MS), so the remote calls it there.
static bool rejoinCarOnLastChannel(uint8_t lastChannel) {
    if (lastChannel == 0) return false;
    startRadioLinkToCar();
    if (wasResetUnplanned()) {
        bootScreen.show("Rejoining the car", BOOT_PERCENT_FULL);
        return true;
    }
    if (isCarAnsweringOnLastChannel(lastChannel)) return true;
    stopEspNow();
    return false;
}

// With no car on the last channel the remote scans for the quietest one and
// advertises it. The scan MUST run with no ESP-NOW session: an active one makes it
// return 0 APs on every channel.
static uint8_t chooseOperationalChannel() {
    const uint8_t lastChannel = retainedLinkChannel();
    if (rejoinCarOnLastChannel(lastChannel)) return lastChannel;

    const ChannelScanResult scanResult = scanForQuietestChannel();
    startRadioLinkToCar();
    advertiseChannelAtStartup(scanResult);
    return scanResult.bestChannel;
}

static void joinCar() {
    operationalChannel = chooseOperationalChannel();
    applyWifiChannel(operationalChannel);
    retainLinkChannel(operationalChannel);
    debugLogger.logf("[SCAN] Operating on channel %d", operationalChannel);

    capturePeerSignalStrength(RECEIVER_MAC);
    printMacAddress();

    sendVehicleCommand(makeNeutralCommand());
}

static void startLinkServices() {
    telemetryLink.begin();
    linkModeController.begin(ESP_NOW_LONG_RANGE);
    debugLogger.log("RC Remote ready");
    dashboardMode.show();
    blinkStatusLed(StatusColor::Red, STATUS_BLINK_PERIOD_MS);  // running; no car heard yet
}

void setup() {
    startFirmwareProbation();
    initRemoteHardware();
    joinCar();
    startLinkServices();
    initLoopWatchdog(REMOTE_LOOP_WATCHDOG_SECONDS); // last: the channel scan and boot advertisement above block for seconds
}

// Status LED: white booting, red blink with no car linked, green blink once telemetry
// is flowing, magenta blink when the car speaks another protocol version. Telemetry
// silence marking the link down is one fact, shared with the dashboard's LINK LOST
// screen — see LINK_SILENCE_TIMEOUT_MS. LED reference: docs/status-led.md.
static void updateLinkStatusLed() {
    StatusColor color = telemetryLink.isCarLinked() ? StatusColor::Green : StatusColor::Red;
    if (telemetryLink.hasProtocolMismatch()) color = StatusColor::Magenta;
    blinkStatusLedOnChange(color, STATUS_BLINK_PERIOD_MS);
    updateStatusLed();
}

// If the active mode sent nothing this tick (the mode menu, where the stick drives
// navigation instead of the car), a neutral command keeps the car hearing a steady
// stream, so it can treat real silence as a lost link.
static void sendHeartbeatIfDue() {
    if (isCarFirmwareUpdateUnderway()) return;
    if (millisSinceLastVehicleCommand() >= COMMAND_HEARTBEAT_INTERVAL_MS) {
        sendVehicleCommand(makeNeutralCommand());
    }
}

static void updateLinkHealth(unsigned long now) {
    const bool telemetryReceived = telemetryLink.process();
    updateLinkStatusLed();
    if (isCarFirmwareUpdateUnderway()) return;

    // Without this the receiver can never rejoin on its own: it listens on the
    // discovery channel after a dropout. An acknowledged command proves the car is
    // still on this channel even when its telemetry is not getting back, and leaving
    // the channel then would cut off a car that is still being driven.
    const bool carHeard = telemetryReceived
        || millisSinceLastDeliveredFrame() < LINK_SILENCE_TIMEOUT_MS;
    updateChannelReadvertise(now, operationalChannel, carHeard);
}

void loop() {
    feedLoopWatchdog();
    static unsigned long lastTickMs = 0;
    const unsigned long now = millis();
    if (now - lastTickMs < LOOP_INTERVAL_MS) {
        // One scheduler tick (1 ms) asleep instead of spinning: the stick is read no
        // later than a millisecond after it is due, and the core idles in between.
        vTaskDelay(1);
        return;
    }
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
    remoteLinkLog.update(now);
}
