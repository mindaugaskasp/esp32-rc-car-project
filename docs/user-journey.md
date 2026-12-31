# Remote user journey

Every screen on the transmitter is driven by **one button: the right (steering) stick's
click**, on `STEERING_SW_PIN` (GPIO 10). The left stick's click was removed — GPIO 5 is
free and need not be wired.

Timings live in [`src/config/NavigationConfig.h`](../src/config/NavigationConfig.h); the
recogniser is [`src/drivers/controls/NavigationGestureLogic.h`](../src/drivers/controls/NavigationGestureLogic.h),
covered by `test/test_navigation_gesture_logic/`.

## Gestures

| Gesture | On screen | Timing | Meaning |
|---|---|---|---|
| Tap | `Rtap:` | press < `NAV_LONG_PRESS_MS`, acts `NAV_DOUBLE_TAP_WINDOW_MS` after release | Primary — go in, advance, toggle |
| Double tap | `R2x:` | second press within `NAV_DOUBLE_TAP_WINDOW_MS` (280 ms) of the first release | The screen's secondary action |
| Hold | `Rhold:` | fires at `NAV_LONG_PRESS_MS` (1 s), while still held | Back / exit / cancel — identical everywhere |
| Swipe right | `R>:` | right stick pushed right for `NAV_GESTURE_MIN_HOLD_MS`; once per push | Open the row under the cursor |
| Swipe left | `R<:` | right stick pushed left for `NAV_GESTURE_MIN_HOLD_MS`; once per push | Back, the same as a hold |

Swipes exist only where the right stick is not steering: the menu pages, the calibration
list and the screens opened from the menu. Home, Debug Info and the calibration wizards
keep the stick for the car, and Safety Stop ignores both sticks, so none of them swipe.

The **`R`** prefix marks the right stick's click, so a footer reads unambiguously against
the left stick's `Y:move`. Two consequences of the recogniser are worth knowing:

- A single tap is **withheld for 280 ms** so it cannot fire ahead of a double tap. This is
  why every tap has a slight, deliberate lag.
- A completed hold **swallows the release**, so backing out never also selects something.

The hold is a full second on purpose: the button sits under the driving thumb, and
cancelling a calibration wizard discards work.

Gestures are sampled once per loop tick in `main_transmitter.cpp` and passed down as a
parameter. No mode reads the button itself, so none can steal a press edge from another,
and a gesture is a one-tick event — a held button never re-fires.

## Navigation map

![The remote with its home screen, and how the menu pages lead to each mode](remote-screens.svg)

```
Boot  (one screen with a progress bar: channel scan, then calling the car)
  │
Home  (root, shown with or without the car; left stick is live throttle)
  │
  └─ Rtap ─→ MENU
               ├─ Drive Mode        (speed limit; row shows the mode in force)
               ├─ Safety Stop       ¹
               ├─ Calibration       ¹ ── R> ───→ wizard ──→ result
               ├─ Motor ──────────────── R> ───→ MOTOR
               │                                   ├─ Throttle Feel    ¹
               │                                   ├─ Gearing          (pinion teeth; scales the slow modes)
               │                                   └─ Car Battery      (2S or 3S; percentage, warning, slow modes)
               ├─ Debug Info        ¹ (3 pages; listed only while `DEBUG_MODE_ENABLED` is true)
               ├─ Radio             ¹ ── R> ───→ RADIO
               │                                   ├─ Long Range
               │                                   └─ WiFi Ping
               └─ System ─────────────── R> ───→ SYSTEM
                                                   ├─ Firmware Update  (R2x: chosen board opens its hotspot)
                                                   ├─ Version
                                                   ├─ Reset Settings   (R2x: erase)
                                                   └─ Reboot           (5 s countdown; R2x cancels)

¹ Needs the car. While it is not linked the row reads "no car" and cannot be opened.

Rhold  ←──  back one level, from every screen. R< does the same wherever swipes exist.
            A hold on Home does nothing — there is nowhere further back.
```

The home screen's middle names the car's state: `SEARCHING`, `UPDATE` (the car
speaks another link protocol version), `NOT ARMED`, the drive mode once ready, or
`LINK LOST`. A different firmware release alone is not a mismatch: boards on different
releases work together while `LINK_PROTOCOL_VERSION` matches.

Each battery shows its voltage and a charge percentage estimated from it. The figure
dips while driving, because a cell under load reads lower than it rests. The car's stays
`--.--V` while it is not linked, or while its reading is too low for any battery, as it
usually is without a voltage sensor.

When a battery runs low its reading is boxed and the line above the state reads
`CHARGE THE REMOTE`, `CHARGE THE CAR` or `CHARGE CAR AND REMOTE`. The threshold is
`BATTERY_LOW_CELL_MILLIVOLTS` for each cell, in
[`src/config/BatteryConfig.h`](../src/config/BatteryConfig.h).

Menu cursors move one row per push of the left stick, repeat while it is held, and wrap
from the last row to the first. The stick is ignored until it has been centred once, so
a thumb still on the throttle does not move the cursor.

## Screen by screen

The panel is 128×64. The footer uses `u8g2_font_4x6_tf` at 4 px per character, so a footer
string may not exceed **32 characters**.

| Screen | Level | `Rtap` | `R2x` | `Rhold` | Left stick | Footer |
|---|---|---|---|---|---|---|
| Home | root | open menu | — | — | live throttle | `Rtap:menu` |
| Menu, Motor, Radio, System | menu | — (`R>` opens the row) | — | → one level up | Y: move cursor | `Y:move R>:open R<:back` |
| Drive Mode | mode | apply highlighted row² | — | → menu | Y: move cursor | `Y:move Rtap:set R<:back` |
| Gearing | mode | save the shown pinion | — | → menu | Y: one tooth up / down | `Y:+/-1T Rtap:save R<:back` |
| Car Battery | mode | save the shown battery | — | → menu | Y: one cell up / down | `Y:+/-1S Rtap:save R<:back` |
| Safety Stop | mode | — | — | → menu | ignored | `Rhold:exit  sticks ignored` |
| Long Range | mode | toggle PHY | — | → menu | — | `Rtap:toggle  Rhold:exit` |
| WiFi Ping | mode | reset stats | — | → menu | — | `Rtap:reset  Rhold:exit` |
| Debug Info | mode | next page | toggle trace¹ | → menu | drives the car | `Rtap:page R2x:toggle Rhold:menu` |
| Calibration | mode | — (`R>` launches the item) | — | → menu | Y: move cursor | `Y:move R>:open R<:back` |
| Joystick Axis | wizard | next sweep | — | cancel | swept to both stops | `lo… hi…  Rtap:next` |
| Servo Alignment | wizard | next step; saves on the last | swap steering direction¹ | cancel, nothing saved | Y: adjust trim, then each travel limit | `Y:adj  Rtap:next` |
| Throttle Test | wizard | stop the motor | — | → cal menu | Y: raise / lower throttle | `Y:+/-…%  Rtap:stop  Rhold:exit` |
| Throttle/Steering Feel | wizard | cycle parameter | confirm + print | cancel | drive + adjust axes | `… X:adj R2x:save` |
| Calibration result | pause | → cal menu | — | → cal menu | — | `Saved.  Rhold:back` |
| Reset Settings | mode | — | erase saved settings | → menu | — | `R2x:erase  Rhold:cancel` |
| Firmware Update | mode | switch car / remote | chosen board → update mode | → menu (reboot once the remote is updating) | — | `Y:move R2x:start Rhold:back` |
| Version | mode | — | — | → menu | — | `Rhold:back` |
| Reboot | countdown | — | cancel → menu | cancel → menu | — | `R2x:cancel` |

¹ Offered only on the page or step that shows its state: the Packet Trace page, and
Servo Alignment's Direction step.

² Every mode is listed with the share of full throttle it allows, and a `*` marks the one
in force — the screen stays open after a tap so that marker is the confirmation. The limit
is applied on the remote, before the command is sent, so the car needs no reflash to follow
it. The selection is saved, so the remote powers up in the mode it was left in. See
[`src/config/DriveModeConfig.h`](../src/config/DriveModeConfig.h) for the caps and the
floor that keeps a limited range from feeling dead.

## Servo Alignment

Five steps, each advanced with `Rtap`:

1. **Wheels straight?** — a prompt to seat the horn before trimming.
2. **Trim** — left stick Y moves the center, `SERVO_CALIBRATION_STEP_MICROS` per step;
   held, it keeps stepping.
3. **Wheels turned LEFT?** — a yes/no check; nothing is adjusted. The servo is held at
   full left lock. `Rtap` answers yes. If the wheels point right instead, the servo is
   mounted mirrored: `R2x` swaps the direction, and the two travel limits change sides
   with it so each stays on its own physical stop.
4. **Left travel** — still at full left lock, Y widens or narrows how far the servo
   travels, so the change is seen on the linkage as it is made.
5. **Right travel** — the same for the other side. The two sides are independent,
   because a linkage rarely has equal throw each way.

Widen a limit until the linkage just reaches its stop, then back off a step or two: a
servo held against the stop stalls and strips its gears. Nothing is stored until the
last `Rtap`; `Rhold` at any step restores the saved calibration. Travel starts at
`SERVO_DEFAULT_TRAVEL_MICROS` and is bounded by `SERVO_TRAVEL_MIN_MICROS` /
`SERVO_TRAVEL_MAX_MICROS` in [`src/config/ServoConfig.h`](../src/config/ServoConfig.h).
The car has no storage of its own: trim and both limits ride on every command frame.

## Gearing

The slow drive modes are caps on throttle, tuned on a `DRIVE_MODE_REFERENCE_PINION_TEETH`
pinion ([`src/config/DriveModeConfig.h`](../src/config/DriveModeConfig.h)). The wheels
turn in proportion to the pinion's teeth for the same throttle, so after a pinion change
the same cap is a different road speed. Motor → Gearing tells the remote which pinion is
fitted, and each limited mode's cap is multiplied by reference teeth / fitted teeth: on a
16T pinion a cap tuned at 24T becomes one and a half times as large. Full Power is never
changed, a cap never passes 100 %, and the throttle floor is not scaled, because it is
the slowest the motor itself runs smoothly. The Drive Mode screen shows the resulting
percentages. Throttle Feel sits on the same Motor page and is no longer in the
Calibration list.

## Car Battery

Motor → Car Battery tells the remote whether the car runs on 2S or 3S. The charge
percentage and the low-battery warning are worked out for each cell, so both need it. The
motor turns in proportion to the voltage, so the limited drive modes are scaled as in
Gearing: on 3S their caps are two thirds of those on 2S. Full Power is never changed: on 3S
it is half as much voltage again. The car sends only its voltage, so it needs no reflash.

## Saved settings

Drive mode, stick calibration, deadzone / expo / rate, the servo calibration, the pinion
and the car's battery are kept in the remote's flash and survive a power cycle — the stored fields are listed in
[`src/app/persistence/SettingsSchema.h`](../src/app/persistence/SettingsSchema.h).
**Reset Settings** returns all of them to the firmware defaults in `src/config/`.

## Why the wizards work this way

`CalibrationFlow::updateRunning()` swallows `Rhold` before dispatching to the active
wizard. That is what leaves `Rtap` and `R2x` free for each wizard's own steps, and it is
the reason Throttle/Steering Feel could drop its old hold-to-confirm: confirm moved to
`R2x`, and the hold became a uniform cancel.

## Adding a screen

1. Take `NavigationGesture` as an `update()` parameter — never call `readButton()`.
2. `Rhold` means back. Do not repurpose it; a user who has learned it anywhere has
   learned it everywhere.
3. `Rtap` is the one obvious forward action. If a screen needs a second, it is `R2x`, and
   its state must be visible on that screen.
4. Keep the footer ≤ 32 characters and prefix every button gesture with `R`.

## Firmware Update

Flashes either board over WiFi instead of USB. A board in update mode stops driving, blinks
blue and opens its own hotspot. `Rtap` picks the board, `R2x` starts — a double tap, because
neither can be undone from the remote.

1. **Car** — join `RC-Car-Update` on the computer, run `make ota-rx`. The car restarts into
   the new firmware, or back into the old one if nothing is uploaded within two minutes.
2. **Remote** — join `RC-Remote-Update`, run `make ota-tx`. `Rhold` cancels by rebooting.

Do the car first: it is put into update mode over the control link, which a remote already on
newer firmware may no longer be able to speak. USB flashing (`make upload-*`) always still works.

**Rollback.** An uploaded firmware is on probation for `FIRMWARE_PROBATION_MS` (30 s). If the
board resets in that time — a crash, a watchdog trip — it returns to the previous firmware, so
do not power-cycle a board straight after an upload.

**Secrets.** The hotspot password defaults to a value that is in this repository. Copy
[`src/config/LocalSecrets.example.h`](../src/config/LocalSecrets.example.h) to `LocalSecrets.h`
(git-ignored) to set your own, and to give the control link an encryption key. Build both
boards from the same file.
