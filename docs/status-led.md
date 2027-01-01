# Status LED (onboard WS2812)

Serial-independent boot/health indicator on both boards. Read it first when a board "does nothing."

Onboard WS2812 on `STATUS_LED_PIN` (GPIO38 on both boards — the Waveshare ESP32-S3-DevKitC-1 moves it off the stock GPIO48). Driver: `src/drivers/debug/StatusLedDriver.{h,cpp}`.

![Status LED colors on the remote and the car](status-led.svg)

Both boards use the same scheme, so a glance at the pair tells you which side is unhappy.

| LED state | Meaning | Likely action |
|-----------|---------|---------------|
| **Solid white** (briefly at power-on) | `setup()` is running (booting) | Normal — wait for a blink |
| **Solid white, never blinks** | Hung in `setup()` (I2C / Wi-Fi / ESP-NOW init) | Check serial init stage; on the transmitter suspect the screen's wires |
| **Red blink** | Running, but no ESP-NOW link — no telemetry (TX) / no commands (RX) | Power on the other board; check `TRANSMITTER_MAC` / `RECEIVER_MAC` and antennas |
| **Green blink** | Link active — packets flowing both ways | None — healthy |
| **Green → red** | Link lost mid-drive (RX watchdog trips, ESC forced neutral) | Check range / interference / battery |
| **Magenta blink** | The boards are not compatible: the other one sends packets of a different size or link protocol version. A different release alone does not cause this | Update the older board |
| **Blue blink** | Firmware update mode: the board's Wi-Fi hotspot is open and the control link is shut down | Join the hotspot and run `make ota-tx` / `make ota-rx`, or wait — the car reboots after 2 minutes |
| **Cyan blink** | Firmware update mode: a computer has joined the hotspot, no upload yet | Run `make ota-tx` / `make ota-rx` |
| **Fast cyan blink** | Firmware is arriving | Wait; the board restarts when it is done. Do not power off |
| **Red blink in update mode** | The upload failed | Run the upload again, or reboot the board |
| **Off on the remote, screen dark, power light lit** | The remote is asleep after a while without use | Move or click a stick |
| **Off / no light** | Not powered, firmware not running, or wrong `STATUS_LED_PIN` | Check power/flash; if firmware runs but dark, fix the pin (38 on these boards; try 48 or 21) |

Both blinking green = healthy link. Both red = they can't hear each other. One green and one red is
transient (one side notices the drop first); if it persists, the red side isn't receiving.

After a dropout both boards fall back to the discovery channel and camp there until they find each
other (see `config/LinkDiscoveryConfig.h`), so the pair re-links on its own — no reboot needed, and
the order they were powered on in does not matter.

## Notes

- **White → red → green** is the normal boot sequence (red only until the other board is heard). Getting *stuck on white* is the key diagnostic: the board booted and reached `setup()`, but an init step blocked.
- Colors available for adding custom stages: `Off, Red, Green, Blue, Yellow, Cyan, Magenta, White` — call `setStatusLed(StatusColor::X)` (solid) or `blinkStatusLed(color, periodMs)` (non-blocking; needs `updateStatusLed()` each loop tick).
- WS2812 **color byte order is per board**: `STATUS_LED_USES_RGB_ORDER` in `config/controller/` (true on the transmitter, false on the receiver). Get it wrong and red/green invert, so the link indicator shows the exact opposite state — which looks like a link fault rather than a wiring one. If the two boards ever disagree about a link you believe is up, check this before anything else.
- Pin/type is board-specific — see `STATUS_LED_PIN` in `config/controller/Esp32PinsTransmitter.h` and `Esp32PinsReceiver.h`. Keep the two equal while both boards are the same hardware.
