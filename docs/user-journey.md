# Remote user journey

Every screen on the transmitter is driven by **one button: the right (steering) stick's
click**, on `STEERING_SW_PIN` (GPIO 10). The left stick's click, on `THROTTLE_SW_PIN`
(GPIO 5), does one thing: on the home screen it switches the drive mode.

Timings live in [`src/config/NavigationConfig.h`](../src/config/NavigationConfig.h); the
recognizer is [`src/drivers/controls/NavigationGestureLogic.h`](../src/drivers/controls/NavigationGestureLogic.h),
covered by `test/test_navigation_gesture_logic/`.

## Gestures

| Gesture | On screen | Timing | Meaning |
|---|---|---|---|
| Tap | `Rtap:` | press < `NAV_LONG_PRESS_MS`, acts `NAV_DOUBLE_TAP_WINDOW_MS` after release | Primary — go in, advance, toggle |
| Double tap | `R2x:` | second press within `NAV_DOUBLE_TAP_WINDOW_MS` (280 ms) of the first release | The screen's secondary action |
| Hold | `Rhold:` | fires at `NAV_LONG_PRESS_MS` (1 s), while still held | Back / exit / cancel — identical everywhere |
| Swipe right | `R>:` | right stick pushed right for `NAV_GESTURE_MIN_HOLD_MS`; once per push | Open the row under the cursor |
| Swipe left | `R<:` | right stick pushed left for `NAV_GESTURE_MIN_HOLD_MS`; once per push | Back, the same as a hold |

Swipes exist only where the right stick is not steering: the menu pages and
the screens opened from them. Home, Debug Info and the calibration wizards
keep the stick for the car, and Safety Stop ignores both sticks, so none of them swipe.

The **`R`** prefix marks the right stick's click, so a footer reads unambiguously against
the left stick's `Y:move`. Two consequences of the recognizer are worth knowing:

- A single tap is **withheld for 280 ms** so it cannot fire ahead of a double tap. This is
  why every tap has a slight, deliberate lag.
- A completed hold **swallows the release**, so backing out never also selects something.

The hold is a full second on purpose: the button sits under the driving thumb, and
cancelling a calibration wizard discards work.

Gestures are sampled once per loop tick in `main_transmitter.cpp` and passed down as a
parameter. No mode reads the button itself, so none can steal a press edge from another,
and a gesture is a one-tick event — a held button never re-fires.

## Sleep

Left alone for two minutes, with both sticks at rest and the button
untouched, the remote goes to sleep: the screen says how to wake it and goes dark after
`SLEEP_NOTICE_MS`, and radio and status light are off. Move or click a stick to wake it.
It then starts as after **Reboot** and rejoins the car. Under System,
**Auto Sleep** switches this off and on again, and **Sleep After** sets the time, from 30
seconds to 5 minutes in steps of 5 seconds. Both are saved.

- The car hears nothing from a sleeping remote, so its failsafe holds the motor at neutral.
  After waking it drives only once the throttle has been centered.
- A stick held off center counts as use, so the remote never sleeps while it drives the car.
  Throttle Test keeps it awake too.
- It stays awake in **Safety Stop**, **Firmware Update** and a screen cleaning.
- Sleep saves the battery but is not off: the power light stays lit. Use the switch to put
  the remote away.

Values: [`src/config/SleepConfig.h`](../src/config/SleepConfig.h).

## Drive mode on the home screen

Once the car is ready, a click of the left stick switches to the next faster drive mode, and
from Full Power back to Turtle. The mode is saved.

- It works only with the throttle near its center. A press while driving does nothing, also
  when the stick comes back to the center before it is let go.
- While the stick is held down there, the car gets neutral, so the click itself does not
  move it.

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
               ├─ Throttle ───────────── R> ───→ THROTTLE
               │                                   ├─ Throttle Feel    ¹
               │                                   ├─ Throttle Curve   ¹
               │                                   ├─ Throttle Test    ¹
               │                                   └─ Gearing          (pinion teeth; scales the slow modes)
               ├─ Steering ───────────── R> ───→ STEERING
               │                                   ├─ Steering Feel    ¹
               │                                   ├─ Steering Curve   ¹
               │                                   └─ Servo Alignment  ¹
               ├─ Stick Calibration ¹ (both sticks)
               ├─ Debug Info        ¹ (3 pages; listed only while `DEBUG_MODE_ENABLED` is true)
               ├─ Radio             ¹ ── R> ───→ RADIO
               │                                   ├─ Long Range
               │                                   └─ WiFi Ping
               └─ System ─────────────── R> ───→ SYSTEM
                                                   ├─ Firmware Update  (R2x: chosen board opens its hotspot)
                                                   ├─ Car Battery      (2S or 3S; percentage, warning, slow modes)
                                                   ├─ Auto Sleep       (on or off)
                                                   ├─ Sleep After      (0:30 to 5:00)
                                                   ├─ Screen Clean     (home screen inverted for ten minutes)
                                                   ├─ Info             (on time, driving time, chip temperature, free space)
                                                   ├─ Faults           (what went wrong, also in earlier sessions)
                                                   ├─ Configs          (every saved setting with its value)
                                                   ├─ Version
                                                   ├─ Reset Settings   (R2x: erase)
                                                   └─ Reboot           (5 s countdown; R2x cancels)

¹ Needs the car. While it is not linked the row reads "no car" and cannot be opened.

Rhold  ←──  back one level, from every screen. R< does the same wherever swipes exist.
            A hold on Home does nothing — there is nowhere further back.
```

The home screen's middle names the car's state: `SEARCHING`, `UPDATE` (the car
speaks another link protocol version), `NOT ARMED` or `LINK LOST`. Once ready, a
speedometer shows how much throttle the drive mode allows, and its needle sweeps to the
new value when the mode changes. A different firmware release alone is not a mismatch: boards on different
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
from the last row to the first. The stick is ignored until it has been centered once, so
a thumb still on the throttle does not move the cursor. The same holds the other way: on
leaving the menu the car stays still until the throttle has been let go once.

## Screen by screen

The panel is 128×64. The footer uses `u8g2_font_4x6_tf` at 4 px per character, so a footer
string can hold at most **32 characters**.

| Screen | Level | `Rtap` | `R2x` | `Rhold` | Left stick | Footer |
|---|---|---|---|---|---|---|
| Home | root | open menu | — | — | live throttle; click: next drive mode | `Ltap:mode  Rtap:menu` |
| Menu, Throttle, Steering, Radio, System | menu | — (`R>` opens the row) | — | → one level up | Y: move cursor | `Y:move R>:open R<:back` |
| Drive Mode | mode | apply highlighted row² | — | → menu | Y: move cursor | `Y:move Rtap:set R<:back` |
| Gearing | mode | save the shown pinion | — | → menu | Y: one tooth up / down | `Y:+/-1T Rtap:save R<:back` |
| Car Battery | mode | save the shown battery | — | → menu | Y: one cell up / down | `Y:+/-1S Rtap:save R<:back` |
| Safety Stop | mode | — | — | → menu | ignored | `Rhold:exit  sticks ignored` |
| Long Range | mode | toggle PHY | — | → menu | — | `Rtap:toggle  Rhold:exit` |
| WiFi Ping | mode | reset stats | — | → menu | — | `Rtap:reset  Rhold:exit` |
| Debug Info | mode | next page | toggle trace¹ | → menu | drives the car | `Rtap:page R2x:toggle Rhold:menu` |
| Stick Calibration | wizard | next sweep | — | cancel | swept to both stops | `lo… hi…  Rtap:next` |
| Servo Alignment | wizard | next step; saves on the last | swap steering direction¹ | cancel, nothing saved | Y: adjust trim, then each travel limit | `Y:adj  Rtap:next` |
| Throttle Test | wizard | stop the motor | — | → menu | Y: raise / lower throttle | `Y:+/-…%  Rtap:stop  Rhold:exit` |
| Throttle/Steering Curve | wizard | — | save | cancel | one stick drives, the other adjusts | `X:adj R2x:save` |
| Throttle/Steering Feel | wizard | next setting | save | cancel | one stick drives, the other adjusts | `X:adj Rtap:next R2x:save` |
| Calibration result | pause | → menu | — | → menu | — | `Saved.  Rhold:back` |
| Reset Settings | mode | — | erase saved settings | → menu | — | `R2x:erase  Rhold:cancel` |
| Firmware Update | mode | switch car / remote | chosen board → update mode | → menu (reboot once the remote is updating) | — | `Y:move R2x:start Rhold:back` |
| Auto Sleep | mode | on / off, saved at once | — | → menu | — | `Rtap:toggle R<:back` |
| Sleep After | mode | save the shown time | — | → menu | Y: 5 s longer / shorter | `Y:+/-5s Rtap:save R<:back` |
| Screen Clean | mode | skip | skip | skip | skip | `Touch to skip` |
| Info | mode | next page | — | → menu | — | `Rtap:page R<:back` |
| Faults | mode | — (`R>` opens the fault) | on a fault: clear the list | → back | Y: move cursor | `Y:move R>:open R<:back` |
| Configs | mode | — | — | → menu | Y: scroll | `Y:scroll R<:back` |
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
It also stops where the servo's own pulse range ends, which comes sooner on one side once
the trim is not zero.
The car has no storage of its own: trim and both limits ride on every command frame.

## Feel and Curve

Under Throttle and Steering, two screens each shape how the stick turns into throttle or
steering. The car follows the stick while you change them, and the other stick adjusts.

| Screen | Setting | What it does |
|---|---|---|
| Feel | **Deadzone** | The first bit of stick travel does nothing. Raise it until the car stays still with the stick released |
| Feel | **Rate** | The most the stick can give. Lower it for a slower car or a wider turn |
| Curve | **Expo** | Bends the curve. Above 0 the stick is gentler near the center, below 0 sharper. Full stick always gives the same |

The Curve screen draws the output over the stick's travel, with a dotted line for a straight
response and a dot where the stick is now.

| Expo | Quarter stick | Half stick | Full stick |
|---|---|---|---|
| -50 % | 41 % | 69 % | 100 % |
| 0 % | 25 % | 50 % | 100 % |
| 50 % | 13 % | 31 % | 100 % |
| 100 % | 2 % | 12 % | 100 % |

Around 30 % is a good start if the car feels jumpy when you pull away or steer. The drive
mode caps the throttle on top of this.

## Gearing

The slow drive modes are caps on throttle, tuned on a `DRIVE_MODE_REFERENCE_PINION_TEETH`
pinion ([`src/config/DriveModeConfig.h`](../src/config/DriveModeConfig.h)). The wheels
turn in proportion to the pinion's teeth for the same throttle, so after a pinion change
the same cap is a different road speed. Throttle → Gearing tells the remote which pinion is
fitted, and each limited mode's cap is multiplied by reference teeth / fitted teeth: on a
16T pinion a cap tuned at 24T becomes one and a half times as large. Full Power is never
changed, a cap never passes 100 %, and the throttle floor is not scaled, because it is
the slowest the motor itself runs smoothly. The Drive Mode screen shows the resulting
percentages. Throttle Feel sits on the same page.

## Car Battery

System → Car Battery tells the remote whether the car runs on 2S or 3S. The charge
percentage and the low-battery warning are worked out for each cell, so both need it. The
motor turns in proportion to the voltage, so the limited drive modes are scaled as in
Gearing: on 3S their caps are two thirds of those on 2S. Full Power is never changed: on 3S
it is half as much voltage again. The car sends only its voltage, so it needs no reflash.

## Saved settings

Drive mode, stick calibration, deadzone / expo / rate, the servo calibration, the pinion,
the car's battery and both sleep settings are kept in the remote's flash and survive a power cycle — the stored fields are listed in
[`src/app/persistence/SettingsSchema.h`](../src/app/persistence/SettingsSchema.h).
**System → Configs** lists them all with the values in force. **Reset Settings** returns all of them to the firmware defaults in `src/config/`.

## Screen Clean

An OLED pixel dims with every hour it is lit, so the parts of the home screen that never
change burn in over time. That cannot be undone, only evened out: the cleaning shows the home
screen inverted and a little dimmer, which lights the pixels that are usually dark.

- **By itself**, for one minute after switching the remote on. A notice announces it. Waking
  from sleep does not start it again.
- **By hand**: System → Screen Clean, for ten minutes. Run it if parts of the home screen
  shine through in the menu.

Leave the remote alone meanwhile; the car gets neutral. A touch skips the rest. The sticks
drive the car only after they have been let go, so skipping does not set it off.

Values: [`src/config/ScreenCareConfig.h`](../src/config/ScreenCareConfig.h).

## Info

System → Info remembers how the remote was used. `Rtap` turns the page.

1. **On time** — how long this session has lasted, and the four before it.
2. **Remote** — how long it has driven the car in all, and the chip's temperature now and
   as the median of this session. Below it the remote's MAC address, which the car's
   firmware must know (`TRANSMITTER_MAC`).
3. **Chip by session** — the median temperature, a bar for each of the last five sessions, the oldest on the left. The
   remote has no clock, so it counts sessions, not days.
4. **Free space** — what is left of the chip's room for firmware, for settings and logs, and
   of its memory.

A session lasts from switching the remote on to switching it off. A restart or a sleep does
not end it, and time asleep does not count. Driving counts while the throttle is off center and the car is ready. The record
is saved every minute while both sticks rest, so switching off loses a minute at most, or
more after driving without a pause. Sessions under a minute are not kept.

The sensor sits inside the chip and reads warmer than the board or the case. It is good for
comparing one session with another.

## Faults

System → Faults keeps the last twelve faults of the remote and the car in the remote's chip,
also after switching off. The car's come from its reports, so only while the two are linked. `R>` opens one with
its explanation; `R2x` there clears the whole list.

| Fault | When |
|---|---|
| Remote restart, Car restart | After a crash, a watchdog trip or a brownout, with the reason |
| Link lost | The car was silent for more than a second and came back without a restart |
| Car lost power | The car lost power and was back within `CAR_POWER_GAP_LONGEST_MS` |
| Car signal gap | The car's failsafe held the motor for a moment, too short to lose the link |
| Bad channel | At least `LINK_LOSS_WARNING_PERCENT` of the commands did not arrive |
| Not compatible | The car sends packets of another protocol version |

The right column says in which session it happened. A fault that came several times in one
session is listed once; opening it shows how often. Switching the car off is not a fault. For the lines that led up to one, see the
serial log.

## Why the wizards work this way

`CalibrationFlow::updateRunning()` swallows `Rhold` before dispatching to the active
wizard. That leaves `Rtap` and `R2x` free for each wizard's own steps, and a hold
cancels in every one of them. Feel and Curve therefore confirm with `R2x`.

## Adding a screen

1. Take `NavigationGesture` as an `update()` parameter — never call `readButton()`.
2. `Rhold` means back. Don't give it another meaning: it works the same on every screen.
3. `Rtap` is the one obvious forward action. If a screen needs a second, it is `R2x`, and
   its state must be visible on that screen.
4. Keep the footer ≤ 32 characters and prefix every button gesture with `R`.

## Firmware Update

Flashes either board over Wi-Fi instead of USB. A board in update mode stops driving, blinks
blue and opens its own hotspot. `Rtap` picks the board, `R2x` starts — a double tap, because
neither can be undone from the remote.

1. **Car** — join `RC-Car-Update` on the computer, run `make ota-rx`. The car restarts into
   the new firmware, or back into the old one if nothing is uploaded within two minutes.
2. **Remote** — join `RC-Remote-Update`, run `make ota-tx`. `Rhold` cancels by rebooting.

Do the car first: it is put into update mode over the control link, which a remote already on
newer firmware may no longer speak. USB flashing (`make upload-*`) always works.

**Rollback.** An uploaded firmware is on probation for `FIRMWARE_PROBATION_MS` (30 s). If the
board resets in that time — a crash, a watchdog trip — it returns to the previous firmware, so
do not power-cycle a board straight after an upload.

**Secrets.** The hotspot password defaults to a value that is in this repository. Copy
[`src/config/LocalSecrets.example.h`](../src/config/LocalSecrets.example.h) to `LocalSecrets.h`
(git-ignored) to set your own, and to give the control link an encryption key. Build both
boards from the same file.
