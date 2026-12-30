# Named sizes of the remote's printed parts

These are the CAD model's named sizes. The STEP files here are generated from the model: change a size in the model and export again.

"Rough" marks a size that is assumed or read from a photo, not measured. Each part also lists what it assumes about bought parts.

`remote-printed-parts.step` holds the printed parts, closed. `remote-with-bought-parts.step` adds the boards, battery, sticks and screws as simple shapes. The wires, the centering tool, the antenna blank and the fit test are in neither.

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

Material: PETG.

Assumed: the battery. The owner gave 10 mm for its thickness; 61 x 52 mm comes from the recess in the first case, not from the battery itself.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 2.4 mm | 2.2 to 3 | Thickness |
| `x0` | 44 mm | 42 to 46 | Seam to the left grip |
| `gap` | 0.35 mm | 0.25 to 0.45 | Gap at the seams. Why: 0.25 was right and 0.15 too tight for a 45 degree sliding fit on this printer |
| `battery_l` | 61 mm | 40 to 61 | Battery, length. Why: the owner's battery is a flat pouch pack, 10 thick, in the 53 x 62 recess the owner drew. The pack is taken as 52 x 61 |
| `battery_w` | 52 mm | 25 to 52 | Battery, width |
| `battery_t` | 10 mm | 4 to 10 | Battery, thickness |
| `battery_play` | 1 mm | 0.6 to 2 | Room beside the battery, in all |
| `strap_w` | 20 mm | 12 to 22 | Width of the strap slot |

## Board clamp (`parts/clamp_short.step`, `parts/clamp_long.step`)

Material: PETG. The table shows the short one, for the charger board. The long one, for the ESP32 board, has `foot` 6.1 mm, `reach` 7.1 mm and `toe_w` 3.4 mm.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 3 mm | 2.4 to 4 | Thickness |
| `reach` | 8 mm | 6.8 to 8.2 | Reach over the board. Why: on the ESP32 it must end before the first connector, so it is shorter there and its toe wider |
| `toe_w` | 2.6 mm | 2.4 to 3.4 | Toe, width |
| `foot` | 1.9 mm | 1.6 to 6.4 | Foot, down to the board |

## Centering tool (`parts/centering_tool.step`)

Material: PETG. Used only to set the sticks, not part of the remote.

Assumed: the stick's metal body, 16 x 16 mm (maker's drawing of this type; clones may differ).

| Name | Value | Range | Note |
|---|---|---|---|
| `body` | 16 mm | 15 to 17 | Stick body, across. Rough: the metal body of this kind of stick is 16 x 16 on the maker's drawing of the type (Alps RKJXK); clones may differ by about 0.3 |
| `plug_d` | 28.2 mm | 27.5 to 28.4 | Plug that fits the opening. Why: the opening is 28.6 at its narrowest. The stick rings go on after the tool has been used |
| `plug_l` | 12 mm | 10 to 16 | Plug length |

## Fit test (`parts/fit_test.step`)

Material: PETG. No named sizes of its own; it takes them from the front. Print it first. Its plate is drawn exactly 50.0 mm long, which shows the real shrinkage.

## Front with the side walls (`parts/front.step`)

Material: PETG.

Assumed: the joystick board and the stick's place on it (photo), the lever connector (assumed to be a WAGO 221-413), the antenna jack (usual SMA sizes), the side of the ESP32 its wires are on, and the PETG shrinkage. The ESP32 board and the charger board follow their makers' drawings.

| Name | Value | Range | Note |
|---|---|---|---|
| `depth_low` | 24.2 mm | 20.4 to 27 | Inside depth at the lower edge. Why: straight plugs need 24 mm there; everything else needs less. With soldered wires or right-angle plugs 20.5 all over is enough |
| `slope_deg` | 2.125 deg | 0 to 3 | Slope of the back |
| `shrink` | 0.003 | 0 to 0.006 | PETG shrinkage. Rough: PETG shrinks about 0.2 to 0.4 % while it cools. Every size that must fit a bought part is drawn this much larger. Measure the 50 mm fit test and correct it here |
| `band_h` | 3 mm | 2 to 4 | Height of the soft band |
| `mid_y` | -4.5 mm | -6 to -4 | Lower edge between the grips. Why: the ESP32's lower pin row needs flat floor behind it, clear of the sloped front edge |
| `wall` | 2.4 mm | 2.2 to 3 | Side wall thickness |
| `pocket` | 5 mm | 4.6 to 5 | Pixel pockets, across |
| `pocket_deep` | 1.4 mm | 1.2 to 1.5 | Pixel pockets, depth |
| `push_d` | 3 mm | 2.9 to 3.2 | Push-out holes, for a 2.5 mm hex key |
| `land` | 11.5 mm | 10 to 13 | Height of the stick posts |
| `insert3_d` | 4 mm | 3.9 to 4.2 | Pocket for M3 inserts |
| `insert4_d` | 5.6 mm | 5.5 to 5.8 | Pocket for M4 inserts |
| `post_reach` | 20 mm | 20 to 22 | Stick screws, from the module's middle |
| `board_l` | 34 mm | 33 to 36 | Joystick board length. Rough: clones of the joystick module are 34 x 26 to 35.5 x 28; the posts leave at least 1.5 around either. The stick's place on it is read from a photo |
| `board_w` | 26 mm | 25 to 28 | Joystick board width |
| `axis_u` | 16.7 mm | 15 to 18 | Stick axis from the end without pins |
| `axis_v` | 12.2 mm | 11 to 14 | Stick axis from the potentiometer side |
| `screen_screw_d` | 2.4 mm | 2.2 to 2.6 | Holes for the screen's screws. Why: the screws pass freely here and bite only in the cover, so they pull it down tight |
| `switch_d` | 6.3 mm | 6.1 to 6.5 | Hole for the on/off switch |
| `vent` | 4 mm | 2 to 4.2 | Vent holes, across the flats |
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
| `jst_room` | 0.8 mm | 0.4 to 1 | Extra room for JST connectors on the ESP32. Why: JST PH connectors soldered there are 4.5 wide and can reach 2.8 past the pins, which would just touch the wall. The slope at its end prints without support |

## Grip shell (`parts/grip_left.step`, `parts/grip_right.step`)

Material: PETG. The right one is the mirror image of the left one.

Assumed: the shape. It suits an average adult hand, not a measured one.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 2.4 mm | 2.2 to 3 | Thickness beside the panel. Why: no support marks where the palm lies, and the shell runs over into the thin middle without a step |
| `high` | 12 mm | 6 to 14 | Height of the grip over the panel |
| `x0` | 44 mm | 42 to 46 | Seam to the back panel |

## Height shim (`parts/height_shim.step`)

Material: PETG.

Assumed: the joystick board, 34 x 26 to 35.5 x 28 mm.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 1 mm | 0.4 to 2 | Thickness |
| `bar` | 3 mm | 2.4 to 4 | Bar width. Rough: allows for boards from 34 x 26 to 35.5 x 28 |
| `plug_w` | 19.2 mm | 15.6 to 20 | Opening for the stick's connector |

## Joystick clamp (`parts/joystick_clamp.step`)

Material: PETG.

Assumed: the joystick board, 34 x 26 to 35.5 x 28 mm.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 4 mm | 3.6 to 5 | Thickness. Why: a hard click of 30 N should bend it by no more than about 0.15 |
| `bar` | 3 mm | 2.4 to 4 | Bar width. Rough: allows for boards from 34 x 26 to 35.5 x 28 |

## Light hole plug (`parts/light_plug.step`)

Material: PETG.

| Name | Value | Range | Note |
|---|---|---|---|
| `size` | 4.95 mm | 4.8 to 5.1 | Plug, across |
| `rib` | 0.12 mm | 0.05 to 0.25 | How far the grip ribs stand out. Why: small ribs press on the wall and hold it, as on the pixels. The hole is drawn 5.2 and prints 0.1 to 0.2 tighter |
| `long` | 5 mm | 4 to 7 | Length |

## Pixel tile (`parts/tile.step`)

Material: PETG. One shape for all four colors: 33 light blue, 14 blue, 6 red and 6 black.

| Name | Value | Range | Note |
|---|---|---|---|
| `size` | 4.7 mm | 4.5 to 4.9 | Tile, across |
| `thick` | 1.6 mm | 1.4 to 2 | Tile thickness |
| `rib` | 0.15 mm | 0.05 to 0.25 | How far the grip ribs stand out. Why: the small ribs press on the pocket's walls and give way, so the tile holds. They are drawn just touching, because pockets on this printer come out 0.1 to 0.2 tighter than drawn. It then comes out with a push from inside |

## Screen cover (`parts/screen_cover.step`)

Material: PETG.

Assumed: how an M2 screw holds in the plastic. The outline is the owner's own drawing.

| Name | Value | Range | Note |
|---|---|---|---|
| `pilot` | 1.8 mm | 1.6 to 1.9 | Holes for the M2 screws. Why: so neither the screen nor the cover needs glue. Rough: M2 screws cut their own thread. Holes on this printer come out 0.1 to 0.2 tighter than drawn, so about 1.65 |
| `deep` | 2.3 mm | 2 to 2.4 | Depth of the screw holes |

## Screw cap (`parts/screw_cap.step`, `parts/screw_cap_dot.step`)

Material: TPU 95A. The marked one has `dot` 1 and opens the back panel.

| Name | Value | Range | Note |
|---|---|---|---|
| `d` | 8 mm | 7.8 to 8.4 | Across. Why: TPU gives way, so it holds in the 8.0 mouth by itself and comes out with a needle pushed into the small pit. The pit does not go through, so nothing gets past the cap to the screw. A hex peg of 2.5 or 3 mm would break, and a head's socket is shallow and often dirty. Drawn as wide as its mouth: mouths on this printer come out 0.1 to 0.2 tighter than drawn, which is the press fit |
| `t` | 1.4 mm | 1.2 to 1.5 | Thickness |
| `dot` | 0 | 0 to 1 | Ring |

## Soft band (`parts/band.step`)

Material: TPU 95A.

| Name | Value | Range | Note |
|---|---|---|---|
| `proud` | 0.8 mm | 0.4 to 1.5 | How far it stands out. Why: it stands 0.8 proud, so a fall on an edge or a corner lands on it. It carries no clamping force, so the case can not work loose |

## Stick ring (`parts/stick_ring.step`)

Material: PETG.

Assumed: the thumb cap's dome (photos) and the stick's largest tilt of 33 degrees (maker's figure for this type; clones may differ).

| Name | Value | Range | Note |
|---|---|---|---|
| `gap` | 1.05 mm | 0.7 to 2 | Smallest gap to the dome. Why: the first 1.2 mm stand upright, so no edge curls up; both bevels come above that, on the side one sees. The upright outer edge sits in the front's recess and centers the ring. Two small drops of glue under it hold it. Rough: the dome's size and height come from photos of the cap, not from a measurement. If the cap rubs, make the gap wider |
| `high` | 1 mm | 0.6 to 1.2 | Height above the face |
| `across` | 32 mm | 31.6 to 32.1 | Outside diameter |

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
