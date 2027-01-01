#include "StickInput.h"
#include "config/JoystickConfig.h"
#include "config/controller/Esp32Pins.h"
#include "drivers/controls/Controls.h"

void initDriveModeButton() {
    initButton(THROTTLE_SW_PIN);
}

bool isDriveModeButtonPressed() {
    return readButton(THROTTLE_SW_PIN);
}

int readSteeringStick() {
    return applyAxisInvert(readInput(STEERING_X_PIN), JOY_INVERT_X, ADC_MAX_RAW);
}

int readThrottleStick() {
    return applyAxisInvert(readInput(THROTTLE_Y_PIN), JOY_INVERT_Y, ADC_MAX_RAW);
}
