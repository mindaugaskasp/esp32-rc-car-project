#include "ServoDriver.h"
#include "ServoLogic.h"
#include "config/ActuatorPwmConfig.h"
#include <config/controller/Esp32Pins.h>
#include <ESP32Servo.h>

static Servo servo;

static ServoCalibration activeCalibration = defaultServoCalibration();
static int currentServoMicros = computeServoCenterMicros(SERVO_DEFAULT_TRIM_MICROS);

void initServo() {
    servo.setTimerWidth(ACTUATOR_PWM_TIMER_BITS);
    servo.setPeriodHertz(SERVO_PWM_FREQUENCY_HZ);
    servo.attach(SERVO_PIN, SERVO_PULSE_MIN_MICROS, SERVO_PULSE_MAX_MICROS);
    servo.writeMicroseconds(currentServoMicros);
}

void setServoCalibration(const ServoCalibration& calibration) {
    activeCalibration = sanitizedServoCalibration(calibration);
}

void setSteeringCommand(int command) {
    const int targetMicros = computeServoMicros(command, activeCalibration);
    if (abs(targetMicros - currentServoMicros) < SERVO_DEADBAND_MICROS) return;
    currentServoMicros = targetMicros;
    servo.writeMicroseconds(currentServoMicros);
}
