#pragma once

// An OLED pixel dims with every hour it is lit, so a picture that is always the same
// burns in. Aging cannot be undone, only evened out: the screen cleaning shows the home
// screen inverted, which lights the pixels that are usually dark.

// Once per session, as soon as the remote is switched on.
#define SCREEN_SESSION_CLEAN_MINUTES 1
// Started from the menu.
#define SCREEN_MANUAL_CLEAN_MINUTES 10

// How long the announcement stays before the cleaning starts.
#define SCREEN_CLEAN_NOTICE_MS 4000UL
