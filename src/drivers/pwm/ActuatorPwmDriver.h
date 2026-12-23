#pragma once
#include <stdint.h>

// Pulse outputs for the steering servo and the ESC, written in whole microseconds.
// Each output has its own MCPWM timer, so starting one never disturbs the other and
// their repeat rates stay independent.
enum class ActuatorPwmOutput : uint8_t { Servo, Esc };

bool initActuatorPwm(ActuatorPwmOutput output, int pin, uint32_t frequencyHz, uint32_t pulseMicros);
void setActuatorPulseMicros(ActuatorPwmOutput output, uint32_t pulseMicros);

// The pulse width the timer hardware holds, for the boot log.
uint32_t readActuatorPulseMicros(ActuatorPwmOutput output);
