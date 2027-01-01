#include <Arduino.h>
#include "app/CarLinkStartup.h"
#include "app/IdleSleep.h"
#include "app/TransmitterModeMachine.h"
#include "comm/CarFaultLog.h"
#include "comm/ChannelSync.h"
#include "comm/DataTypes.h"
#include "comm/FirmwareVersion.h"
#include "comm/LinkModeController.h"
#include "comm/RemoteLinkLog.h"
#include "comm/TelemetryLink.h"
#include "comm/VehicleCommandSender.h"
#include "config/DebugConfig.h"
#include "config/LinkHealthConfig.h"
#include "config/WatchdogConfig.h"
#include "config/WifiConfig.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/controls/NavigationInput.h"
#include "drivers/controls/StickInput.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/SessionLog.h"
#include "drivers/debug/StatusLedDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include "drivers/update/FirmwareRollback.h"
#include "drivers/watchdog/LoopWatchdog.h"
#include "app/persistence/RecordKeeper.h"
#include "app/persistence/SettingsStore.h"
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

static void initRemoteHardware() {
    Serial.setTxBufferSize(SERIAL_TRANSMIT_BUFFER_BYTES);
    Serial.begin(BAUD_RATE);
    delay(SERIAL_MONITOR_CONNECT_MS);  // also lets the RMT/USB settle so the first WS2812 write below isn't dropped

    // Before any log line of this boot, so the lines that led up to the reset are
    // printed ahead of the ones that follow it.
    initSessionLog();
    dumpRetainedSessionLog();
    logFirmwareStart("RC remote");

    initStatusLed();
    setStatusLed(StatusColor::White);  // solid white through setup(); stays lit if setup() stalls

    initRecords();  // before anything reads a tuned value
    initNavigationInput();
    initDriveModeButton();
    initBatteryMonitor();
    screen.begin();  // shows the boot screen
}

static void startLinkServices() {
    telemetryLink.begin();
    linkModeController.begin(ESP_NOW_LONG_RANGE);
    debugLogger.log("RC Remote ready");
    enterFirstTransmitterMode();
    blinkStatusLed(StatusColor::Red, STATUS_BLINK_PERIOD_MS);  // running; no car heard yet
}

void setup() {
    startFirmwareProbation();
    initRemoteHardware();
    operationalChannel = joinCar();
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
    if (getMillisSinceLastVehicleCommand() >= COMMAND_HEARTBEAT_INTERVAL_MS) {
        sendVehicleCommand(buildNeutralCommand());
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
        || getMillisSinceLastDeliveredFrame() < LINK_SILENCE_TIMEOUT_MS;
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
    updateTransmitterMode(getCurrentNavigationGesture());
    updateIdleSleep(getCurrentNavigationGesture(), mayRemoteSleep(), getActiveSettings());

    sendHeartbeatIfDue();
    updateRecords(isCarBeingDriven());

    // Last, so the slow panel transfer never sits between a stick read and its command.
    screen.sendQueuedFrameIfDue();
    remoteLinkLog.update(now);
    carFaultLog.update(now);
}
