#pragma once

// A remote left switched on goes to sleep: radio, screen and status light off. Moving or
// clicking a stick wakes it. Kept as #define for native-test / Arduino parity — see
// CLAUDE.md.

// What a remote starts with. Auto Sleep and Sleep After in the System menu change both.
// Left alone means both sticks at rest and the button untouched.
#define SLEEP_ON_BY_DEFAULT true
#define SLEEP_IDLE_SECONDS_DEFAULT 120

// What Sleep After can be set to. A car still rolling cannot be steered while its remote
// wakes, about five seconds, so the shortest time outlasts any coasting.
#define SLEEP_IDLE_SECONDS_MIN 30
#define SLEEP_IDLE_SECONDS_MAX 300
#define SLEEP_IDLE_SECONDS_STEP 5

// How often a running remote looks at both sticks for this. Slower than the loop: one
// look costs a burst of ADC reads on each stick.
#define SLEEP_IDLE_CHECK_INTERVAL_MS 250

// How long the screen says how to wake the remote before it goes dark.
#define SLEEP_NOTICE_MS 3000

// How often a sleeping remote looks at its sticks. Shorter than a quick
// click, so none falls between two looks.
#define SLEEP_WAKE_CHECK_INTERVAL_MS 50
