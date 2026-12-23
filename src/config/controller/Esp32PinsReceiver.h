#pragma once

// ESP32-S3-WROOM-1U pin map. Analog inputs MUST stay on ADC1 (GPIO1-10): ADC2 is
// unusable while WiFi/ESP-NOW is active. Pins avoided board-wide: strapping
// (0, 3, 45, 46), native USB (19, 20), UART0 console (43, 44), SPI flash (26-32),
// octal PSRAM on R8 modules (33-37).

// Servo PWM output
constexpr int SERVO_PIN = 5;

// ESC PWM output
constexpr int ESC_PIN = 6;

// Hall effect sensor — connect sensor OUT pin here. Driven INPUT_PULLUP so a
// disconnected sensor idles HIGH instead of floating into phantom falling edges.
constexpr int HALL_SENSOR_PIN = 4;

// Battery voltage sense — battery + through a resistor divider (values in
// BatteryConfig.h), never directly. GPIO1 is on ADC1, which stays usable while
// WiFi/ESP-NOW is active (ADC2 does not).
constexpr int BATTERY_SENSE_PIN = 1;

// Onboard WS2812 status LED (diagnostic indicator, see StatusLedDriver and
// docs/status-led.md). GPIO38, same as the transmitter, rather than the stock 48.
// If a future receiver board never lights, its WS2812 is elsewhere: try 48 or 21.
constexpr int STATUS_LED_PIN = 38;

// WS2812 colour byte order. neopixelWrite() assumes the part's native GRB; a panel
// wired RGB needs red and green passed swapped to compensate. This is a per-board
// hardware fact, not a shared one — get it wrong and the red/green link indicator
// reads as its own opposite, which looks like a link bug rather than a wiring one.
// This board's part is native GRB, unlike the transmitter's — measured, not assumed.
constexpr bool STATUS_LED_USES_RGB_ORDER = false;
