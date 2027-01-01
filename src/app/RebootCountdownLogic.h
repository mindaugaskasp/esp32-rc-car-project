#pragma once

// The pause between choosing Reboot and the restart, so a mistaken tap can be undone.
static constexpr int REBOOT_COUNTDOWN_SECONDS = 5;
static constexpr unsigned long REBOOT_MILLIS_PER_SECOND = 1000;

// Whole seconds left to show: REBOOT_COUNTDOWN_SECONDS at the start, 1 during the
// last second, 0 once the restart is due.
inline int computeRebootSecondsRemaining(unsigned long elapsedMs) {
    const unsigned long totalMs = REBOOT_COUNTDOWN_SECONDS * REBOOT_MILLIS_PER_SECOND;
    if (elapsedMs >= totalMs) return 0;
    return static_cast<int>((totalMs - elapsedMs + REBOOT_MILLIS_PER_SECOND - 1) / REBOOT_MILLIS_PER_SECOND);
}
