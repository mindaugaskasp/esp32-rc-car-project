#pragma once

// The processor's own temperature sensor, in whole degrees Celsius. It sits inside the
// chip, so it reads warmer than the board and the air around it.
int readChipCelsius();
