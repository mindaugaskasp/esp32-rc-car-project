#include "ActuatorPwmDriver.h"
#include <driver/mcpwm.h>

static constexpr mcpwm_unit_t ACTUATOR_PWM_UNIT = MCPWM_UNIT_0;

struct ActuatorPwmChannel {
    mcpwm_timer_t timer;
    mcpwm_io_signals_t outputSignal;
};

static ActuatorPwmChannel getChannelOf(ActuatorPwmOutput output) {
    if (output == ActuatorPwmOutput::Servo) return ActuatorPwmChannel{MCPWM_TIMER_0, MCPWM0A};
    return ActuatorPwmChannel{MCPWM_TIMER_1, MCPWM1A};
}

// mcpwm_init() starts the timer with a 0% duty, so the pin is driven low, not left
// floating, for the fraction of a period before the first pulse width is latched.
bool initActuatorPwm(ActuatorPwmOutput output, int pin, uint32_t frequencyHz, uint32_t pulseMicros) {
    const ActuatorPwmChannel channel = getChannelOf(output);
    mcpwm_config_t config{};
    config.frequency = frequencyHz;
    config.duty_mode = MCPWM_DUTY_MODE_0;
    config.counter_mode = MCPWM_UP_COUNTER;

    if (mcpwm_gpio_init(ACTUATOR_PWM_UNIT, channel.outputSignal, pin) != ESP_OK) return false;
    if (mcpwm_init(ACTUATOR_PWM_UNIT, channel.timer, &config) != ESP_OK) return false;
    return mcpwm_set_duty_in_us(ACTUATOR_PWM_UNIT, channel.timer, MCPWM_GEN_A, pulseMicros) == ESP_OK;
}

void setActuatorPulseMicros(ActuatorPwmOutput output, uint32_t pulseMicros) {
    mcpwm_set_duty_in_us(ACTUATOR_PWM_UNIT, getChannelOf(output).timer, MCPWM_GEN_A, pulseMicros);
}

uint32_t readActuatorPulseMicros(ActuatorPwmOutput output) {
    return mcpwm_get_duty_in_us(ACTUATOR_PWM_UNIT, getChannelOf(output).timer, MCPWM_GEN_A);
}
