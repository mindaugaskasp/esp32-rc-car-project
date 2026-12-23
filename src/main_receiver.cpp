#include <Arduino.h>
#include "config/DebugConfig.h"
#include "comm/CarFirmwareUpdate.h"
#include "config/LinkHealthConfig.h"
#include "config/WifiConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/SessionLog.h"
#include "drivers/debug/StatusLedDriver.h"
#include "drivers/servo/ServoDriver.h"
#include "drivers/esc/EscDriver.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include "drivers/update/FirmwareRollback.h"
#include "drivers/watchdog/LoopWatchdog.h"
#include "comm/ChannelScanner.h"
#include "comm/ChannelAdvertiser.h"
#include "comm/VehicleCommandReceiver.h"

// Status LED: white while booting, red blink once running but with no transmitter
// linked, green blink once commands are flowing, magenta blink when the transmitter
// speaks another protocol version. See docs/status-led.md.
static StatusColor linkStatusColor() {
    if (vehicleCommandReceiver.hasProtocolMismatch()) return StatusColor::Magenta;
    return vehicleCommandReceiver.isLinkAlive() ? StatusColor::Green : StatusColor::Red;
}

// The ESC and servo pins are undriven inputs until these run, and a powered ESC
// reads a floating signal line as an undefined pulse width — next to a motor's
// switching noise that can be read as throttle. Every millisecond spent elsewhere
// first is a millisecond the car can move on its own after a reset, so this runs
// before Serial, the LED, or anything else that can block.
static void holdActuatorsSafe() {
    initServo();
    initEsc();
}

static void initCarHardware() {
    Serial.setTxBufferSize(SERIAL_TRANSMIT_BUFFER_BYTES);
    Serial.begin(BAUD_RATE);
    delay(500); // Wait for serial monitor to connect

    // Before any log line of this boot: recover what the previous session left in
    // RTC memory and print it, so a reset triggered by plugging in the monitor
    // surrenders the evidence rather than destroying it.
    initSessionLog();
    dumpRetainedSessionLog();

    initStatusLed();
    setStatusLed(StatusColor::White);
    debugLogger.log("RC Car Starting...");
    printMacAddress();

    initBatteryMonitor();
    debugLogger.log("Servo, ESC, and battery monitor initialized");
}

// Camps on the rendezvous channel until the transmitter announces its own. Blocks
// (the vehicle stays neutral throughout) rather than inventing a fallback channel
// that the transmitter has no reason to be listening on.
static void joinTransmitterChannel() {
    initEspNow();
    blinkStatusLed(StatusColor::Red, STATUS_BLINK_PERIOD_MS); // running; no transmitter link yet

    applyWifiChannel(waitForChannelAdvertisement(TRANSMITTER_MAC));
    addPeer(TRANSMITTER_MAC);
    capturePeerSignalStrength(TRANSMITTER_MAC);
    vehicleCommandReceiver.begin();
    debugLogger.log("Receiver ready and waiting for ESP-NOW packets");
}

void setup() {
    holdActuatorsSafe();
    startFirmwareProbation();
    initCarHardware();
    joinTransmitterChannel();
    initLoopWatchdog(); // last: waiting for the transmitter above may block for minutes
}

void loop() {
    feedLoopWatchdog();
    updateBatteryMonitor();
    vehicleCommandReceiver.update();
    if (vehicleCommandReceiver.firmwareUpdateRequested()) runCarFirmwareUpdateUntilRestart();

    blinkStatusLedOnChange(linkStatusColor(), STATUS_BLINK_PERIOD_MS);
    updateStatusLed();
}
