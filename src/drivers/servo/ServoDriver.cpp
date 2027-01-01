#include "ServoDriver.h"
#include "ServoLogic.h"
#include <config/controller/Esp32Pins.h>
#include "drivers/pwm/ActuatorPwmDriver.h"
#include <Arduino.h>

static ServoCalibration activeCalibration = buildDefaultServoCalibration();
static int currentServoMicros = computeServoCenterMicros(SERVO_DEFAULT_TRIM_MICROS);

bool initServo() {
    return initActuatorPwm(ActuatorPwmOutput::Servo, SERVO_PIN, SERVO_PWM_FREQUENCY_HZ,
                           static_cast<uint32_t>(currentServoMicros));
}

void setServoCalibration(const ServoCalibration& calibration) {
    activeCalibration = buildSanitizedServoCalibration(calibration);
}

void setSteeringCommand(int command) {
    const int targetMicros = computeServoMicros(command, activeCalibration);
    if (abs(targetMicros - currentServoMicros) < SERVO_DEADBAND_MICROS) return;
    currentServoMicros = targetMicros;
    setActuatorPulseMicros(ActuatorPwmOutput::Servo, static_cast<uint32_t>(currentServoMicros));
}
