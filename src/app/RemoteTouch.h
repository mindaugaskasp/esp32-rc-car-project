#pragma once

#include "drivers/controls/StickRestLogic.h"

// True while a stick is off its rest or held down. Costs an ADC burst on each stick.
bool isRemoteTouched(const JoystickRest& rest);
