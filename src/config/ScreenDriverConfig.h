#pragma once

// Selects which OLED controller driver the transmitter builds against. Set
// ACTIVE_SCREEN_PROTOCOL to match the physical panel: the modules look
// identical but their controllers need different U8g2 init sequences (an
// SSD1306 init sequence leaves an SSD1309 blank, and vice versa), so the
// controller cannot be picked generically at runtime. Only the selected
// driver's ~1 KB framebuffer is compiled in — the others are guarded out.
//
// #define (not constexpr/enum) because this is a conditional-compilation flag:
// the factory and each protocol .cpp select on it with #if.
#define SCREEN_PROTOCOL_SSD1306 1
#define SCREEN_PROTOCOL_SSD1309 2
#define SCREEN_PROTOCOL_SH1106 3

#define ACTIVE_SCREEN_PROTOCOL SCREEN_PROTOCOL_SSD1309

// UI font scale for the active panel. All panels are 128x64 pixels, but they
// differ physically (0.96"/1.3"/2.42"), so the same glyphs look bulkier on a
// larger screen. This shifts every ScreenFont tier (Tiny<Small<Medium<Large)
// by N steps when resolving to a concrete U8g2 font, clamped to the ends:
//   0  = default sizes
//  -1  = one tier smaller everywhere (denser — good for the 2.42" SSD1309)
//  +1  = one tier larger everywhere
// Layout coordinates are unaffected (text width is measured post-scale).
constexpr int SCREEN_FONT_SCALE_OFFSET = -1;

// Brightness, 0 to 255. The first is the library's own value for the SSD1309. Inverted,
// most of the panel is lit, and at full brightness that would draw several times the
// current.
constexpr uint8_t SCREEN_CONTRAST = 111;
constexpr uint8_t SCREEN_INVERTED_CONTRAST = 40;

// Shortest time between the start of two frames sent to the panel, so screens that
// redraw every tick do not keep the bus busy continuously.
constexpr unsigned long SCREEN_MIN_FRAME_INTERVAL_MS = 100;

// A queued frame is sent this many 8-pixel tile rows per control tick. Two rows of a
// 128-pixel panel are about 6 ms at 400 kHz, well inside a 20 ms tick; the panel
// height must be a multiple of it.
constexpr uint8_t SCREEN_BAND_TILE_ROWS = 2;

// How long one I2C transfer to the panel may take. A healthy one (24 bytes at 400 kHz)
// is under a millisecond. A band is 18 of them, and a stuck bus is noticed only after the
// whole band, so this must hold the loop past SCREEN_BAND_STALL_MS but stay well inside
// the car's COMMAND_LOSS_TIMEOUT_MS (LinkHealthConfig.h).
constexpr uint16_t SCREEN_I2C_TIMEOUT_MS = 4;

// A band that takes this long means the I2C bus is stuck (a pinched or shorted wire):
// every transfer is then running into SCREEN_I2C_TIMEOUT_MS, and redrawing would hold
// the loop for a large part of the car's COMMAND_LOSS_TIMEOUT_MS (LinkHealthConfig.h)
// on every band. The panel is given up for the session so the car stays drivable.
constexpr unsigned long SCREEN_BAND_STALL_MS = 60;
