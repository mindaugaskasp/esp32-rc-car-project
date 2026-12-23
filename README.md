# RC Car Wireless Control System

Bidirectional RC car control over ESP-NOW, built from one source tree into two firmwares: a handheld **transmitter** (twin joysticks + OLED) and a **receiver** on the car (steering servo, ESC, hall speed sensor). Both boards are ESP32-S3-DevKitC-1.

```mermaid
graph LR
  subgraph TX["Transmitter — ESP32-S3"]
    JOY["Joysticks<br/>GPIO 4 · 9"] --> TXM["main_transmitter"]
    TXM --> OLED["OLED 128x64<br/>I2C 17 · 18"]
  end

  subgraph RX["Receiver — ESP32-S3"]
    RXM["main_receiver"] --> SRV["Steering servo<br/>GPIO 5"]
    RXM --> ESC["ESC → motor<br/>GPIO 6"]
    HALL["Hall sensor<br/>GPIO 4"] --> RXM
  end

  TXM -- "VehicleData · steering + throttle" --> RXM
  RXM -- "TelemetryData · battery + RPM" --> TXM
```

## Features

- **Automatic channel selection** — scans the 2.4 GHz band at boot, picks the least congested channel, and advertises it so the car follows without being reflashed.
- **Order-independent pairing** — whenever the link is down, both boards fall back to a fixed discovery channel (`LINK_DISCOVERY_CHANNEL`) and camp there until they find each other, so either board can be powered on first, minutes apart, without a reboot.
- **Long Range mode** — switches ESP-NOW to the LR PHY through a runtime handshake, reverting to Standard on its own if the link goes quiet.
- **Failsafe arming** — the ESC holds neutral and the steering centres when commands stop; propulsion stays gated until the throttle is seen back at neutral.
- **Live telemetry** — pack voltage and motor RPM echo back each frame; the dashboard shows speed, link latency, packet loss and jitter.
- **Drive modes** — Slow, Average or Full Power caps the throttle from the remote's menu, with a floor under the reduced range so a limited car still pulls away instead of feeling dead off centre. Neutral stays neutral in every mode.
- **On-screen calibration** — joystick axes, servo center trim, steering direction and left/right travel limits, and throttle/steering feel (expo and rate), with no rebuild.
- **Saved settings** — calibration and drive mode are kept in the remote's flash; the car stores nothing and takes its servo calibration from every command frame, so tuning never needs a reflash. *Reset Settings* in the menu returns to the firmware defaults.
- **Session tracking** — distance, elapsed time, top and average speed, plus a speed-over-time graph.
- **One-button UI** — the whole menu tree runs off the right (steering) stick's click: tap to go in, double tap for a screen's secondary action, hold a second to back out.

## Hardware

Analog inputs must stay on **ADC1 (GPIO 1–10)** — ADC2 is unusable while Wi-Fi is active. Pin maps live in `src/config/controller/`.

### Transmitter

| GPIO | Signal | Connected to |
|---|---|---|
| 4 | ADC in | Left stick — throttle axis (also menu up/down) |
| 9 / 10 | ADC in · button | Right stick — steering axis + click (the navigation button) |
| 15 | Digital in | DEBUG mode switch, other leg to GND |
| 1 | ADC in | Battery sense, through a divider |
| 17 / 18 | I2C SDA · SCL | 128x64 OLED — pick the controller in `ScreenDriverConfig.h` |
| 38 | WS2812 | Status LED |

### Receiver

| GPIO | Signal | Connected to |
|---|---|---|
| 5 | PWM out | Steering servo |
| 6 | PWM out | ESC throttle |
| 4 | Digital in | Hall speed sensor — see [docs/hall-sensor.md](docs/hall-sensor.md) |
| 1 | ADC in | Battery sense, through a divider |
| 38 | WS2812 | Status LED |

Wiring diagram, with every lead colour-coded (black ground, red power, yellow signal): [Receiver wiring](https://claude.ai/artifact/6mRFc57TS4XfA27RVtkBYA).

The servo takes its power from the ESC's BEC through a Y splitter on the ESC lead. Never power it from the ESP32's 3V3 rail, and tie every ground together: a servo-lead ground is the signal's only voltage reference.

### Controls

One button drives every screen — the steering-stick click. Timings live in `src/config/NavigationConfig.h`; the recogniser is `src/drivers/controls/NavigationGestureLogic.h`.

| Gesture | On-screen | Meaning | Examples |
|---|---|---|---|
| Tap | `Rtap:` | Primary action — go in, advance, toggle | open the menu, select a row, next debug page, toggle Long Range |
| Double tap | `R2x:` | The screen's secondary action | reset a session, confirm a feel tuning, toggle the packet trace |
| Hold (1 s) | `Rhold:` | Back / exit / cancel — the same everywhere | leave a mode, abandon a calibration, close the menu |

The **`R`** prefix marks the right (steering) stick's click, so a footer like `Rtap:graph R2x:reset Rhold:exit` reads unambiguously against the left stick's `Y:nav`. The hold is a full second on purpose: the button sits under the driving thumb, and backing out of a calibration wizard discards work.

The left stick's Y axis moves the cursor in menus and drives the throttle everywhere else. The left stick's own click is unused, so GPIO 5 is free on the transmitter.

The full screen-by-screen journey — which gesture does what on every screen, and why — is in [docs/user-journey.md](docs/user-journey.md).

## Quick start

Needs [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html) (`pip install platformio`) or the VS Code extension.

```sh
make help                              # every target
make test                              # 125 native unit tests, no hardware needed
make build-tx                          # static-check, then compile
make set-tx PORT=/dev/cu.usbmodem...   # save the board's port once, into .ports
make upload-tx                         # flash
make monitor-tx                        # serial at 115200
```

The same targets end in `-rx` for the receiver, and `make ports` lists connected devices. Every build and upload runs `pio check` first and refuses to proceed on a medium- or high-severity defect.

## Layout

`src/` is organised by altitude rather than by board: `drivers/` touches peripherals, `comm/` carries ESP-NOW messaging, `ui/` draws screens, `app/` holds top-level modes, and `config/` keeps tuning separate from pin maps. Which board compiles what is decided solely by `build_src_filter` in `platformio.ini`. [CLAUDE.md](CLAUDE.md) documents the conventions in full.

Pure computation lives in `*Logic.h` headers with no Arduino dependency — that is what makes it testable on the host, and `test/` holds one Unity suite per logic header.

## Configuration

One file per subsystem under `src/config/`: `JoystickConfig.h` (stick centres, deadzones, expo/rate), `ServoConfig.h` (default steering travel and centre trim, and the bounds calibration may move them within), `EscConfig.h`, `DriveModeConfig.h` (the selectable speed caps), `HallConfig.h`, `VehicleConfig.h` (wheel and gearing, for km/h), `BatteryConfig.h`, `DebugConfig.h`, `WifiConfig.h` — **set the two MAC addresses there to your own boards before first flash** — and `ScreenDriverConfig.h`, where `ACTIVE_SCREEN_PROTOCOL` selects the OLED controller (SSD1306, SSD1309 or SH1106) at compile time. The panels look identical but need different U8g2 init sequences, so the wrong choice leaves the screen blank; only the I2C address (0x3C/0x3D) and whether a panel is present are detected at runtime, and the transmitter boots headless if none answers.

Both firmwares compile the same config, so a change to a shared constant means reflashing *both* boards. The stick, servo and feel values in `src/config/` are only the defaults a fresh or reset remote starts from: the on-screen **Calibration** mode saves its results to flash, and also prints the equivalent `#define`s to serial (under tags such as `[JOY CAL]`) for anyone who wants to bake them into the defaults.

## Dependencies

| Library | Purpose |
|---|---|
| `madhephaestus/ESP32Servo` | Servo and ESC PWM generation |
| `olikraus/U8g2` | OLED rendering |
| Unity (bundled with PlatformIO) | Native unit tests |
