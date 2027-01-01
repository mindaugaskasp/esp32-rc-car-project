#include <Arduino.h>
#include "config/DebugConfig.h"
#include "comm/CarFirmwareUpdate.h"
#include "comm/FirmwareVersion.h"
#include "config/LinkHealthConfig.h"
#include "config/WatchdogConfig.h"
#include "config/WifiConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/ResetReason.h"
#include "drivers/debug/SessionLog.h"
#include "drivers/debug/StatusLedDriver.h"
#include "drivers/servo/ServoDriver.h"
#include "drivers/esc/EscDriver.h"
#include "drivers/pwm/ActuatorPwmDriver.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "drivers/radio/RadioLinkMonitor.h"
#include "drivers/radio/RetainedLinkChannel.h"
#include "drivers/update/FirmwareRollback.h"
#include "drivers/watchdog/LoopWatchdog.h"
#include "comm/ChannelScanner.h"
#include "comm/ChannelAdvertiser.h"
#include "comm/VehicleCommandReceiver.h"

// Status LED: white while booting, red blink once running but with no transmitter
// linked, green blink once commands are flowing, magenta blink when the transmitter
// speaks another protocol version. See docs/status-led.md.
static StatusColor getLinkStatusColor() {
    if (vehicleCommandReceiver.hasProtocolMismatch()) return StatusColor::Magenta;
    return vehicleCommandReceiver.isLinkAlive() ? StatusColor::Green : StatusColor::Red;
}

// The ESC and servo pins are undriven inputs until these run, and a powered ESC
// reads a floating signal line as an undefined pulse width — next to a motor's
// switching noise that can be read as throttle. Every millisecond spent elsewhere
// first is a millisecond the car can move on its own after a reset, so this runs
// before Serial, the LED, or anything else that can block.
static bool holdActuatorsSafe() {
    const bool servoStarted = initServo();
    const bool escStarted = initEsc();
    return servoStarted && escStarted;
}

static void logActuatorOutputs(bool actuatorsStarted) {
    if (!actuatorsStarted) debugLogger.log("[PWM] Servo or ESC output failed to start");
    debugLogger.logf("[PWM] Servo pulse %lu us, ESC pulse %lu us",
                     static_cast<unsigned long>(readActuatorPulseMicros(ActuatorPwmOutput::Servo)),
                     static_cast<unsigned long>(readActuatorPulseMicros(ActuatorPwmOutput::Esc)));
}

static void initCarHardware(bool actuatorsStarted) {
    Serial.setTxBufferSize(SERIAL_TRANSMIT_BUFFER_BYTES);
    Serial.begin(BAUD_RATE);
    // Gives a serial monitor time to connect. Skipped after a crash or brownout, when
    // nobody is attaching one and the car is waiting to be driven again.
    if (!wasResetUnplanned()) delay(SERIAL_MONITOR_CONNECT_MS);

    // Before any log line of this boot, so the lines that led up to the reset are
    // printed ahead of the ones that follow it.
    initSessionLog();
    dumpRetainedSessionLog();

    initStatusLed();
    setStatusLed(StatusColor::White);
    logFirmwareStart("RC car");
    printMacAddress();

    initBatteryMonitor();
    logActuatorOutputs(actuatorsStarted);
}

// After a crash or brownout the transmitter is still on the channel the link was
// using, so the car goes straight back to it. After any other start it looks on that
// channel and the rendezvous channel in turn. Only a car that has never been linked
// has nowhere else to look: it camps on the rendezvous channel until the transmitter
// announces its own, blocking (the vehicle stays neutral throughout).
static void joinTransmitterChannel() {
    initEspNow();
    blinkStatusLed(StatusColor::Red, STATUS_BLINK_PERIOD_MS); // running; no transmitter link yet

    const uint8_t lastChannel = getRetainedLinkChannel();
    const uint8_t advertisedChannel = lastChannel != 0 ? 0 : waitForChannelAdvertisement(TRANSMITTER_MAC);
    addPeer(TRANSMITTER_MAC);
    capturePeerSignalStrength(TRANSMITTER_MAC);
    if (lastChannel == 0) {
        vehicleCommandReceiver.beginAfterAdvertisement(advertisedChannel);
    } else if (wasResetUnplanned()) {
        vehicleCommandReceiver.beginOnRetainedChannel(lastChannel);
    } else {
        vehicleCommandReceiver.beginSearchingFromLastChannel(lastChannel);
    }
    debugLogger.log("Receiver ready and waiting for ESP-NOW packets");
}

void setup() {
    const bool actuatorsStarted = holdActuatorsSafe();
    startFirmwareProbation();
    initCarHardware(actuatorsStarted);
    joinTransmitterChannel();
    initLoopWatchdog(CAR_LOOP_WATCHDOG_SECONDS); // last: a car never linked before blocks above until the transmitter appears
}

void loop() {
    feedLoopWatchdog();
    vehicleCommandReceiver.waitForPacketOrTick();
    updateBatteryMonitor();
    vehicleCommandReceiver.update();
    updateEsc();
    if (vehicleCommandReceiver.isFirmwareUpdateRequested()) runCarFirmwareUpdateUntilRestart();

    blinkStatusLedOnChange(getLinkStatusColor(), STATUS_BLINK_PERIOD_MS);
    updateStatusLed();
}
