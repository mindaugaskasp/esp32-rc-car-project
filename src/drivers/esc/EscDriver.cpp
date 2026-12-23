#include "EscDriver.h"
#include "EscLogic.h"
#include "config/ActuatorPwmConfig.h"
#include <config/controller/Esp32Pins.h>
#include <config/ControlConfig.h>
#include "drivers/debug/DebugLogger.h"
#include <ESP32Servo.h>

static Servo esc;

static int currentEscMicros = ESC_NEUTRAL_MICROS;

void initEsc() {
    esc.setTimerWidth(ACTUATOR_PWM_TIMER_BITS);
    esc.setPeriodHertz(ESC_PWM_FREQUENCY_HZ);
    esc.attach(ESC_PIN, ESC_ATTACH_MIN_MICROS, ESC_ATTACH_MAX_MICROS);
    esc.writeMicroseconds(currentEscMicros);
}

void setEscNeutral() {
    currentEscMicros = ESC_NEUTRAL_MICROS;
    esc.writeMicroseconds(currentEscMicros);
    debugLogger.logEsc(currentEscMicros);
}

void setThrottleCommand(int command) {
    const int targetMicros = computeEscMicros(command);
    if (abs(targetMicros - currentEscMicros) < ESC_DEADBAND_MICROS) return;
    currentEscMicros = targetMicros;
    esc.writeMicroseconds(currentEscMicros);
    debugLogger.logEsc(currentEscMicros);
}