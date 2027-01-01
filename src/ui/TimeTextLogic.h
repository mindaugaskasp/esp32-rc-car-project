#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// How the screens write lengths of time and sessions.

static constexpr uint32_t TIME_TEXT_MINUTES_PER_HOUR = 60;
static constexpr int SESSIONS_AGO_LARGEST_SHOWN = 99;
static constexpr size_t SESSIONS_AGO_TEXT_SIZE = 16;

// "48 min" or "1 h 05 min".
inline void formatMinutes(uint32_t minutes, char* text, size_t textSize) {
    if (minutes < TIME_TEXT_MINUTES_PER_HOUR) {
        snprintf(text, textSize, "%u min", static_cast<unsigned>(minutes));
    } else {
        snprintf(text, textSize, "%u h %02u min", static_cast<unsigned>(minutes / TIME_TEXT_MINUTES_PER_HOUR),
                 static_cast<unsigned>(minutes % TIME_TEXT_MINUTES_PER_HOUR));
    }
}

inline void formatSessionsAgo(int sessionsAgo, char* text, size_t textSize) {
    if (sessionsAgo == 0) {
        snprintf(text, textSize, "This session");
    } else if (sessionsAgo == 1) {
        snprintf(text, textSize, "Last session");
    } else if (sessionsAgo <= SESSIONS_AGO_LARGEST_SHOWN) {
        snprintf(text, textSize, "%d sessions ago", sessionsAgo);
    } else {
        snprintf(text, textSize, "Long ago");
    }
}
