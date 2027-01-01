#pragma once

// How many sessions are kept, the running one included: as many as the Info screen has
// room for. A session lasts from switching the remote on to switching it off. The remote
// has no clock, so it counts sessions, not days.
#define USAGE_KEPT_COUNT 5

// How often the chip's temperature goes into the session's median. It changes over
// minutes, not seconds.
#define CHIP_TEMPERATURE_SAMPLE_INTERVAL_MS 10000UL
