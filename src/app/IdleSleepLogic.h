#pragma once

// Decides when a remote left alone goes to sleep.

static constexpr unsigned long SLEEP_MILLIS_PER_SECOND = 1000;

inline bool isSleepDue(unsigned long nowMs, unsigned long lastUsedAtMs, int idleSeconds) {
    return nowMs - lastUsedAtMs >= static_cast<unsigned long>(idleSeconds) * SLEEP_MILLIS_PER_SECOND;
}
