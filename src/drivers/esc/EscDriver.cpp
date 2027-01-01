#include "EscDriver.h"
#include "EscLogic.h"
#include "ThrottleShapingLogic.h"
#include <config/controller/Esp32Pins.h>
#include <config/ControlConfig.h>
#include "drivers/debug/DebugLogger.h"
#include "drivers/pwm/ActuatorPwmDriver.h"
#include <Arduino.h>

static int requestedEscMicros = ESC_NEUTRAL_MICROS;
static int currentEscMicros = ESC_NEUTRAL_MICROS;
static ThrottleShapingState shaping;

static void writeEscMicros(int micros) {
    currentEscMicros = micros;
    setActuatorPulseMicros(ActuatorPwmOutput::Esc, static_cast<uint32_t>(currentEscMicros));
    debugLogger.logEsc(currentEscMicros);
}

bool initEsc() {
    return initActuatorPwm(ActuatorPwmOutput::Esc, ESC_PIN, ESC_PWM_FREQUENCY_HZ,
                           static_cast<uint32_t>(currentEscMicros));
}

void setEscNeutral() {
    requestedEscMicros = ESC_NEUTRAL_MICROS;
    writeEscMicros(ESC_NEUTRAL_MICROS);
}

void setThrottleCommand(int command) {
    const int requestedMicros = computeEscMicros(command);
    if (!isEscRequestChangeSignificant(requestedMicros, requestedEscMicros)) return;
    requestedEscMicros = requestedMicros;
    updateEsc();
}

void updateEsc() {
    const int nextMicros = computeShapedEscMicros(shaping, requestedEscMicros, currentEscMicros, millis());
    if (nextMicros != currentEscMicros) writeEscMicros(nextMicros);
}
