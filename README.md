# RC car and remote

A 3D-printed 4WD RC car and its own handheld remote, both on an ESP32-S3.

## [Build it with the 3D assembly guide](https://mindaugaskasp.github.io/esp32-rc-car-project/)

<p align="center">
  <a href="https://mindaugaskasp.github.io/esp32-rc-car-project/#guide"><img src="3d-prints/guide-src/pictures/car.webp" width="49%" alt="The finished car in the 3D guide"></a>
  <a href="https://mindaugaskasp.github.io/esp32-rc-car-project/remote-assembly-guide.html#guide"><img src="3d-prints/guide-src/pictures/remote.webp" width="49%" alt="The finished remote in the 3D guide"></a>
</p>

Every step in 3D for the [car](https://mindaugaskasp.github.io/esp32-rc-car-project/#guide) and the [remote](https://mindaugaskasp.github.io/esp32-rc-car-project/remote-assembly-guide.html#guide), with the print files, the [parts list](https://mindaugaskasp.github.io/esp32-rc-car-project/#list) and the [wiring](https://mindaugaskasp.github.io/esp32-rc-car-project/#wiring).

The car improves on the [Upgraded 100 km/h 3D Printed RC Car](https://github.com/HydranceAK/Upgraded-100km-h-3d-Printed-RC-Car) by HydranceAK (Hydrance Robotics).

## Firmware

One source tree builds both boards, which talk over ESP-NOW.

- **Failsafe:** when commands stop, the motor goes to neutral and the steering centers.
- **Drive modes** cap the throttle, from Turtle to Full Power.
- **Calibration** of sticks, steering and throttle on the remote, without a rebuild.
- **Battery, signal and link** of the car on the remote's screen.
- **Sleep:** left alone for two minutes, the remote goes to sleep. A stick wakes it.
- **Updates over Wi-Fi**, with a rollback when a build crashes.

Install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html). The two boards find each other by their MAC addresses. Plug in one board at a time over USB and read its address:

```sh
make get-device-mac   # prints {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC}
```

In `src/config/WifiConfig.h`, paste the remote's address after `TRANSMITTER_MAC` and the car's after `RECEIVER_MAC`. Then, for the remote (`-rx` for the car):

```sh
make ports                             # lists the USB ports
make set-tx PORT=/dev/cu.usbmodem...   # once
make upload-tx                         # check, build and flash over USB
make help                              # everything else
```

Both boards share `src/config/`: after changing a value there, flash both. Set your own hotspot password and link key in `LocalSecrets.h`, see `src/config/LocalSecrets.example.h`.

## More

- [Controls and screens of the remote](docs/user-journey.md)
- [Status LED: colors and troubleshooting](docs/status-led.md)
- [Code structure and conventions](CLAUDE.md)
- [CAD and print files](3d-prints)
