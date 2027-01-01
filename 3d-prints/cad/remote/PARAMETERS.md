# Named sizes of the remote's printed parts

These are the CAD model's named sizes. The STEP files here are generated from the model: change a size in the model and export again.

"Rough" marks a size that is assumed or read from a photo, not measured. Each part also lists what it assumes about bought parts.

`remote-printed-parts.step` holds the printed parts, closed. `remote-with-bought-parts.step` adds the boards, battery, sticks and screws as simple shapes. The wires, the centering tool, the other height spacers, the other stick rings and screen covers, the antenna blank, the test pieces, the insert practice piece and the insert cylinders are in neither. Hot glue is drawn as a neat bead.

## Antenna blank (`parts/antenna_blank.step`)

Material: PETG. No named sizes. It closes the antenna hole when the ESP32 has no antenna socket.

Assumed: the antenna's thread (usual SMA size).

## Antenna nut (`parts/antenna_nut.step`)

Material: PETG.

Assumed: the antenna's thread (usual SMA size).

| Name | Value | Range | Note |
|---|---|---|---|
| `bore` | 6.2 mm | 5.9 to 6.5 | Hole, before printing shrinks it. Why: the same printed nut as on the car. The brass thread cuts its own way into the plain hole |
| `tall` | 2 mm | 1.6 to 4 | Height |
| `flats` | 12 mm | 10 to 14 | Width across flats |

## Back panel (`parts/panel.step`)

Material: PETG. Four pockets in its outer face, made as the pixels' pockets, take the pins of the QR code tile.

Assumed: nothing about the battery any more: it is a PKCELL LP785060, and its largest sizes, 62.5 x 50.5 x 8.1 mm, are from the maker's drawing. That it swells by up to 0.8 mm is a rule of thumb.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 2.4 mm | 2.2 to 3 | Thickness |
| `x0` | 44 mm | 42 to 46 | Seam to the left grip |
| `gap` | 0.35 mm | 0.25 to 0.45 | Gap at the seams. Why: 0.25 was right and 0.15 too tight for a 45 degree sliding fit on this printer |
| `battery_l` | 62.5 mm | 40 to 62.5 | Battery, length. Why: the battery is a PKCELL LP785060, 3.7 V, 2500 mAh. Its maker gives at most 62.5 x 50.5 x 8.1, with the protection board and the leads at one short end |
| `battery_w` | 50.5 mm | 25 to 51 | Battery, width |
| `battery_t` | 8.1 mm | 4 to 9 | Battery, thickness |
| `battery_play` | 1 mm | 0.6 to 2 | Room beside the battery, in all. Why: 1 mm of soft foam tape on the end with the leads and on one long side takes up this room, so the battery does not move and nothing hard presses on its protection board |
| `battery_foam` | 0.7 mm | 0 to 1 | Foam under the battery, pressed together |
| `strap_w` | 20 mm | 12 to 22 | Width of the strap slot |
| `wall_2` | 1.2 mm | 0.8 to 1.4 | Second wall round the battery. Why: in a fall the battery hits these walls with about 50 N |
| `rib_h` | 4 mm | 2 to 5 | Height of the ribs. Why: without them a squeeze of 60 N in the middle bends the panel 3.6 mm |
| `strap_x` | 82 mm | 78 to 84 | Middle of the strap. Why: nothing of it stands outside the walls, where the plugs of the ESP32 are, and it does not cross the plug of the screen |
| `code_x` | 97.9 mm | 97 to 99 | Middle of the QR code tile, across. Why: the tile only lies on the face, so the panel keeps its thickness everywhere else. The pockets stay clear of the strap's groove, and the holes open inside the battery's pocket or below it |
| `code_y` | 48.5 mm | 46 to 50 | Middle of the QR code tile, up |
| `pin_at` | 29.9 mm | 28 to 31 | Pins of the tile, from its middle |

## QR code tile (`parts/qr_tile.step`)

Material: PETG, black up to 1.0 mm, then white: one filament change. It lies on the outside of the back panel and stands out 1.4 mm. The code is version 3 with error correction L, 29 x 29 squares, and holds https://mindaugaskasp.github.io/esp32-rc-car-project. Another address needs a new pattern of squares.

| Name | Value | Range | Note |
|---|---|---|---|
| `q` | 1.8 mm | 1.6 to 1.9 | Size of one square. Why: the owner's idea of blocks that snap in, as one tile, because the pattern has many loose pieces, most of them single squares. A pocket for the whole tile would need a bridge of over 60 mm, and a window is not possible, because the battery's walls stand right behind. It prints flat side down, with one filament change for the whole tile: black up to 1.0, then white. The code holds https://mindaugaskasp.github.io/esp32-rc-car-project and nothing else: version 3, 29 x 29 squares, error correction level L. Around it lie four squares of white, and 1 mm more. Why: larger squares and the simplest pattern read best; the code still reads when all dark or all white squares spread by 0.3 (tested on the sliced lines) |
| `base` | 1 mm | 0.8 to 1.4 | Black plate, thickness |
| `block` | 0.4 mm | 0.4 to 0.6 | White squares, height |
| `grow` | 0.03 mm | 0 to 0.1 | How much wider the white squares are, on each side. Why: squares that meet at a corner then join by a small bridge |
| `pin_at` | 29.9 mm | 28 to 31 | Pins, from the middle, both ways |

## QR tile pin (`parts/qr_pin.step`)

Material: PETG, in the back panel's color and on its plate. Four of them hold the QR code tile in pockets of the back panel. A 2.5 mm hex key pushes them out from inside.

| Name | Value | Range | Note |
|---|---|---|---|
| `size` | 4.7 mm | 4.5 to 4.9 | Shank, across |
| `rib` | 0.2 mm | 0.05 to 0.25 | How far the grip ribs stand out. Why: the same ribs as on the pixels, 0.1 tighter in all than just touching, after the owner's fit test on 2026-12-31 |
| `long` | 2.2 mm | 1.8 to 2.4 | Length with the head |

## Board clamp (`parts/clamp_short.step`, `parts/clamp_long.step`)

Material: PETG. The table shows the drawing's own values. The long one, for the ESP32 board, has `foot` 6.1 mm, `reach` 8.3 mm, `toe_w` 2.8 mm and `toe_in` 6.2 mm; the short one has `reach` 13.4 mm and `toe_in` 10.1 mm.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 4 mm | 3.6 to 4.4 | Thickness |
| `neck_w` | 6.4 mm | 5 to 7 | Neck, width. Why: wide at the screw and as wide as the toe at its end, so nothing beside the toe comes near a connector |
| `toe_in` | 4.7 mm | 4.4 to 10.4 | Toe, start. Why: the screw posts stand clear of the walls, so the iron and the insert cylinder have room. The clamp spans the gap |
| `reach` | 8 mm | 6.6 to 13.8 | Reach over the board. Why: on the ESP32 it must end before the first connector, so it is shorter there and its toe wider |
| `toe_w` | 2.6 mm | 2.4 to 4.6 | Toe, width |
| `foot` | 1.9 mm | 1.6 to 6.4 | Foot, down to the board |

## Centering tool (`parts/centering_tool.step`)

Material: PETG. Used only to set the sticks, not part of the remote.

Four springy fingers grip the bare stem, four feet stand flat on the face and the guides on them fit the front's round opening. It works with 1 to 4 mm of spacers, best with 1 to 3, before the stick ring is glued in.

Assumed: the stem, 4.15 x 3.3 mm, good to about 0.4, and 5.4 above the metal top (photos of the owner's module).

| Name | Value | Range | Note |
|---|---|---|---|
| `gap` | 3.1 mm | 2.7 to 3.6 | Between the fingers, at rest. Why: at 3.0 the stem went in too tightly in the printed tool (the owner's test, 2026-12-31). Rough: the stem's size is read from photos; the fingers take stems from about 3.2 to 4.6, whichever way the flats lie |
| `finger` | 1.35 mm | 1 to 1.8 | Fingers, thickness. Why: at 1.35 a finger pushes with about 1.8 N for each mm it is bent (simulated). The tool then holds on with about 0.5 to 1.5 N: more than the loose stick weighs, too little to move it once it is clamped |
| `slit` | 0.7 mm | 0.6 to 1 | Slits between the fingers |
| `plug_d` | 28.2 mm | 27.5 to 28.4 | Guides that fit the front's opening, across. Why: the front's opening is 28.6 at its narrowest, 1.0 to 1.4 below the face |
| `foot_d` | 39 mm | 37 to 41 | Feet on the face, across |

## Corner test (`parts/corner_test.step`)

Material: PETG, printed with the front's settings. Print it before the front. It is not part of the remote.

It is cut out of the front at its lower left corner, so it follows every change of the front. It shows whether the corner comes off the bed without curling, and whether a lever connector clicks in and the pixels fit. Only the cuts have sizes of their own. They make a piece of 40 x 40 x 15 mm.

| Name | Value | Range | Note |
|---|---|---|---|
| `reach_x` | 41.088 mm | 36 to 46 | Cut on the side of the screen, x in the remote's axes |
| `reach_y` | 28 mm | 24 to 32 | Cut toward the stick, y in the remote's axes |
| `deep` | 12 mm | 10 to 16 | Height kept behind the face's inside |

## Fit test (`parts/fit_test.step`)

Material: PETG. No named sizes of its own; it takes them from the front. Print it first. It carries one whole holder for a lever connector, the same as in the front. Its plate is drawn exactly 50.0 mm long, which shows the real shrinkage.

It carries only M3, M4, 5 and 50, 7 to 9 mm high and 1.4 raised. The hole sizes are `mouth3_d`, `lead3_d` and `insert3_d` (4.8, 4.1 and 4.0 mm) and `mouth4_d`, `lead4_d` and `insert4_d` (6.5, 5.7 and 5.6 mm) of the front, from the top of each hole to its bottom.

## Front with the side walls (`parts/front.step`)

Material: PETG.

Four holders grip a lever connector each: a stiff hook on one side, a springy arm with a hook on the other, two low toes at the wire end. A push of the thumb clicks the connector in; push the arm outward to take it out. The pull it takes is calculated at 10 to 20 N, not tested.

One light hole, 5.2 mm, for the green power light.

The ESP32 board has 0.9 to 1 mm of play both ways. To take it out, take off its clamp, put a flat screwdriver into the hollow under the corner next to the screen, push the board toward the screen, lift that end and draw the board out from under the two hooks.

Assumed: the joystick board and the stick's place on it (photos of the module, good to about 0.5 mm), the lever connector (assumed to be a WAGO 221-413), the antenna jack (usual SMA sizes), how many connectors sit on the ESP32 and where (photo), the size of a hand-made bead of hot glue, and the PETG shrinkage. The ESP32 board and the charger board follow their makers' drawings.

| Name | Value | Range | Note |
|---|---|---|---|
| `depth_low` | 24.2 mm | 20.4 to 27 | Inside depth at the lower edge. Why: it was drawn for 14 mm high jumper plugs on the ESP32 and the bend of their wires. The owner's JST XH connectors stand only 9.8 high, so 20.5 all over would do; then the charger's terminal sets the height |
| `slope_deg` | 2.125 deg | 0 to 3 | Slope of the back |
| `shrink` | 0.003 | 0 to 0.006 | PETG shrinkage. Rough: PETG shrinks about 0.2 to 0.4 % while it cools. Every size that must fit a bought part is drawn this much larger. Measure the 50 mm fit test and correct it here |
| `band_h` | 3 mm | 2 to 4 | Height of the soft band |
| `mid_y` | -4.5 mm | -6 to -4 | Lower edge between the grips. Why: the ESP32's lower pin row needs flat floor behind it, clear of the sloped front edge |
| `wall` | 2.4 mm | 2.2 to 3 | Side wall thickness |
| `pocket` | 5 mm | 4.6 to 5 | Pixel pockets, across |
| `pocket_deep` | 1.4 mm | 1.2 to 1.5 | Pixel pockets, depth |
| `push_d` | 3 mm | 2.9 to 3.2 | Push-out holes, for a 2.5 mm hex key |
| `land` | 10.5 mm | 9.5 to 13 | Height of the stick posts. Why: on photos of the owner's module the stem stands about 5.4 over the metal body and not 6.4, so the thumb cap sits about 1 lower on it. With the 1 mm spacer the cap then ends where it was drawn; the 2 and 3 mm ones set it lower |
| `insert3_d` | 4 mm | 3.9 to 4.2 | Pocket for M3 inserts |
| `insert4_d` | 5.6 mm | 5.5 to 5.8 | Pocket for M4 inserts |
| `post_reach` | 20 mm | 20 to 22 | Stick screws, from the module's middle |
| `board_l` | 34 mm | 33 to 36 | Joystick board length. Rough: clones of the joystick module are 34 x 26 to 35.5 x 28; the posts leave at least 1.5 around either. The stick's place on it is read from a photo |
| `board_w` | 26 mm | 25 to 28 | Joystick board width |
| `axis_u` | 16.7 mm | 15 to 18 | Stick axis from the end without pins |
| `axis_v` | 12.2 mm | 11 to 14 | Stick axis from the potentiometer side |
| `screen_screw_d` | 2.4 mm | 2.2 to 2.6 | Holes for the screen's screws. Why: the screws pass freely here and bite only in the cover, so they pull it down tight |
| `plug_gap` | 26.8 mm | 21 to 27 | Opening for the stick's plug and its glue. Why: hot glue holds the plug on the joystick board. A hand-made bead stands 3 beside the plug, and the board is still slid by 1.5 and turned by 2 degrees to center the stick |
| `post3_d` | 10 mm | 9.6 to 10 | Posts with M3 inserts. Why: 3 of plastic round every insert |
| `post4_d` | 11.6 mm | 10 to 12 | Posts with M4 inserts |
| `rib` | 3 mm | 2.4 to 4 | Ribs of the posts |
| `post_top` | 3.1 mm | 3 to 3.6 | Plain round top of the posts. Why: every post ends in the same round top, 10.0 across, so the insert cylinders slip over all of them |
| `switch_d` | 6.3 mm | 6.1 to 6.5 | Hole for the on/off switch |
| `vent` | 3 mm | 2 to 3.4 | Vent holes, across the flats |
| `port_w` | 9.8 mm | 9.5 to 10.4 | Opening for the port, wide. Why: the port is flush with the outside, so a plug's body stays outside and may have any size. Only the 8.94 x 3.2 port needs room |
| `port_h` | 3.9 mm | 3.7 to 4.3 | Opening for the port, high |
| `port_skin` | 0.9 mm | 0.85 to 0.95 | Wall in front of the charger board |
| `charger_x` | 132 mm |  | Middle of the charger board |
| `antenna_x` | 98.588 mm |  | Antenna, middle of the top edge |
| `jack_hex` | 8 mm | 7.8 to 8.4 | Antenna jack, across its flats |
| `jack_d` | 6.6 mm | 6.4 to 6.8 | Hole for the antenna thread |
| `wago_w` | 18.8 mm | 12 to 19 | Wire connector, width. Rough: which connector the owner has is assumed |
| `wago_d` | 18.6 mm | 18 to 19 | Wire connector, depth |
| `wago_h` | 8.4 mm | 8 to 9 | Wire connector, height |
| `stiff_reach` | 0.4 mm | 0.2 to 0.6 | Wire connector: stiff hook, how far it reaches over the edge |
| `arm_reach` | 0.3 mm | 0.15 to 0.45 | Wire connector: hook of the springy arm, how far it reaches over the edge |
| `arm_pad` | 0.25 mm | 0.1 to 0.4 | Wire connector: pad on the arm, how far it stands out. Why: this pad presses the connector against the stiff side, so it does not rattle |
| `arm_t` | 1 mm | 0.8 to 1.2 | Wire connector: springy arm, thickness. Why: about 5 N at the hook bend it by 1, by a simulation; thicker, it would crack sooner |
| `rim_beam` | 1 mm | 0 to 1.6 | Extra thickness at the open rim. Why: pushed inward, a wall bends across its printed layers, and the rim is only 1.4 thick beside the soft band |
| `corner_up` | 19 mm | 15 to 20 | Inside radius of the upper corners |
| `corner_low` | 16.5 mm | 13 to 17 | Inside radius of the lower corners |
| `band_ridge` | 0.4 mm | 0.3 to 0.5 | Height of the ridge under the band. Why: the band is stretched and would pull off where the edge curves inward; its groove hooks behind this ridge |
| `esp_end` | 0.7 mm | 0.5 to 0.8 | Room at the ESP32's USB end. Why: the owner's test on 2027-01-01: the board went in, but too tight to take out with ease. Before, it had 0.7 and, lifted by the solder under it, only 0.1 along. Why: the play lies toward the screen, so connectors on the lower row come off the lower wall. Along, the two screw posts at the left end stop the board, as before |
| `esp_low` | 0.05 mm | 0 to 0.3 | Room below the ESP32, toward the lower wall |
| `esp_high` | 0.87 mm | 0.5 to 0.9 | Room above the ESP32, toward the screen |
| `lip_top` | 7.2 mm | 6.8 to 7.4 | Height of the lips over the ESP32's corners |
| `jst_room` | 0.8 mm | 0.4 to 1 | Extra room for JST XH connectors on the ESP32. Why: a JST XH header reaches 3.4 past its pins on its thicker side, over the board's edge, and would touch the wall. The slope at its end prints without support |
| `mouth3_d` | 4.8 mm | 4.7 to 5 | Mouth for an M3 insert's knurl. Rough: a dealer lists 6.3 knurl, 5.5 narrow end and 5.6 hole for the M4 insert; for the M3 one 4.6, 3.9 and 4.0 are assumed. Holes on this printer come out 0.1 to 0.2 tighter than drawn. The insert cylinder sets the inserts level with the top. The knurl then loses about 30 % of its bite in the wider mouth |
| `lead3_d` | 4.1 mm | 4 to 4.2 | Lead bore for an M3 insert's narrow end |
| `mouth4_d` | 6.5 mm | 6.4 to 6.7 | Mouth for an M4 insert's knurl |
| `lead4_d` | 5.7 mm | 5.6 to 5.8 | Lead bore for an M4 insert's narrow end |
| `sink3_d` | 5.8 mm | 5.6 to 6 | Top 0.4 of the M3 pockets, a wider rim. Why: the first insert tool pressed with the head of an M3 screw, 5.5 across, which sank in here. The insert cylinder sets the insert level with the top, and this rim takes up plastic that swells |

## Grip shell (`parts/grip_left.step`, `parts/grip_right.step`)

Material: PETG. The right one is the mirror image of the left one.

Assumed: the shape. It suits an average adult hand, not a measured one.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 2.4 mm | 2.2 to 3 | Thickness beside the panel. Why: no support marks where the palm lies, and the shell runs over into the thin middle without a step |
| `high` | 12 mm | 6 to 14 | Height of the grip over the panel |
| `x0` | 44 mm | 42 to 46 | Seam to the back panel |
| `groove_deep` | 1.2 mm | 1 to 1.4 | Groove for the front's tongue, depth at its edges. Why: the flat shoulder inside the groove carries the grip, never the tongue. The first groove was just as deep as the tongue and 0.15 wider on each side, and a printed grip could ride on it (the owner's print, 2027-01-01) |
| `groove_out` | 0.2 mm | 0.15 to 0.25 | Groove: room on the outer side of the tongue |
| `groove_in` | 0.25 mm | 0.15 to 0.4 | Groove: room on the inner side of the tongue |

## Height spacer (`parts/height_spacer_1.step`, `parts/height_spacer_1_4.step`, `parts/height_spacer_2.step`, `parts/height_spacer_3.step`, `parts/height_spacer_4.step`, `parts/height_spacer_5.step`, `parts/height_spacer_6.step`)

Material: PETG, solid. They snap onto the front's two screw posts and into each other, so many heights can be made up; the thicknesses add up exactly. 1 mm, 3 mm and about 5 mm were tried on HW-504 joysticks and touched nothing. The closed remote has room for 1 to 4 mm; 5 and 6 are for the joystick test. The number is on the side of the joystick, the triangle on the side of the front, pointing to the open end. One notch for each millimeter up to 5; 1.4 and 6 have none.

The 1 and the 1.4 mm ones have a flat underside: they are always the last, next to the joystick, and only one of them goes into a stack. 1.4 is seven layers of 0.2.

| Height in all | Screw | Thread, start / tight | Tip above the pocket's floor, tight |
|---|---|---|---|
| 1 mm | M3x8 | 4.4 / 5.0 mm | 2.1 mm |
| 1.4 mm | M3x8 | 4.0 / 4.6 mm | 2.5 mm |
| 2 mm | M3x8 | 3.4 / 4.0 mm | 3.1 mm |
| 3 mm | M3x8 | 2.4 / 3.0 mm | 4.1 mm |
| 4 mm | M3x10 | 3.4 / 4.0 mm | 3.1 mm |
| 5 mm | M3x10 | 2.4 / 3.0 mm | 4.1 mm |
| 6 mm | M3x12 | 3.4 / 4.0 mm | 3.1 mm |
| 7 mm | M3x12 | 2.4 / 3.0 mm | 4.1 mm |

Never M3x10 with 1 or 1.4 mm, never M3x12 with 3 mm or less: the screw reaches the pocket's floor or ends less than 0.6 above it.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 3 mm | 1 to 6 | Thickness. Why: it is hard plastic, because the screws press through the spacer, and they should clamp PETG on PETG only. Soft plastic would creep, and the stick would come loose. Spacers snap onto the front's two screw posts and onto each other, and their thicknesses add up exactly: 3 + 2 is 5. 1 and 1.4 mm have a flat underside, so they are always the last, next to the joystick. 1.4 is seven whole layers; the owner wanted something between 1 and 2. 1 mm, 3 mm and about 5 mm were tried by the owner on 2026-12-31 on HW-504 joysticks: nothing touched. The closed remote has room for 1 to 4 mm; 5 and 6 are for the joystick test only |
| `marks` | 3 | 0 to 5 | Notches |
| `size` | 3 | 1 to 7 | Number on the underside; 7 stands for 1.4 |
| `rib` | 0.05 mm | 0 to 0.1 | How far the ribs reach into the 10.0 post, on each side. Why: small ribs that give way, as on the pixels, and by the same measure: the owner's fit test showed 0.07 of play when they just touch, so they press 0.1 in all |

## Insert cylinder (`parts/insert_cylinder_m3.step`, `parts/insert_cylinder_m4.step`)

Material: PETG, no support, printed standing on the thumb end. ASA or ABS works as well. Not part of the remote.

One for M3 (round thumb end) and one for M4 (six-sided). The screw goes a few turns into the hot insert, centers it by its thread and pulls it flat against the washers. **The insert ends level with the top of its post.** Only washers and screw touch the hot insert.

| | M3 | M4 |
|---|---|---|
| Screw | M3x25 | M4x25 |
| Washers, smooth side out | three, 0.5 thick | four, 0.8 thick |
| Hex key | 2.5 mm | 3 mm |

Assumed: DIN 125 washers and cap screws with a hexagon socket. Calculated, not measured: with ten M3 inserts in a row the washers reach about 73 degrees; PETG softens at about 78.

| Name | Value | Range | Note |
|---|---|---|---|
| `m4` | 0 | 0 to 1 | 0 for the M3 cylinder, 1 for the M4 one. Why: the owner chose a cylinder of its own for each size |
| `grip_d` | 9.95 mm | 9.7 to 10.1 | Fingers, opening between them. Why: the posts are 10.0 and may print 9.9 to 10.15; such an opening prints about 0.15 tighter, so the fingers press on all of them |
| `finger_t` | 1.4 mm | 1.2 to 1.6 | Fingers, thickness |
| `finger_l` | 5.6 mm | 4 to 6 | Fingers, length below the seat |
| `slit` | 1 mm | 0.8 to 1.4 | Slits between the fingers |
| `cap_deep` | 1.6 mm | 1.2 to 1.6 | Fingers, how far they reach down the post. Why: on one post a rib starts 1.7 below the top |
| `long` | 30 mm | 28 to 34 | Length, from the thumb end to the washers' face. Why: the deepest post lies 18 below the rim of the remote's front; 12 stay above it for the fingers of the hand |
| `thumb_d` | 21 mm | 20 to 26 | Thumb end, across. Round on the M3 cylinder, six-sided on the M4 one |
| `bore_play` | 0.1 mm | 0 to 0.2 | Bore at the washers, wider than the screw's name. Rough: holes come out 0.1 to 0.2 tighter than drawn, and a real screw is about 0.05 to 0.15 thinner than its name. If it is tight, turn the screw through once |
| `washers` | 3 | 1 to 4 | Washers in the stack; the M4 cylinder takes one more. Why: a standard washer is 0.5 or 0.8 thick; three of them take up the heat, and a fourth that of an M4 insert. They stand 0.1 out, so metal and not plastic lies on the post |
| `washer_grip` | 6.7 mm | 6.5 to 7 | M3 washers, opening of the thin walls that hold them. For M4 it is 2.1 more |
| `digit` | 6.6 mm | 6 to 7 | Digit on the thumb end, height. Why: smaller digits were hard to read in print |

## Joystick clamp (`parts/joystick_clamp.step`)

Material: PETG.

The joystick board lies in the clamp, back down: its four corners rest on the seats, with low lips outside them. The solder joints hang free in the hollow between the seats.

Assumed: the joystick board, 33 x 25 to 36 x 28 mm, and its solder joints, up to 2 mm high, at the places read from photos of the owner's module.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 4.6 mm | 4.2 to 5.4 | Thickness. Why: a hard click of 30 N should bend it by no more than about 0.2. At 5.0, as before, it would touch the grip shell with the 4 mm spacer |
| `room_x` | 20 mm | 19 to 20.5 | Lips at the board's ends, from the middle. Why: the low lips outside the corners show where the board goes and keep it from sliding off. The first clamp had none, and the hollow was taken for the board's place. Rough: for boards from 33 x 25 to 36 x 28. Even the largest still slides 1.5 each way and turns by 2 degrees to center the stick |
| `room_y` | 16.1 mm | 15.2 to 16.5 | Lips along the board's long sides, from the middle |
| `lip_h` | 0.8 mm | 0.6 to 1 | Lips, height |
| `lip_w` | 1.2 mm | 0.8 to 1.6 | Lips, width |
| `hollow` | 2.6 mm | 2.5 to 3.2 | Hollow for the solder joints, depth. Why: the joints stand up to 2 out of the board's back |

## Joystick mount test (`parts/joystick_test.step`)

Material: PETG, printed with the front's settings. Print it before the front. It is not part of the remote.

It is cut out of the front at the place of the left stick, so it has no sizes of its own and follows every change of the front. These named sizes of the front decide it:

| Name in the front | Value | What it decides here |
|---|---|---|
| `land` | 10.5 mm | Height of the pads and posts, and so of the stick |
| `plug_gap` | 26.8 mm | Opening for the plug and its glue |
| `insert3_d`, `lead3_d`, `mouth3_d`, `sink3_d` | 4, 4.1, 4.8 and 5.8 mm | Pockets for the two M3 inserts |
| `post3_d` | 10 mm | Round tops for the insert cylinder |
| `post_reach` | 20 mm | Distance of the screws from the middle of the board |

Only one thing differs from the front: one pixel pocket at the lower edge is closed. At that edge a short stub of the front's plus mark is left; it touches nothing.

Assumed: the joystick board and the stick's place on it (photos of the module, good to about 0.5 mm).

## Pixel tile (`parts/tile.step`)

Material: PETG. One shape for all four colors: 33 light blue, 14 blue, 6 red and 6 black.

| Name | Value | Range | Note |
|---|---|---|---|
| `size` | 4.7 mm | 4.5 to 4.9 | Tile, across |
| `thick` | 1.6 mm | 1.4 to 2 | Tile thickness |
| `rib` | 0.2 mm | 0.05 to 0.25 | How far the grip ribs stand out. Why: the small ribs press on the pocket's walls and give way, so the tile holds. Tested by the owner on 2026-12-31 in the printed fit test: at 0.15 the tile had about 0.07 of play in all. At 0.2 it measures 0.1 more across its ribs, which takes up the play and leaves about 0.03 of press. It still comes out with a push from inside |

## Insert practice piece (`parts/insert_practice_piece.step`)

Material: PETG, like the front. Two posts for M3 and two for M4 inserts, to try the iron and the insert cylinders on before the front. It is not part of the remote.

The pockets, the round tops and the walls round the inserts are the front's. Only the M4 posts are lower: 10.5 mm above the base, 24.7 mm in the front.

| Name | Value | Range | Note |
|---|---|---|---|
| `post3_d` | 10 mm | 9.6 to 10 | M3 posts, across |
| `post4_d` | 11.6 mm | 10 to 12 | M4 posts, across, below their round tops |
| `top_d` | 10 mm | 9 to 12 | All posts, across their tops. The insert cylinders slip over them |
| `post_top` | 3.1 mm | 3 to 3.6 | Plain round top of the M4 posts |
| `high` | 10.5 mm | 10.5 to 25 | Posts, above the base. Why: as high as the front's joystick posts. The front's M4 posts are 24.7 high; the pocket and the wall round it are the same |
| `insert3_d` | 4 mm | 3.9 to 4.2 | Pocket for M3 inserts |
| `lead3_d` | 4.1 mm | 4 to 4.2 | Lead bore for an M3 insert's narrow end |
| `mouth3_d` | 4.8 mm | 4.7 to 5 | Mouth for an M3 insert's knurl |
| `sink3_d` | 5.8 mm | 5.6 to 6 | Top 0.4 of the M3 pockets, a wider rim, as in the front |
| `insert4_d` | 5.6 mm | 5.5 to 5.8 | Pocket for M4 inserts |
| `lead4_d` | 5.7 mm | 5.6 to 5.8 | Lead bore for an M4 insert's narrow end |
| `mouth4_d` | 6.5 mm | 6.4 to 6.7 | Mouth for an M4 insert's knurl |
| `apart_x` | 24 mm | 22 to 34 | Between the two posts of one size. Why: the insert cylinders are 13.5 and 14.2 across, and 21 at the thumb end; the name stands between the two posts of a size |
| `apart_y` | 18 mm | 16 to 28 | Between the M3 and the M4 row |
| `long` | 46 mm | 44 to 70 | Base, side to side. Why: it reaches about as far out as the thumb end of an insert cylinder on every post, so the piece does not tip over |
| `wide` | 40 mm | 38 to 60 | Base, front to back |
| `base_t` | 1.9 mm | 1.5 to 4 | Base, thickness. With the posts it makes 12.4, a multiple of the 0.2 layers |

## Screen cover, slim (`parts/screen_cover_slim.step`)

Material: PETG, 0.08 mm layers, stands on its flat underside.

One of four covers; any one fits the same front, screen and four M2x6 screws. A crisp bevel outside and a long slope down to the glass; the smallest of the four, 70.8 x 48.4 mm. This one is in the assembly files. Tighten its screws gently: beside each hole there is only 1.4 mm of plastic.

Assumed: how an M2 screw holds in the plastic. The lit area's size and its place on the panel, 55.0 x 27.5 mm and 2.1 below its upper edge, are taken from a data sheet for this panel type, not measured on the owner's screen. The glass is assumed to sit in the middle of the front's window. The opening leaves 2 mm of black beside and above the picture and 3.7 below it.

| Name | Value | Range | Note |
|---|---|---|---|
| `pilot` | 1.8 mm | 1.6 to 1.9 | Holes for the M2 screws. Why: 3 high at the screws, as the first cover: 2.3 for the screw and 0.7 of plastic above it. Rough: M2 screws cut their own thread. Holes on this printer come out 0.1 to 0.2 tighter than drawn, so about 1.65 |
| `deep` | 2.3 mm | 2 to 2.4 | Depth of the screw holes |

## Screen cover, pixels (`parts/screen_cover_pixels.step`)

Material: PETG, 0.2 mm layers, stands on its flat underside.

One of four covers; any one fits the same front, screen and four M2x6 screws. A stepped block on each screw, 3.0 high, and flat bars between them, 1.8 high; 73.2 x 51.0 mm. Tighten its screws gently: beside each hole there is only 1.2 mm of plastic.

Assumed: how an M2 screw holds in the plastic. The lit area's size and its place on the panel, 55.0 x 27.5 mm and 2.1 below its upper edge, are taken from a data sheet for this panel type, not measured on the owner's screen. The glass is assumed to sit in the middle of the front's window. The opening leaves 2 mm of black beside and above the picture and 3.7 below it.

| Name | Value | Range | Note |
|---|---|---|---|
| `pilot` | 1.8 mm | 1.6 to 1.9 | Holes for the M2 screws. Why: 3 high at the screws, as the first cover: 2.3 for the screw and 0.7 of plastic above it. Rough: M2 screws cut their own thread. Holes on this printer come out 0.1 to 0.2 tighter than drawn, so about 1.65 |
| `deep` | 2.3 mm | 2 to 2.4 | Depth of the screw holes |

## Screen cover, cone (`parts/screen_cover_cone.step`)

Material: PETG, 0.08 mm layers, stands on its flat underside.

One of four covers; any one fits the same front, screen and four M2x6 screws. Low outside and rising to a soft ridge, like the stick rings, then a slope down to the glass; 73.8 x 51.6 mm.

Assumed: how an M2 screw holds in the plastic. The lit area's size and its place on the panel, 55.0 x 27.5 mm and 2.1 below its upper edge, are taken from a data sheet for this panel type, not measured on the owner's screen. The glass is assumed to sit in the middle of the front's window. The opening leaves 2 mm of black beside and above the picture and 3.7 below it.

| Name | Value | Range | Note |
|---|---|---|---|
| `pilot` | 1.8 mm | 1.6 to 1.9 | Holes for the M2 screws. Why: 3 high at the screws, as the first cover: 2.3 for the screw and 0.7 of plastic above it. Rough: M2 screws cut their own thread. Holes on this printer come out 0.1 to 0.2 tighter than drawn, so about 1.65 |
| `deep` | 2.3 mm | 2 to 2.4 | Depth of the screw holes |

## Screen cover, round (`parts/screen_cover_round.step`)

Material: PETG, 0.2 mm layers, stands on its flat underside.

One of four covers; any one fits the same front, screen and four M2x6 screws. The first one, rounded; 74.3 x 52.8 mm.

Assumed: how an M2 screw holds in the plastic. The outline is the owner's own drawing.

| Name | Value | Range | Note |
|---|---|---|---|
| `pilot` | 1.8 mm | 1.6 to 1.9 | Holes for the M2 screws. Rough: M2 screws cut their own thread. Holes on this printer come out 0.1 to 0.2 tighter than drawn, so about 1.65 |
| `deep` | 2.3 mm | 2 to 2.4 | Depth of the screw holes |

## Screw cap (`parts/screw_cap.step`)

Material: TPU 95A. Four of them close the screws of the grips.

| Name | Value | Range | Note |
|---|---|---|---|
| `d` | 9 mm | 8.8 to 9.4 | Across. Why: TPU gives way, so it holds in the 9.0 mouth by itself and comes out with a needle pushed into the small pit. The pit does not go through, so nothing gets past the cap to the screw. A hex peg of 2.5 or 3 mm would break, and a head's socket is shallow and often dirty. Drawn as wide as its mouth: mouths on this printer come out 0.1 to 0.2 tighter than drawn, which is the press fit |
| `t` | 1.4 mm | 1.2 to 1.5 | Thickness |

## Screw cap, back panel (`parts/screw_cap_panel.step`)

Material: PETG, in the back panel's color and on its plate. Two of them close the screws that open the panel. Print them with the same first layer compensation as the panel, 0.15, as the pixels.

To open: put a small screwdriver, 2.5 x 0.4 mm or 3 x 0.5 mm, steeply into the notch until its tip is under the cap, then press the handle down.

The ribs follow the pixels' measure, which is tested. The cap itself is calculated, not tested.

| Name | Value | Range | Note |
|---|---|---|---|
| `d` | 8.7 mm | 8.6 to 8.8 | Body, across. Why: PETG does not give way as the soft caps do. So the body is slimmer than the 9.0 mouth, and four small ribs hold it by the pixels' measure: 0.15 free beside the body, 0.1 wider in all across the ribs |
| `rib` | 0.2 mm | 0.1 to 0.25 | How far the grip ribs stand out |
| `t` | 1.4 mm | 1.2 to 1.5 | Thickness |
| `notch_w` | 3.2 mm | 2.8 to 3.6 | Notch for a small screwdriver, width |

## Soft band (`parts/band.step`)

Material: TPU 95A.

| Name | Value | Range | Note |
|---|---|---|---|
| `proud` | 0.8 mm | 0.4 to 1.5 | How far it stands out. Why: it stands 0.8 proud, so a fall on an edge or a corner lands on it. It carries no clamping force, so the case can not work loose |

## Stick ring (`parts/stick_ring_25.step`, `parts/stick_ring_26.step`, `parts/stick_ring_27.step`, `parts/stick_ring_28.step`)

Material: PETG, 0.08 mm layers, stands flat on the bed, seam at the back (in the notch), no support.

A cone, low outside and rising toward the cap. Four openings to choose from; all fit the front and the joystick test piece. Slots on the underside: one is 25, two are 26, three are 27, four are 28. It goes on last, over the thumb plate, after centering; three ribs hold it. Lift it off before you take the cap off.

First touch when the drawn cap tilts, in degrees: centered / 0.5 off center and clicked. "Free" is free up to 36.

| Opening | 1 mm | 1.4 mm | 2 mm | 3 mm | 4 mm |
|---|---|---|---|---|---|
| 25 mm | 32.2 / 29.9 | 31.5 / 29.1 | 30.3 / 28.1 | 28.6 / 26.5 | 27.1 / 25.0 |
| 26 mm | 34.8 / 32.4 | 34.0 / 31.7 | 32.8 / 30.5 | 31.0 / 28.8 | 29.3 / 27.2 |
| 27 mm | free / 35.0 | free / 34.2 | 35.3 / 33.0 | 33.3 / 31.1 | 31.5 / 29.4 |
| 28 mm | free / free | free / free | free / 34.8 | 35.1 / 32.9 | 33.2 / 31.2 |

Assumed: the thumb cap, read from photos to about 0.7 mm, and the stick's largest tilt of 33 degrees (maker's figure for this type; clones may differ).

| Name | Value | Range | Note |
|---|---|---|---|
| `opening` | 26 mm | 25 to 28 | Opening at the top, across. Rough: the cap is read from photos, good to about 0.7. Why: a narrower opening hides more, but the cap's neck meets it sooner. With 3 mm that is at a tilt of about 29, 31, 33 and 35 degrees for 25, 26, 27 and 28. 1 mm, 3 mm and about 5 mm were tried by the owner without touching (2026-12-31), with an earlier ring |
| `marks` | 2 | 1 to 4 | Slots on the underside: 1 is 25, 2 is 26, 3 is 27, 4 is 28 |
| `spigot` | 32 mm | 31.6 to 32.1 | Outside diameter, in the recess |
| `grip_rib` | 0.25 mm | 0.15 to 0.35 | How far the three ribs stand out |

## Switch nut cap (`parts/switch_nut_cap.step`)

Material: PETG.

Assumed: the switch's nut: 8 mm across, 2 mm high.

| Name | Value | Range | Note |
|---|---|---|---|
| `nut_across` | 8.1 mm | 7.8 to 10.4 | Room for the nut, across its flats. Rough: for the usual 8 mm nut, 2 mm high. Holes on this printer come out 0.1 to 0.2 tighter than drawn, which is the grip |
| `nut_high` | 2 mm | 1.5 to 3 | Height of the nut |
| `wall` | 0.85 mm | 0.8 to 1.6 | Wall |
| `skin` | 0.6 mm | 0.5 to 1.2 | Thickness over the nut |
| `hole_d` | 6.4 mm | 6.2 to 6.8 | Hole for the thread |
