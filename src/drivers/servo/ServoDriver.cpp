#include "ServoDriver.h"
#include "ServoLogic.h"
#include <config/controller/Esp32Pins.h>
#include <ESP32Servo.h>

static Servo servo;

static ServoCalibration activeCalibration = defaultServoCalibration();
static int currentServoMicros = computeServoCenterMicros(SERVO_DEFAULT_TRIM_MICROS);

void initServo() {
    servo.attach(SERVO_PIN, SERVO_PULSE_MIN_MICROS, SERVO_PULSE_MAX_MICROS);
    servo.writeMicroseconds(currentServoMicros);
}

void setServoCalibration(const ServoCalibration& calibration) {
    activeCalibration = sanitizedServoCalibration(calibration);
}

void setServoAngle(int command) {
    const int targetMicros = computeServoMicros(command, activeCalibration);
    if (abs(targetMicros - currentServoMicros) < SERVO_DEADBAND_MICROS) return;
    currentServoMicros = targetMicros;
    servo.writeMicroseconds(currentServoMicros);
}

void twitchServo() {
    const int centerMicros = computeServoCenterMicros(activeCalibration.trimMicros);
    const int offsetMicros = computeServoTwitchOffsetMicros(activeCalibration);
    for (int sweep = 0; sweep < SERVO_TWITCH_COUNT; sweep++) {
        servo.writeMicroseconds(clampServoPulseMicros(centerMicros + offsetMicros));
        delay(SERVO_TWITCH_HOLD_MS);
        servo.writeMicroseconds(clampServoPulseMicros(centerMicros - offsetMicros));
        delay(SERVO_TWITCH_HOLD_MS);
    }
    servo.writeMicroseconds(centerMicros);
    currentServoMicros = centerMicros;
}
