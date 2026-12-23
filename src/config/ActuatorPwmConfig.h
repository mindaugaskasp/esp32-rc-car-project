#pragma once

// LEDC timer resolution of the servo and ESC outputs. ESP32Servo defaults to 10 bits,
// which at 50 Hz is a 19.5 us step: about eight steering positions a side, twenty
// throttle steps each way, and a neutral that lands 16 us low. 14 bits is the most the
// ESP32-S3 timer offers and makes the step 1.2 us.
constexpr int ACTUATOR_PWM_TIMER_BITS = 14;
