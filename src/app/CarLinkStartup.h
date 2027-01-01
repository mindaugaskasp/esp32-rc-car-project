#pragma once

#include <stdint.h>

// Brings the radio up and finds the car, or a quiet channel to wait for it on, and
// returns that channel. Blocks for seconds: for setup() only.
uint8_t joinCar();
