#pragma once

#include <stdint.h>

// Stops the processor for this long. Memory, pins and millis() carry on. The radio must
// be off: it does not survive light sleep.
void enterLightSleepFor(uint32_t sleepMs);
