#pragma once

// ESP32-S3-DevKitC-1 (Waveshare) pin map. Analog inputs MUST stay on ADC1
// (GPIO1-10): ADC2 is unusable while WiFi/ESP-NOW is active. Pins avoided
// board-wide: strapping (0, 3, 45, 46), native USB (19, 20), UART0 console
// (43, 44), SPI flash (26-32), octal PSRAM on the R8 module (33-37), RGB LED (48).

// Joystick ADC inputs — ADC1 channels. Left stick drives throttle (Y, also menu
// up/down navigation), right stick drives steering (X).
constexpr int THROTTLE_Y_PIN = 4; // ADC1_CH3 — left stick, throttle
constexpr int STEERING_X_PIN = 9; // ADC1_CH8 — right stick, steering

// The navigation button: the steering-stick click (active LOW, INPUT_PULLUP).
// It carries the whole UI through tap / double-tap / long-press — see
// drivers/controls/NavigationGestureLogic.h.
constexpr int STEERING_SW_PIN = 10; // right stick (steering) button — the navigation button

// The left stick's click switches the drive mode on the home screen (active LOW,
// INPUT_PULLUP, so it may also stay unwired).
constexpr int THROTTLE_SW_PIN = 5; // left stick (throttle) button

// Battery voltage sense — remote battery + through a divider module (values in
// BatteryConfig.h), never directly. GPIO1 is on ADC1 (usable while WiFi/ESP-NOW
// is active). The receiver keeps its own sense pin; only the divider math is shared.
constexpr int BATTERY_SENSE_PIN = 1;

// I2C pins for the OLED screen — remappable via the GPIO matrix; kept adjacent.
constexpr int SCREEN_SDA_PIN = 17;
constexpr int SCREEN_SCL_PIN = 18;

// Onboard WS2812 status LED (diagnostic indicator, see StatusLedDriver). GPIO38 on
// this Waveshare board (the ESP32-S3-DevKitC-1 default is 48); if a future board
// never lights, its WS2812 is wired elsewhere — try 48 or 21.
constexpr int STATUS_LED_PIN = 38;

// WS2812 colour byte order. neopixelWrite() assumes the part's native GRB; a panel
// wired RGB needs red and green passed swapped to compensate. This is a per-board
// hardware fact, not a shared one — get it wrong and the red/green link indicator
// reads as its own opposite, which looks like a link bug rather than a wiring one.
constexpr bool STATUS_LED_USES_RGB_ORDER = true;
  