# 3D-printed parts: print file, 3D model, assembly guide

Read this before changing anything in `3d-prints/`, the car's 3D model, or `parts.txt`.
It holds what the files do not say: decisions, reasons, tested fits and traps. Facts the files state (plate lists, screw counts, step texts) stay in the files.

Each fact below is marked where it matters: **tested** (printed and tried by the owner), **measured** (by the owner), **assumed** (never checked on the real car).

## What is where

| Thing | Where | Notes |
|---|---|---|
| Print file | `3d-prints/esp32-rc-car.3mf` | The one Bambu Studio project for every part of the car, one plate per part group, numbered in the order of the guide: the build first, optional parts from plate 23. A 3MF is a zip: plate names are `plater_name` in `Metadata/model_settings.config`. A plate name may not hold `<>:/\|?*"`: Bambu Studio then stops with an error (**tested**). |
| Remote's print file | `3d-prints/esp32-rc-remote.3mf` | The remote's fourteen plates, the three test plates first ("Fit test 1 - …", with a dash because of the colon), then front, joystick parts, back panel and the rest, the QR code tile last. A file of its own because Bambu Studio takes at most 36 plates: it crashes on a file with 37 (**tested**), and the car's has 35. |
| Assembly guide | `3d-prints/assembly-guide.html` | The car's guide and the site's front page. Generated from `3d-prints/guide-src/` (see Building the guide) and never edited by hand. Menu, the same in both guides: 3D guide (asks car or remote; the chosen one has Steps and Print files, and beside them a switch to the other), Accessories, Parts List and Wiring (both show the car and the remote), and a link to the repository on GitHub. Pushed to `main`, it is deployed to GitHub Pages by `.github/workflows/assembly-guide-pages.yml`. |
| Remote's guide | `3d-prints/remote-assembly-guide.html` | The remote's guide, generated in the same build from `guide-src/remote/`, with the car guide's template and viewer. |
| Bought parts | `parts.txt` (repo root) | Single source for names and prices. The Parts List reads it at build time: one table for the CAR group, one for the REMOTE group. One line per part and price, no prose. `*` = estimate, `-` = no price yet. |
| CAD model | Private claude.ai 3D Builds artifact titled "ESP32-S3 rain case" | The title is historical: it holds the whole car. Parts, joints, poses, strength tests and build steps. Find it with the artifact tools; it is not in the repo. |
| CAD exports | `3d-prints/cad/` | STEP files generated from the CAD model for the owner's CAD software: one per printed part in `parts/`, plus assemblies. `PARAMETERS.md` lists each part's named sizes. Regenerate after a change; a STEP has no feature history, so sizes are changed in the model. |
| Remote's CAD model | Private claude.ai 3D Builds artifact titled "RC car remote" | The handheld remote's case, separate from the car's model. Exports: `3d-prints/cad/remote/`, with its own `PARAMETERS.md`. |
| Upstream | <https://github.com/HydranceAK/Upgraded-100km-h-3d-Printed-RC-Car> | STEP files of the original car, the reference for its geometry; its bill of materials, link to its manual. None of its files are in this repo. Personal-use notice: credit it, and ask the owner before adding more of its files here. |

Every part file in the CAD model carries `why:` notes (the reason for a size) and `rough:` notes (a size that was never measured). Read the part before changing it; keep both kinds of note true.

## The car

Parts of this project are changes and additions to HydranceAK's "Upgraded 100 km/h 3D Printed RC Car" (4WD, shaft drive, HSP 94111-type metal gearboxes).

- Weight: 3.2 kg without the front bumper (**measured**).
- Wheels (seller's data): 130 mm across, 67 mm wide, 12 mm hex, 4 mm bore, 723 g for the four. The tire's inner side is about 89 mm from the car's centre line (from a photo); the wheel's offset is **assumed**.
- Motor 3650, 3900 KV; 60 A ESC whose 5.5 V BEC powers servo and board; 2S or 3S LiPo.
- Gearing: 64T spur; the firmware's reference pinion is 24T (`src/config/DriveModeConfig.h`); gearbox ratio 38:13 (**measured**: the owner counted 38 teeth on the ring gear and 13 on the drive gear). The gearboxes are complete HSP 94111-type units with plastic housings.
- Centre shaft: plain 5 mm carbon rod with two 5-to-5 mm couplers, one at the front gearbox's input, one at the spur gear's shaft. The base car's cupped shaft is not used.
- The hex key does not reach the front coupler with the steering on (**tested**). The steering base's floor runs under the shaft, so the base cannot go on after it either (from the model): the guide screws the base down, then fits the shaft, then the rest of the steering. That the key reaches with only the base on is read from the model.
- The car has no voltage sensor yet, so the guide calls it optional and the remote shows no reading for the car. Its place in the car is not designed.
- On 3S, 16T comes out at about 80 km/h and 40 to 50 A; 21T at about 70 A, over the ESC's 60 A (calculated from the guide's 2S table).
- Pinion bore 3.175 mm; gears module 0.6 (**measured**).
- Wheel drive: four 89.5 mm steel dog bones with four wheel stub axles (one bought set); 12 mm hex adapters, set of four.
- Steering servo 25 kg, with the arm that came with it. Wheels steer about ±20° (inside wheel 25°).
- Suspension travel used in every clearance check: body 20 mm down, 15 mm up. Shocks 100 mm.
- Hub bearings 5 × 10 × 4 and 10 × 15 × 4 mm. The hubs' seat for the 5 × 10 × 4 bearing was a bit too tight in the owner's print (**tested**) and is 0.1 mm wider since 2026-12-30: 10.3 mm in the front hubs, 10.1 mm in the rear ones. The gearboxes' seats for the same bearing are 10.1 mm (not printed yet at that size). The large bearing's seats copy the base car's hubs, whose fit is **tested**; keep those sizes.
- Left and right are as seen from behind the car. The motor is at the rear.

## The remote

The owner's own case design (V3), redrawn slimmer and with grips. Wired part by part, without a circuit board, so room for wires comes before thinness.

- Power: flat battery → its plug on the Adafruit bq25185 charging board → on/off toggle → the ESP32's 5V pin. There is no debug switch.
- Battery: PKCELL LP785060, 2500 mAh, at most 62.5 × 50.5 × 8.1 mm (maker's drawing), leads and protection board at one short end. The pocket leaves 1 mm for soft foam tape.
- Sticks: HW-504 modules, sizes read from the owner's photos. Each is built in with the front face down: the spacer snaps onto the posts, the front lies on the centering tool, the stick goes between the tool's fingers, then clamp and two M3×8. The first tool, a square funnel over the metal body, did not fit, and the second, a cone for the round hole in the metal top, gave no feel (both **tested**). The third grips the bare stem with four fingers. With 3.0 mm between them the stem went in too tightly (**tested**, 2026-12-31), so it is 3.1 mm since then.
- The board's four corners sit in the clamp's seats, inside low lips. The first clamp's hollow, meant for the solder joints only, looked like the board's seat, and the board slipped off its corners twice (**tested**). The new clamp holds with about 100 N, about half after a year (calculated); retightening adds nothing. So the hot glue dabs beside each plug are part of the design, not optional.
- The joystick test passed (**tested** by the owner, 2026-12-31): with cap and ring on, the stick hits nothing, although the drawn cap overlaps the potentiometers by 0.9 mm. The drawn cap is wrong there, not the mount. With the owner's HW-504 joysticks 3 mm is right: one single 3 mm spacer per stick is the standard, 1 and 2 mm are for other joysticks. The first spacers lay loose and slipped, so the new ones snap onto the posts.
- The stick ring comes in four openings, 25 to 28 mm, for the reader to pick from (the owner's wish, 2026-12-31). It rises toward the cap like /-\, not down like a funnel, and hides the joystick under it. It sits above the cap's widest part, so it only has to pass the thumb plate, and it goes on last. The neck limits the opening: with the drawn cap 26 mm clears full tilt (33°) with 1 and 1.4 mm spacers, 27 mm with 2 and 3 mm, and 25 mm with none (calculated; not printed yet). One to four slots underneath tell the size.
- Spacers of 1, 1.4, 2, 3, 4, 5 and 6 mm between post and board set each joystick's height (the owner's wish, 2026-12-31). They snap onto the posts and into each other (**tested**, 2026-12-31: they lock together), and the heights add up; the 1 and 1.4 mm ones have no room for a groove and go last, next to the joystick. The triangle faces the front, the number the joystick. 1, 3 and about 5 mm were fine in the joystick test (**tested**; the 5 mm may have been a stack). In the closed remote 4 mm in all is the most: with 5 mm the clamp overlaps grip and back panel by 0.6 mm (calculated). M3×8 up to 3.4 mm, M3×10 for 4 and 5, M3×12 for 6 and 7; a longer one can hit the pocket's floor. Three ribs hold a ring well enough to test it; for good it is glued in with three small drops of glue for 3D prints (the owner's wish).
- Screen, switch and green power light fit their seats (**tested** by the owner, 2027-01-01; which print was used was not stated).
- The remote's ESP32 is Waveshare's ESP32-S3-DEV-KIT: one USB-C port in the middle of its end, a hole in each corner (confirmed by the owner, 2027-01-01). The front's lips hold exactly those corners. The first front held it too tightly (**tested** by the owner, 2027-01-01): solder under the board lifts it against the lips' slopes. Since then it has 0.9 to 1 mm of play both ways, also when lifted by 0.8, and a hollow for a flat screwdriver next to the screen; not printed yet. The car's board is another one, with two USB ports near the corners: it does not fit here.
- The screen comes with its plug soldered on, so the guide never shows it being plugged in; hot glue there is optional (the owner's correction, 2026-12-31).
- Plugs are JST XH, on the sticks and upright on both long edges of the ESP32. **Hot glue holds every plug, 3 mm thick at most** (the owner's wish: a loose plug made a stick jump). Hot glue is for the remote only; on the car only LEDs may get it. The owner prefers it to cable ties.
- Heat (calculated, rough: ±5 °C for the ESP32, ±10 for the charging board; not measured): in a 25 °C room the plastic under the ESP32 gets to about 46 °C. The charging board is the hot part: at its 1 A its posts and clamp get to 65 to 69 °C, where PETG softens; at 500 mA (the jumper on its back cut) about 54 to 57. More vents would change almost nothing, since the heat leaves through the walls.
- The grips rest on the front's flat shoulder, not on its tongue. The first groove was exactly as deep as the tongue, so a grip could sit too high (the owner's print, 2027-01-01); now 0.4 mm is free above it and about 0.2 on each side. Without the soft band a gap of 3 mm is right.
- Room for glue and wires: filled in the model with 3 mm of glue and the owner's loose wiring, the case closes; with 5 mm it does not. The tightest places are the ESP32's plugs (glue on top only) and the switch's tags. Check that fill again before making the case slimmer.
- The remote has no protection in the firmware against a loose stick wire; the owner chose the hardware fix.
- Lettering: the fit test's 2 mm numbers were unreadable in print (**tested**, 2026-12-31). Digits 5 mm high and about 0.6 raised, in the plate's own white, were hard to read too. So letters are at least 6, better 7 mm high, with strokes of 1.2 mm and a relief of 1.0 mm, and fewer characters rather than smaller ones. That the slice holds every letter proves nothing: look at the sliced lines at real scale. Inside the front there is no room for names that large, so + marks 3V3 and − marks GND.
- Fit test, printed by the owner (**tested**, 2026-12-31): the pixel is about 0.07 mm loose in its pocket, the lever connector about the same in its frame. The pixel has ribs of 0.20 mm since then (5.10 across), the pockets stayed; the connector fell out of its frame (**tested**, 2026-12-31): the lips hardly reached over its edge. Since then it clicks under a stiff hook and a springy arm with a hook (the owner's choice), calculated to hold 10 to 20 N; not printed yet. The shape of its upper edges is read from a drawing of a bigger WAGO.
- Ground and 3.3 V are shared through WAGO 221-413 connectors, one of each per side (the owner declined larger ones). They go in before the joysticks: the right stick's clamp covers the edge of the one below it.
- The firmware is loaded over USB, which also powers the board (the owner's wish, 2026-12-31): a tip in the step that fits the ESP32, while its port is free, and a step of its own before the battery goes in for readers who missed it. By then the charging board covers the port and has to come out.
- The back panel (two M3 screws, caps with a dot) comes off with the battery on it and opens the way to battery plug, charging board and ESP32. A stick or a WAGO also needs the grips off. The ESP32's own USB port is free only while the charging board is out.
- Thickness: about 3.7 mm less at the lower edge is possible; then the charging board's terminal sets it, and about 30 cm³ of room for wires is lost.
- All 12 insert posts are 10.0 mm round at the top. Keep the posts' tops when the front changes. Two screw cylinders (PETG, the owner's idea, 2026-12-31), one for M3 and one for M4, slip over them right after the iron: an M3×25 or M4×25 turns about three turns into the hot insert, its thread centers the insert and the head pulls it flat against a stack of metal washers (three M3, four M4) that keeps the brass off the PETG. Calculated: usually 0.05 mm off the middle, 19 of 20 under 0.10, 0.3° off straight; not printed yet. They replace a tool that only pressed: inserts ended up 0.1 to 0.2 mm off the middle with it (**tested**, 2026-12-31). The insert now ends level with the post's top instead of 0.4 mm below, because the washers lie on the post, so the plastic holds an estimated 15 % less of its knurl. The owner declined wider screw holes in clamps, spacers, panel and grips, a press, and a block with set screws. The insert is checked with a screw, because a crooked one is hard to see (the owner's wish). Plate 2 holds both cylinders and a practice piece with two M3 and two M4 posts (the owner's wish, 2026-12-31); its holes copy the front's, so it changes with them.
- The joystick test stays in the guide for good (the owner's decision, 2026-12-31): it lets every reader check their own joystick before printing the big front.
- Plates 1, 2 and 3 make up one chapter, Fit test: each step is one test and shows what to do, how it looks when it's right and when it's wrong, and what to do then (the owner's wish, 2026-12-31). Every piece on these plates needs a test in it.
- The joystick mount test and the corner test are cut out of the front in the CAD model, so both are exported again whenever the front changes. The test plates stand alone, so parts repeat (the owner's wish, 2026-12-31): plate 3 holds the test piece, one clamp, one centering tool and one of each spacer and ring. Plate 5, after the front, holds the joystick parts for both sides, two of each size; the reader removes the sizes not needed.
- QR code tile on the back (the owner's wish, 2026-12-31): it opens the site. A pocket for it would need a 60 mm bridge, so it lies on the panel and stands out 1.4 mm, held by four pins that a hex key pushes out from inside. The printer pauses at 1.2 mm (`Metadata/custom_gcode_per_layer.xml` in the print file, type 1) and the owner changes white to black by hand; a tool change would only work with an AMS. Read from the sliced lines with a QR reader, not printed yet.
- Eight screw seats (stick clamps, board clamps, panel) print closed by a 0.3 mm skin, pushed through once with a hex key.
- Four frames for the screen, for the reader to pick from (the owner's wish, 2026-12-31): slim, pixels, cone and round, the first one. All use the same four screws and lie on the same spot. The three new openings are 59.2 × 33.3 mm, about 1 mm smaller than the round one's; where the lit area sits under the glass is taken from a data sheet. The guide draws the slim one.
- The screw caps print with `elefant_foot_compensation` 0: at 0.15 their visible face came out about 0.3 mm smaller than the hole.
- The screen's cover keeps M2×6 screws in plastic. M2 inserts were rejected: only 0.7 mm would remain behind the visible face.
- PETG, except the band and the screw caps (TPU 95A): screws clamp PETG on PETG only, because TPU creeps; that includes the height spacers under the joysticks. The grips are PETG because a TPU shell was heavier and floppy at the top.
- One 5.2 mm hole above the screen, for the green power light. A second one with a printed stopper is gone (the owner's decision, 2026-12-31): an RGB light there would only have repeated the screen, and with the remote off it could not show the charging.
- Vents sit in the short sides, not in the top edge: rain (the owner's wish).
- The front's face is what people see (the owner's wish, 2026-12-31: highest quality). The front and the corner test print in 0.2 mm layers, with one outline on the first layer, so the lines run evenly to every edge. 0.1 mm layers in the slanted edge were tried side by side and dropped (**tested**, 2027-01-01): more stringing, a worse edge, ragged floors in the pixel pockets, and almost two hours longer. Two faint lines in the edge, at 1.4 and 3.0 mm, come from the shape: the pocket floors start and the solid floor ends there. After a black print, something white comes first, so no black gets into the face. Layer ranges (`Metadata/layer_config_ranges.xml`) count the objects from 1; the print-tools renumber them.
- `elefant_foot_compensation` is 0 for the front and its test pieces. At the usual 0.15 the first layer shrinks under the bevel, and only 17 % of the second layer's outer line rests on it.
- Shrinkage is one setting, `shrink`, 0.3 % **assumed**. The fit test's 50.00 mm side came out at 49.94 (**measured**, 2026-12-31), so about 0.12 % in black PETG. Left at 0.3 %: seats for bought parts come out up to 0.13 mm longer than meant at the screen, which does no harm.

## Printing rules

Printer: Bambu Lab P2S, 0.4 nozzle, bed 256 × 256 mm, textured PEI. PETG for everything except the parts marked TPU 95A (both front bumpers, rear step bumper, V snow shovel, plow edge strips).

- Every part prints without brim and without supports. A brim on the motor mount did not peel cleanly (**tested**), so shapes are designed to stand alone: bridges rest on both ends, holes that open sideways stay small, tall parts get a wide enough foot.
- The first 1.2 mm above the bed is vertical. A wall that slopes outward from the bed curled up on this printer (**tested**).
- **Trap: the project's global settings are not what prints.** Globally the file shows an 8 mm brim and 120 mm/s outer walls. Each object carries its own overrides: `brim_type no_brim`, supports off, 4 walls (6 on a few), 100 % zig-zag infill, 6 top and bottom layers, seam at the back; and on parts whose edges or fit matter, `outer_wall_speed 50` with `outer_wall_acceleration 2500`. Give every new object the same overrides, copied from a neighbor of the same kind.
- Filaments in the file: 1 and 2 PETG, 3 PETG with longer retraction and wipe (for the print-in-place steering links, which strung with the stock profile), 4 TPU 95A (230 °C, bed 35 °C). The TPU bumper stuck to the bare textured plate so hard that it would not come off (**tested**): put glue stick on the plate as a release layer before a TPU part.
- A part wider than the bed lies corner to corner: both front bumpers 308 mm, V snow shovel 320 mm (6.5 mm to spare, so clump detection stays off for that plate).
- Check each new or changed plate by slicing it and reading the layers: nothing starts in the air, the slicer gives no warning, time and grams are recorded in the guide's plate table. A long line that `inair.py` flags is looked at in the model, not judged harmless: on the off-road bumper it was a 0.25 mm slit, and a 55 mm strip of wall above it started in the air. Only plate 21 keeps a warning (floating regions): the ball in the servo link's upright eye is loose on purpose.
- Spend little filament: simple shapes, and a small test piece with the size printed on it before a large part whose fit is unknown.

## Hardware conventions

- Cap-head screws (DIN 912) only, M3 and M4, each named by exact size (`M3×12`). Lock nuts DIN 985. Cable ties instead of hose clamps.
- Heat inserts: Ruthex RX-M3x5.7 and RX-M4x8.1. The M4 insert is 6.34 mm across (**measured**). A pocket is at least 1 mm deeper than its insert.
- Captive screws (bumper, V shovel, plow mount): a 2 mm long ring inside the screw hole holds an M4×16 so it hangs until screwed in. Ring 3.0 mm in TPU (**tested** on a strip of 3.0 to 3.8). Ring 3.4 mm with a 15° lead-in cone in the PETG plow mount (**assumed**: an M4 thread's root is 3.24 mm, so 3.0 would have to be cut by the screw).
- Sliding fit on 45° faces (accessory rail): 0.25 mm play. 0.15 was too tight.
- Parts that work stay as they are: change the fewest printed parts, so little is reprinted.

## Handling the print file

The owner also saves this file from Bambu Studio, sometimes from a window opened before the last change, which silently drops newer plates.

1. Keep a reference copy of the file as last written by you, outside the repo.
2. Before overwriting, compare the file with that copy. If they differ, the owner saved it: find what they changed and keep it.
3. After writing, check that every untouched plate still slices to the same time and grams.
4. Reopen it with `open -n -a BambuStudio <file>` and tell the owner which window is current, by its start time. Leave their other windows open.
5. Starting a print is the owner's act. Slice with the command line (`BambuStudio --slice`), never from their printer queue.

## Design process

**CAD first, always (the owner's rule).** Every new part and every change to a part is made in the CAD model, as a solid with named sizes. The print file's meshes are exports of it and are replaced, never edited. After each change, export that part's STEP again into `3d-prints/cad/` and refresh `PARAMETERS.md`, so the owner can open and adjust the part in their own CAD software (Fusion).

1. Say in plain words what the part is, then draw it in the CAD model first. It goes into the print file and the guide after the owner has seen it there and said yes.
2. Take dimensions from the upstream STEP files and from the CAD model. The owner is not asked to measure.
3. Before calling a design ready, check it the way it will be used:
   - printing: nothing in the air, first 1.2 mm upright, fits the bed;
   - fit: hole sizes, insert pockets, a tool's path to every screw;
   - motion: drive moving parts from their servo through the full range, move the suspension through its travel, and look for leverage, dead points and collisions. A steering design once passed a static check and bound on the car because it was never moved from the servo.
4. Report what was calculated, what was simulated and what is only estimated, each as such.

Weak links (the owner's rule, 2026-12-29): some printed parts are left weak on purpose, so a crash breaks a cheap part that is quick to replace and not an expensive one (servo, motor, ESC, board, differentials, shocks). Before making a part stronger, ask what breaks next if it holds. `guide-src/crash.py` holds each part's calculated strength and prints the order (`python3 crash.py`); a redesigned part gets its new figure there. All figures are calculated. What gives first, on purpose:
- Servo link: a waist, 146 N along the link, against the servo's 102 N at stall. Keep this link printed when metal links go on: they would pass a hit straight to the servo.
- Shock mounts: a groove across each end, about 170 N of shock push, as the base car's own mount. TPU bump stops do not suit them: with stops they would give from a drop of about 20 cm, so the stops stay off the plates.
- Hubs, front and rear: necks that give at about 206 to 214 N at the wheel in a curb hit, before the arms (330 N) and the bottom plate (290 to 310 N). A broken hub lets the wheel go.
- Front adapter: its jaw walls give before the gearbox bottom splits at its inserts (510 N on one screw).
The gearbox tops hold 234 N (rear) and 272 N (front) of shock push, the lower arms 208 to 216 N.

Settled decisions:
- The side guards (servo-side guard, edge cover) go on last, so nothing they cover has to be reached past them. The gear gap is therefore set with paper and locked by the motor stop before the guard is on; the guard's adjuster only closes up to the mount and backs it while driving.
- Front accessories slide onto one quick connect: a socket that stays on the front gearbox, and an adapter screwed to each accessory, locked by one hand screw. An accessory sits 19.35 mm further forward than on the gearbox itself. The wall bracket holds the car by the same socket; the car goes on and off it without a tool (the owner's wish).
- The side guards stay solid. Checked on the sliced tool paths: with 6 walls and 25 or 40 % infill the servo-side guard keeps about 66 to 87 % of its bending strength at its weakest sections and about 60 % of the bonded area between layers.
- The suspension arms turn on short M4 screws, one from each end of a hinge, in the redesigned bottom plate and gearbox tops.
- The wheel axle stops at the big hub bearing, so the distance from that bearing's stop to the hub's outer face decides whether the pin of the wheel's hex goes into the axle's cross hole. Front 5.5 mm: it goes in (**tested**). Rear 7.0 mm: it did not, with a lip of 1.9 mm nor with 1.0 (**tested**, 2026-12-30 and 31), because the lip does not move the axle. The rear is 6.0 mm since 2026-12-31, as in the base car's own rear hub, with 1.0 mm between the bearings (not printed yet). A part that sits next to a bought one is checked with that part's pins and their way in, not only its outline.
- The rear quick connect carries spoiler and step bumper on one adapter (the owner's wish, 2026-12-30). The printed spoiler fits it unchanged. Its hand screw turns in from below: above, the spoiler's post leaves no room for fingers. Its socket is a part of its own because of that; front adapters fit it too. The spoiler goes on before the bumper, which covers its screws.
- The phone stand's knob is its own part, round and 10 mm wide. The 14 mm knob of the front quick connect reached under the head of the holder's tilt screw, so the hand screw could not come out (**tested** on the owner's car, 2026-12-30). A knob is checked over its whole way out, with a finger's room, not only screwed in.
- Bearings and nuts can be pushed out again (the owner's wish, 2026-12-30), all with the 2.5 mm hex key: the big hub bearing through two holes in the outer face, the small one through two notches in the lip, a lower arm's shock nut through a hole in the underside. One hole for both bearings cut the rear lip's hold from 175 to 78 N, so there are two pairs.
- The lower arms' nut slots are 5.55 mm wide with ribs 5.25 mm apart. At 5.7 mm an ordinary nut turned in the owner's print (**tested**). The plan stays lock nuts; the slot also holds an ordinary one, 2.4 mm thick. The steering base has the old 5.7 mm slot and no way out for its nuts.
- Servo and front half: from the back of the servo's ears to the inner side of its arm, 17 mm takes plate 1; with plate 2, whose posts are 2 mm shorter, that size and the spacers add up to 19 mm (from the model: posts at 45 and 47 mm, the arm at 64 mm from the car's middle).
- The ESC holder fits either way round on the car (**tested**).
- Redesigned versions of the base car's parts go into the repo like the project's other parts (the owner's decision, 2026-12-29), drawn from scratch in CAD and with the credit to HydranceAK kept. Its original files are not added.
- The off-road bumper is a second bumper beside the first, not in its place. It works only on the quick connect: straight on the gearbox the turned tires would touch it. Its guard is for looks and light knocks. The guard's lock nuts need M3×16; with M3×12 the nylon ring is not fully on the thread.
- The front bumper stays 308 mm wide; the owner declined 312 mm (2026-12-28).
- The new shock mounts hold the shock exactly where the car's own do: same screw axis, same face, no material outside the old part's shape anywhere the shock reaches. Hole and nut pocket are the steering posts' (3.2 mm, 5.7 mm across the flats). A row of upper holes was rejected: the shock's cap runs into the pad below. Risers set the height, about 2 mm of ride height for each 1 mm.

## Assembly guide conventions

- The guide builds the whole car from printed and bought parts: a reader starts with nothing. "Optional" is only what the car runs without. No text says that a part is new or untested (the owner's decision, 2026-12-29).
- Concise. Every step follows the printed pieces and the model; nothing is stated that the sources do not show.
- **Pictures before words** (the owner's rule, 2026-12-31): a movement, a way round or a detail is shown as an animation with short captions, or labeled; the sentence keeps only what the picture can't show. One action a sentence, no "it" or "the other one" that could mean two things, and a warning stands before the moment it is needed. Every step was read by someone who did not know the project, and the 40 findings were reworked.
- Everyday language, not formal (the owner's wish, 2026-12-31): contractions, "instead of", "should" for what a check shows. "Must" and "never" only where something breaks or someone gets hurt.
- American spelling: color, tires, center, plow, curb, toward, around.
- One meaning per word: "plate" is a print plate; the steering's own cover is the "cover plate"; the bed is the "build plate"; the car's floor is the "bottom plate"; "battery frame" and "push frame" in full; the thin printed links holding a ball are "tabs"; the phone accessory is the "phone stand", its tilting part the "holder".
- Every heat insert carries its own label, M3 or M4, in two colors; the inserts themselves are brass. All 12 of the remote go in in one step: nothing speaks for a later M4 step, and the practice on an M4 post is part of fit test 2 (the owner's wishes, 2027-01-01).
- In a picture, labels stand clear of the parts with an arrow to them, a screw hangs behind the part it holds, and an insert goes in from above: a part that takes it from below is shown turned over (the owner's wishes, 2026-12-31). M3×8 screws are silver.
- The pin through each wheel axle is shown on its own, before the hex adapter that keeps it in, and lies level so it cannot fall out (the owner's wishes, 2026-12-31). The axle shows its thread, and the wheel nut goes on in a step of its own (the owner's wish). Pin 2 × 10 mm, M4 thread and nut, the adapter's slot and the hole's place are drawn by eye and from a photo.
- What went in stays visible in every later step, each screw and insert too (the owner's wishes, 2027-01-01). `surroundings.py` picks the parts around a step, `fitted.py` keeps screws and inserts with the part they sit in, `holders.py` finds that part from the shapes, so no step lists them by hand. Trap: a part that is missing on the finished car in `car.py` disappears after its chapter. `car.py` says which chapter fits each part, for the turning ones in `TURNING_FITTED_IN`. The wheels are left out there, because the tires would cover the step. Bought parts such as bearings are drawn in every picture that shows their seat open.
- An overview step (`overview=True`) shows the parts and their screws, without nuts, and says "Overview of next steps" in the picture (the owner's wish, 2027-01-01).
- Nothing passes through plastic on its way in (the owner's wish, 2026-12-31). A step that moves parts and hardware brings the parts together first, then the hardware goes in; hardware marked `early` goes in before. In `hardware.py`, `comes_from`, `ways`, `hole`, `early` and `into` say how. Screws that already sit in a part that starts a step apart are named in the step's `rides`, or they float. Work done at the table is `alone`: the car is not drawn around it.
- The opening view of each guide leaves much air around the car or remote, a step a little (the owner's wish, 2026-12-31).
- Required chapters come first, the optional ones after them (the owner's wish, 2026-12-31). The step list and the plate table keep the optional ones in a closed section; while it is closed, Next goes from the last required step to the finished car. The build stops if an optional chapter stands too early.
- A chapter whose part goes on the front or rear quick connect is named "Quick Connect: …" (the owner's wish, 2026-12-31). The Accessories cards take their names from the chapters.
- A step names the screw by size, the side, the tool where it is not obvious, and how tight.
- PETG parts are tightened "until the washer sits flat"; "until the plastic just gives" is for TPU only.
- Steps that need power say: no wheel touching the table (the car is 4WD). Chapters that open the drive line start with unplugging the battery.
- Shop links are plain product addresses (`amazon.de/dp/<id>`, `aliexpress.com/item/<id>.html`) with no tracking parameters. The repo is public.
- Numbers shown on the page are derived at build time (hardware totals from the steps, filament from the plates, prices from `parts.txt`, weight from the measured 3.2 kg, plus what the structure gained since, plus the bumper's plate).

## Building the guide

`cd 3d-prints/guide-src && python3 build.py` writes `../assembly-guide.html` and `../remote-assembly-guide.html`. Plain `python3`, not `-I`: the files import each other. Needs numpy. `mesh.json` is a cache, made again when a print file, an STL or the mesh code changes. View the page through any static server on `3d-prints/`, with `?v=N` to get past the cache. The finished car is `#end`.

Where the shapes come from:
- Printed parts: read from `esp32-rc-car.3mf` at build time. `printfile.py` says which object each guide mesh is and how it turns from the bed into the part's own axes.
- Bought parts and hardware: `stl/`. `bought_meshes.py` draws the drive train, wheels, shocks, motor and some M4 screws from their sizes; the other screws, nuts, washers, keys, the bearings and the wheel axle with its cross hole exist only as files.

Who holds what:
- `template.html`, `app.js`: the page and its styles; the viewer and all behavior, for both guides. `build.py` puts them together with what `car_guide.py` and `remote_guide.py` read; `tables.py` is what those two share. `pages.html`: the car's Print files and Accessories. `parts.html`: the Parts List. `guides.py`: the question "car or remote?" with `pictures/`, which are snapshots of the finished car and remote, taken again by hand when their looks change. `markup.py`: the HTML the build fills in.
- `texts.py`: every word of the chapters. `chapters.py`, `chassis_chapters.py`, `steering_chapter.py`, `metal_links.py`, `geargap.py`, `attachments.py`, `motor_mount.py`, `side_guards.py`, `plow.py`: their pictures, step for step.
- `spec.py`, `hardware.py`: sizes and places; every screw, nut and insert. `chassis.py`: the printed structure in its place. `car.py`: the whole car, and which chapter fits each part. `motion.py`, `steering.py`, `suspension.py`, `drivetrain.py`: how it moves.
- `plates.py`: what the print file cannot say: time, grams, chapters. `acc.py`: the Accessories cards. `bought.py`: links and notes for `parts.txt`, and `DRAWN`, which maps a drawn mesh to its row.
- `quick_connect.py`: the front quick connect, the wall bracket, and the step that slides an accessory onto the socket.
- `phone.py`: the phone in the phone stand, drawn switched off so its screen side is plain to see (the owner's wish).
- `offroad.py`: the off-road bumper with its LEDs and wires.
- `tail.py`: the rear quick connect with the step bumper and the spoiler, its LEDs and wires.
- `wiring.py`, `wiring.json`: the Wiring page. The GPIO numbers come from the firmware's pin maps, the diagrams from `docs/wiring-*.svg`, whose groups carry `data-part`. The build stops when a part or its pin is missing in its diagram.
- `remote_guide.py`: the remote's guide, with its plates' time and grams. `remote/texts.json` holds its words (a test's `expect` becomes the ✓ and ✗ results on its card; the picture's ✓ and ✗ labels are the `marks` with a third entry), `drawings.json` and `meshes.json` its pictures and played procedures (glue gun, hands, screw cylinders), `pages.html` its Print files, `paint.json` the Colors panel: parts, designs, palette. The pictures were recovered from a finished page whose generator is lost, so a changed part's mesh is packed again with `mesh.py`'s `packed()` and replaced in `meshes.json`, in the assembly's axes. The remote's plates are not read for its shapes. Inserts and screws of earlier steps are added at build time, so a step's `old` stays empty; not where the front is turned over (`r` set): there the step lists them as parts. Hot glue is white and see-through (`pane`), pins dark gray, and every plug shows its wires (the owner's wishes).
- `soldering.py`: the heat inserts with their grooves, for both guides, and the soldering iron with its brass insert tip and a screen that shows 240 °C (the owner's wishes, 2026-12-31). Only the inserts' outer sizes are Ruthex's; grooves and iron are drawn by eye.
- `moving.py`: the played ways of the car's steps. `picture_aids.py`: labels and dimension lines in the pictures; run on its own, it writes their meshes into `stl/`. `screw_ring.py`: the cut-open wall with its narrow ring, one animation for both front bumpers, the shovel and the plow.
- `board_wiring.py`: the car's board with its wires. The pin order is checked against Espressif's table for the ESP32-S3-DevKitC-1, the GPIO numbers come from the firmware.
- `screw_cylinders.py`: the washers and hex keys that go with the two screw cylinders.
- `resistors.py`: the two resistors of the remote's battery reading. Its plus comes from the charging board's BAT pads (the board's own guide).
- `usb_cable.py`: the cable that loads the remote's firmware. A step's `out` in `drawings.json` names fitted screws that the step takes out.
- `crash.py`, `crash_scenes.py`: what gives first in each crash, and how the finished car plays it.
- `weights.py`: the weight map on the finished car's card, worked out from the drawn parts' places and each part's grams. A part that changes weight changes there.
- `print-tools/`: edit and check the print file. Each file starts with what it does and how to run it.

A changed printed part reaches the print file and the guide like this:
1. Export it from the CAD model as it lies on the bed. The export needs the CAD artifact's own command-line tool, which is not in the repo.
2. Put it onto its plate with `print-tools/swapmesh.py` (`OTHER_HEIGHT=1` when its height changed). A new plate: `addplate.py`; with `ONTO=` it adds to a plate that exists. An object less: `removeobject.py`. A plate less: `removeplate.py`. Another number: `moveplate.py`.
3. Slice the plate (`BambuStudio --slice N --outputdir DIR --export-3mf out.3mf FILE`), read the slicer's own warning in `DIR/result.json` (`sliced_plates[0].warning_message`, empty when all is well), run `print-tools/inair.py` on the G-code, write time and grams into `plates.py`, build.
4. If the build says the part's outer size changed, export it in its own axes too and run `python3 printfile.py fit`, which prints its new row.

Traps:
- `parts.txt` row names are keys: a renamed row needs the same name in `bought.py`. The build stops on a drawn part without a row and prints `WARNING` for sums that do not add up.
- Object names in the print file are keys too: `printfile.py` finds a part by plate number and object name. The build stops when they, the plate count or a chapter's plates do not match.
- Time and grams in `plates.py` are typed in after slicing; nothing checks them.
- Places in `hardware.py` are relative to each chapter's own origin, not the car's.

## Unproven, as of 2026-12-29

- Wide front bumper: its ends reach 1.6 mm past each tire's outer face if the tire's extra width sits outward (**assumed** offset); 312 mm would restore 3.6 mm. A hard corner hit folds its end back onto the tire; it cushions, it does not guard. Head-on crash not re-simulated for the wide shape.
- Off-road bumper: not printed. Simulated head-on: 145 N at 5 km/h (302 N for the first bumper), about 10 % more than the first from 8 km/h. The guard breaks at about 28 N pushed back and 14 N at an outer corner. Lamps and hooks are drawn for the owner's kit, a GTIWUNG set of 4 white and 4 red 5 mm LEDs on one plug; only the 5 mm lens is known, the rest is read from its photo (collar 5.7 to 7.0 mm fits). Hot glue is the owner's fallback for a loose LED. The cable clip fits only the one-piece shock mount, and the knob passes it by about 1 mm.
- Rear quick connect and step bumper: not printed, all figures calculated. The adapter gives at about 140 N at the wing's tip toward the car, but at only 65 to 105 N away from it, against 100 N for the gearbox: that was left so to keep the gearbox safe. An end of the bumper reaches its tire at about 10 N. Ground clearance 51 mm, 31 mm with the rear pressed down. With both on it the rear carries about 54 %. The red LEDs need leads of 50 cm (left) and 61 cm (right); the kit's length is unknown.
- Front quick connect, from the same check: with the wheels hanging, the adapter touches the shocks once it is lifted about 15 mm. Its M3×25 needs thread to within 3 mm of the head for the knob's nut.
- Snow plow: none of it printed yet. Push estimate 5 to 11 N against 3 to 5 N needed for a few cm of fresh snow. The push frame peaks near 34 % of failure in the rolling scene. The two-screw facing lock and the blade seam are estimates. Tightest tire room 4.0 mm (blade turned 25°, at its up-stop, nose sunk 20 mm).
- Steering: the wheel link's outer end clears the rim's inner lip by 0.6 mm at full lock in the model, and the lip's shape is a guess. The built car is the check.
- V snow shovel: free wing ends may sway near the top of a 16 h TPU print.
- Radio range: the car still responded well through several walls and a closed door, among many Wi-Fi networks (**tested** by the owner, 2026-12-30; the antenna's position was not stated). A lying antenna and long distances outdoors are not tested.
- Antenna: its jack leaves the lid's left wall, and an antenna with an elbow turns about it: up for range, back along the car for rough driving. The owner's antenna bends at its base and holds its angle (**tested** by hand, 2026-12-30). Its sizes and the jack's are from photos and typical values; the thread has about 0.3 mm to spare through wall and nut. The seat is calculated to give at 16 to 31 N at the tip, depending on the way it is pushed.
- Shock mounts, servo link, front hubs and front gearbox top with their planned weak spots: calculated. The servo link has little to spare over the servo's own push.
- Wall bracket: calculated about 10 times the car's weight at first and nearly 3 times after ten years, by extrapolated creep. A pull on the tail lifts the car out from about 30 degrees.
- Speeds and drop heights in the crash view: rough, from an assumed tire stiffness and shock stroke.
- Steering links from the owner's metal M3 ball ends and 42 mm of M3 steel rod: idea in the CAD model, not on the car. The wheel links need 20.5° of tilt; the ball ends' limit is unknown.
- Accessory rail: rattle and knob reach untested.
- Remote: the fit test and the first joystick mount are printed (2026-12-31), as are the new clamp and the centering tool with 3.0 mm. The stacking spacers and the new pixel are printed and fit; the four rings are only partly printed. Fit, strength and glue room are from the model and photos. The sticks clear their rings by about 1 mm at full tilt, or 0.6 mm when 0.5 mm off center, by calculation. Simulated sideways force that breaks it: insert posts 60 to 136 N, lower corner of the rim 105 N, lower middle wall 85 N; a fall from 1 m can still crack it. Drops, heat, wear, and the hold of glue, band and caps are untested. The screw cylinders are untried: whether three turns fit into the seconds while the plastic is soft, whether the insert stays still while the screw turns, and whether the washers hold. The front's bevel starts on the print bed as a 45° slope (the owner's wish for the look), the kind of edge that curled up before: print the corner test first.
- Top-speed table in the guide: calculated, about ±10 km/h.
