#include <Arduino.h>
#include "config/DebugConfig.h"
#include "config/WifiConfig.h"
#include "drivers/debug/DebugLogger.h"
#include "drivers/debug/SessionLog.h"
#include "drivers/debug/StatusLedDriver.h"
#include "drivers/servo/ServoDriver.h"
#include "drivers/esc/EscDriver.h"
#include "drivers/hall/HallSensorDriver.h"
#include "drivers/battery/BatteryMonitorDriver.h"
#include "drivers/radio/EspNowDriver.h"
#include "comm/ChannelScanner.h"
#include "comm/ChannelAdvertiser.h"
#include "comm/VehicleCommandReceiver.h"

// Status LED: white while booting, red blink once running but with no transmitter
// linked, green blink once commands are flowing. See docs/status-led.md.
static constexpr uint16_t STATUS_BLINK_PERIOD_MS = 250;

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

    initHallSensor();
    initBatteryMonitor();
    debugLogger.log("Servo, ESC, Hall sensor, and battery monitor initialized");
}

// Camps on the rendezvous channel until the transmitter announces its own. Blocks
// (the vehicle stays neutral throughout) rather than inventing a fallback channel
// that the transmitter has no reason to be listening on.
static void joinTransmitterChannel() {
    initEspNow();
    blinkStatusLed(StatusColor::Red, STATUS_BLINK_PERIOD_MS); // running; no transmitter link yet

    applyWifiChannel(waitForChannelAdvertisement(TRANSMITTER_MAC));
    addPeer(TRANSMITTER_MAC);
    vehicleCommandReceiver.begin();
    // The "link established" servo twitch fires on the first real command in
    // VehicleCommandReceiver, not here — channel sync alone isn't a confirmed link.
    debugLogger.log("Receiver ready and waiting for ESP-NOW packets");
}

void setup() {
    holdActuatorsSafe();
    initCarHardware();
    joinTransmitterChannel();
}

void loop() {
    updateHallSensor();
    updateBatteryMonitor();
    vehicleCommandReceiver.update();

    // Re-arm the blink only when the link state flips, so the phase isn't reset
    // every tick (which would hold the LED on a single colour).
    static bool lastLinkAlive = false;
    const bool linkAlive = vehicleCommandReceiver.isLinkAlive();
    if (linkAlive != lastLinkAlive) {
        lastLinkAlive = linkAlive;
        blinkStatusLed(linkAlive ? StatusColor::Green : StatusColor::Red, STATUS_BLINK_PERIOD_MS);
    }
    updateStatusLed();

    // Bench aid, off by default; enable DEBUG_HALL_TO_SERIAL to verify the sensor
    // by spinning the wheel by hand. Self-gated and rate-limited inside the logger.
    debugLogger.logHallRpm(getMotorRpm());
}
