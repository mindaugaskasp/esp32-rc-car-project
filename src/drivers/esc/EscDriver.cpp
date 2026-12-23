#include "EscDriver.h"
#include "EscLogic.h"
#include "ThrottleShapingLogic.h"
#include "config/ActuatorPwmConfig.h"
#include <config/controller/Esp32Pins.h>
#include <config/ControlConfig.h>
#include "drivers/debug/DebugLogger.h"
#include <ESP32Servo.h>

static Servo esc;

static int requestedEscMicros = ESC_NEUTRAL_MICROS;
static int currentEscMicros = ESC_NEUTRAL_MICROS;
static AutoReverseState autoReverse;
static StartKickState startKick;
static unsigned long lastUpdateAtMs = 0;

static void writeEscMicros(int micros) {
    currentEscMicros = micros;
    esc.writeMicroseconds(currentEscMicros);
    debugLogger.logEsc(currentEscMicros);
}

void initEsc() {
    esc.setTimerWidth(ACTUATOR_PWM_TIMER_BITS);
    esc.setPeriodHertz(ESC_PWM_FREQUENCY_HZ);
    esc.attach(ESC_PIN, ESC_ATTACH_MIN_MICROS, ESC_ATTACH_MAX_MICROS);
    esc.writeMicroseconds(currentEscMicros);
}

void setEscNeutral() {
    requestedEscMicros = ESC_NEUTRAL_MICROS;
    autoReverse = AutoReverseState{};
    startKick = StartKickState{};
    writeEscMicros(ESC_NEUTRAL_MICROS);
}

void setThrottleCommand(int command) {
    const int requestedMicros = computeEscMicros(command);
    if (abs(requestedMicros - requestedEscMicros) < ESC_DEADBAND_MICROS) return;
    requestedEscMicros = requestedMicros;
    updateEsc();
}

void updateEsc() {
    const unsigned long now = millis();
    const unsigned long elapsedMs = now - lastUpdateAtMs;
    lastUpdateAtMs = now;

    const int sequencedMicros = autoReverseMicros(autoReverse, requestedEscMicros, now);
    const bool isBrake = sequencedMicros < ESC_NEUTRAL_MICROS && autoReverse.nextReverseOnlyBrakes;
    const int targetMicros = startKickMicros(startKick, sequencedMicros, isBrake, now);
    const int nextMicros = rampedEscMicros(currentEscMicros, targetMicros, elapsedMs);
    if (nextMicros != currentEscMicros) writeEscMicros(nextMicros);
}
