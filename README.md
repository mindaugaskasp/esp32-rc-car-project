# RC Car Wireless Control System

RC car control over ESP-NOW, built from one source tree into two firmwares: a handheld **transmitter** (twin joysticks + OLED) and a **receiver** on the car (steering servo + ESC). Both boards are ESP32-S3-DevKitC-1. The remote sends steering and throttle; the car echoes its battery voltage back.

## Features

- **Pairing** — the remote picks the quietest 2.4 GHz channel at boot, or goes straight back to the last one when the car still answers there; when the link is down both boards meet on a fixed discovery channel, so power-on order does not matter.
- **Failsafe** — when commands stop, the ESC holds neutral and the steering centres; propulsion stays locked until the throttle is back at neutral.
- **Drive modes** — Turtle, Super Slow, Slow, Average or Full Power caps the throttle from the remote.
- **Gearing** — tell the remote the motor pinion's tooth count and the slow drive modes keep their road speed after a pinion change.
- **Calibration, no rebuild** — stick axes, servo trim, steering direction and left/right travel, throttle and steering feel. Saved in the remote's flash; the car stores nothing.
- **Long Range mode** — switches ESP-NOW to the LR PHY, reverting on its own if the link goes quiet.
- **Home screen** — both battery voltages with an estimated charge percentage, signal and latency, and the car's state: searching, not armed, ready or link lost.
- **Versions** — every build is stamped with its git release tag; Version in the menu shows what the remote and the car run.
- **Wireless flashing** — Firmware Update in the menu puts either board on its own WiFi hotspot for `make ota-tx` / `make ota-rx`; a build that crashes rolls back. Set your own hotspot password and link encryption key in `src/config/LocalSecrets.h` (see `LocalSecrets.example.h`).

## Printed parts

The [3D assembly guide](https://mindaugaskasp.github.io/esp32-rc-car-project/) shows every build step from all sides and opens the print files in Bambu Studio. The [remote has its own guide](https://mindaugaskasp.github.io/esp32-rc-car-project/remote-assembly-guide.html). The same files are in [`3d-prints/`](3d-prints).

The car's design is improved upon the original work of Hydrance Robotics: the [Upgraded 100 km/h 3D Printed RC Car](https://github.com/HydranceAK/Upgraded-100km-h-3d-Printed-RC-Car) by HydranceAK.

## Wiring

Analog inputs must stay on **ADC1 (GPIO 1–10)**: ADC2 is unusable while Wi-Fi is active. Pin maps live in `src/config/controller/`.

![Remote wiring: sticks, OLED, switch, battery sense and status LED on their GPIOs](docs/wiring-remote.svg)

![Car wiring: servo, ESC, battery, voltage sensor and status LED, with the BEC powering the board](docs/wiring-car.svg)

On the car the battery feeds the ESC, and the ESC's 5.5 V BEC powers both the servo and the board (5V pin) — never the servo from the 3V3 rail. Every ground joins at one point. Wire colours: amber analog, blue switch, purple I2C, green PWM, pink LED data, dashed red power, solid red 3.3 V, grey ground.

![Status LED colours on the remote and the car](docs/status-led.svg)

LED troubleshooting: [docs/status-led.md](docs/status-led.md).

## Controls

One button drives every screen: the right (steering) stick's click, shown as `R` in screen footers.

| Gesture | Footer | Meaning |
|---|---|---|
| Tap | `Rtap:` | Go in, advance, toggle |
| Double tap | `R2x:` | The screen's secondary action |
| Hold 1 s | `Rhold:` | Back / exit / cancel, everywhere |
| Push the stick right | `R>:` | Open the menu row under the cursor |
| Push the stick left | `R<:` | Back, in the menu and the screens it opens |

The left stick's Y axis moves menu cursors and adjusts values. Every screen is described in [docs/user-journey.md](docs/user-journey.md).

![The remote with its home screen, and how the menu pages lead to each mode](docs/remote-screens.svg)

## Quick start

Needs [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html). Set the two MAC addresses in `src/config/WifiConfig.h` to your own boards before the first flash.

```sh
make help                              # every target
make test                              # native unit tests, no hardware needed
make build-tx                          # static-check, then compile
make set-tx PORT=/dev/cu.usbmodem...   # save the board's port once
make upload-tx                         # flash over USB
make ota-tx                            # flash over WiFi (menu → Firmware Update first)
make monitor-tx                        # serial at 115200
make release VERSION=1.2.0             # tests, checks, then tag v1.2.0
make hooks                             # once per clone: keep graphify-out/ in step with the code
```

The same targets end in `-rx` for the receiver. Every build runs `pio check` first and stops on a medium- or high-severity defect.

Releases are annotated git tags named `vMAJOR.MINOR.PATCH`, made on a clean `main` with `make release`. A board flashed from the tagged commit reports `v1.2.0`; one built three changes later reports `v1.2.0+3`. Boards on different releases work together as long as their link protocol version matches (shown on the Version screen); the remote says `UPDATE` when it does not.

## Layout and configuration

`src/` is organised by altitude, not by board: `drivers/` touches peripherals, `comm/` carries ESP-NOW messaging, `ui/` draws screens, `app/` holds top-level modes. Which board compiles what is decided only by `build_src_filter` in `platformio.ini`. Pure computation lives in `*Logic.h` headers with no Arduino dependency, each with a Unity suite under `test/`. [CLAUDE.md](CLAUDE.md) documents the conventions.

Tuning lives in `src/config/`, one file per subsystem. Both firmwares compile the same config, so changing a shared constant means reflashing **both** boards. Stick, servo and feel values there are only the defaults a fresh or reset remote starts from. `ScreenDriverConfig.h` selects the OLED controller (SSD1306, SSD1309 or SH1106) at compile time; the wrong choice leaves the screen blank.

Library: `olikraus/U8g2` (OLED). Servo and ESC pulses come from the ESP-IDF MCPWM driver (`drivers/pwm`).
