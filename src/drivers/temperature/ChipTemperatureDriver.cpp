#include "ChipTemperatureDriver.h"
#include <Arduino.h>
#include <cmath>

int readChipCelsius() {
    return static_cast<int>(lroundf(temperatureRead()));
}
