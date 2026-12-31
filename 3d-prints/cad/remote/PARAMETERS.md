# Named sizes of the remote's printed parts

These are the CAD model's named sizes. The STEP files here are generated from the model: change a size in the model and export again.

"Rough" marks a size that is assumed or read from a photo, not measured. Each part also lists what it assumes about bought parts.

`remote-printed-parts.step` holds the printed parts, closed. `remote-with-bought-parts.step` adds the boards, battery, sticks and screws as simple shapes. The wires, the centering tool, the two thicker height spacers, the antenna blank, the test pieces, the insert practice piece and the insert alignment tool are in neither. Hot glue is drawn as a neat bead.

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

## Board clamp (`parts/clamp_short.step`, `parts/clamp_long.step`)

Material: PETG. The table shows the drawing's own values. The long one, for the ESP32 board, has `foot` 6.1 mm, `reach` 8.3 mm, `toe_w` 2.8 mm and `toe_in` 6.2 mm; the short one has `reach` 13.4 mm and `toe_in` 10.1 mm.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 4 mm | 3.6 to 4.4 | Thickness |
| `neck_w` | 6.4 mm | 5 to 7 | Neck, width. Why: wide at the screw and as wide as the toe at its end, so nothing beside the toe comes near a connector |
| `toe_in` | 4.7 mm | 4.4 to 10.4 | Toe, start. Why: the screw posts stand clear of the walls, so the iron and the insert alignment tool have room. The clamp spans the gap |
| `reach` | 8 mm | 6.6 to 13.8 | Reach over the board. Why: on the ESP32 it must end before the first connector, so it is shorter there and its toe wider |
| `toe_w` | 2.6 mm | 2.4 to 4.6 | Toe, width |
| `foot` | 1.9 mm | 1.6 to 6.4 | Foot, down to the board |

## Centering tool (`parts/centering_tool.step`)

Material: PETG. Used only to set the sticks, not part of the remote.

Assumed: the round opening in the stick's metal top, 11.3 to 12.5 mm across (photos of the owner's module), and the height of that top, 12.9 mm above the board.

| Name | Value | Range | Note |
|---|---|---|---|
| `opening` | 11.9 mm | 11 to 13 | Opening in the stick's metal top. Rough: read from photos. Why: the cone sits on the rim of this opening, which is concentric with the stick. The edges of the metal body are not free: the potentiometers' clips hook over them |
| `cone` | 60 deg | 45 to 65 | Cone, from its axis. Why: so blunt, a 0.6 wider opening lets the tool sink by only 0.17 |
| `reach` | 0.4 mm | 0.3 to 0.6 | Cone, below the metal top |
| `bore` | 8.4 mm | 7.6 to 9 | Hole for the stem. Why: room for the 4 mm stem, which leans a little, and for the steel strap in the opening |
| `plug_d` | 28.2 mm | 27.5 to 28.4 | Guides that fit the front's opening, across. Why: that opening is 28.6 at its narrowest |
| `deepest` | 3.6 mm | 1.6 to 4.6 | Metal top below the face, with the thickest spacer. Why: the cone must reach the metal top with every spacer; it lies 1.6, 2.6 or 3.6 below the face with 1, 2 or 3 mm |
| `rim_gap` | 1.7 mm | 0.4 to 2 | Rim above the face, with the thickest spacer; 2.7 with 2 mm and 3.7 with 1 mm |

## Fit test (`parts/fit_test.step`)

Material: PETG. No named sizes of its own; it takes them from the front. Print it first. Its plate is drawn exactly 50.0 mm long, which shows the real shrinkage.

## Front with the side walls (`parts/front.step`)

Material: PETG.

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
| `post_top` | 3.1 mm | 3 to 3.6 | Plain round top of the posts. Why: every post ends in the same round top, 10.0 across, so the insert alignment tool slips over all of them |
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
| `rim_beam` | 1 mm | 0 to 1.6 | Extra thickness at the open rim. Why: pushed inward, a wall bends across its printed layers, and the rim is only 1.4 thick beside the soft band |
| `corner_up` | 19 mm | 15 to 20 | Inside radius of the upper corners |
| `corner_low` | 16.5 mm | 13 to 17 | Inside radius of the lower corners |
| `band_ridge` | 0.4 mm | 0.3 to 0.5 | Height of the ridge under the band. Why: the band is stretched and would pull off where the edge curves inward; its groove hooks behind this ridge |
| `lip_top` | 6.2 mm | 5 to 7 | Height of the lips over the ESP32's corners |
| `jst_room` | 0.8 mm | 0.4 to 1 | Extra room for JST XH connectors on the ESP32. Why: a JST XH header reaches 3.4 past its pins on its thicker side, over the board's edge, and would touch the wall. The slope at its end prints without support |
| `mouth3_d` | 4.8 mm | 4.7 to 5 | Mouth for an M3 insert's knurl. Rough: a dealer lists 6.3 knurl, 5.5 narrow end and 5.6 hole for the M4 insert; for the M3 one 4.6, 3.9 and 4.0 are assumed. Holes on this printer come out 0.1 to 0.2 tighter than drawn. Set the inserts 0.4 below the top: the knurl then loses about 15 % of its bite, and 30 % if they end flush |
| `lead3_d` | 4.1 mm | 4 to 4.2 | Lead bore for an M3 insert's narrow end |
| `mouth4_d` | 6.5 mm | 6.4 to 6.7 | Mouth for an M4 insert's knurl |
| `lead4_d` | 5.7 mm | 5.6 to 5.8 | Lead bore for an M4 insert's narrow end |
| `sink3_d` | 5.8 mm | 5.6 to 6 | Top of the M3 pockets, for the head that presses the insert. Why: the insert alignment tool sets the insert 0.4 below the top with the head of an M3 screw, 5.5 across, which sinks in here |

## Grip shell (`parts/grip_left.step`, `parts/grip_right.step`)

Material: PETG. The right one is the mirror image of the left one.

Assumed: the shape. It suits an average adult hand, not a measured one.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 2.4 mm | 2.2 to 3 | Thickness beside the panel. Why: no support marks where the palm lies, and the shell runs over into the thin middle without a step |
| `high` | 12 mm | 6 to 14 | Height of the grip over the panel |
| `x0` | 44 mm | 42 to 46 | Seam to the back panel |

## Height spacer (`parts/height_spacer_1.step`, `parts/height_spacer_2.step`, `parts/height_spacer_3.step`)

Material: PETG. Three thicknesses, one for each stick and never stacked, told apart by one, two or three notches.

Assumed: the joystick board, 34 x 26 to 35.5 x 28 mm.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 1 mm | 1 to 3 | Thickness: 1, 2 or 3 mm. Thicker sets the stick lower. Start with 1. The M3x8 screws of the clamp fit all three. Why: from about 3.5 on, the clamp behind the stick comes too close to the grip shell. It is hard plastic, because the screws press through the spacer, and they should clamp PETG on PETG only |
| `marks` | 1 | 1 to 3 | Notches: one for 1 mm, two for 2 mm, three for 3 mm |
| `bar` | 3 mm | 2.4 to 4 | Bar width. Rough: allows for boards from 34 x 26 to 35.5 x 28 |

## Insert alignment tool (`parts/insert_alignment_tool.step`)

Material: PETG, with the two M4 inserts pressed last, because they heat it past its softening point. ASA or ABS holds for all. Its face is the head of an M3x8.

Assumed: a DIN 912 head, 2.86 to 3.0 mm high.

| Name | Value | Range | Note |
|---|---|---|---|
| `post_d` | 10 mm | 9 to 12 | Posts, across their tops. Why: all 12 posts of the remote's front are 10.0 across at the top |
| `play` | 0.25 mm | 0.15 to 0.35 | Play around the post, on each side. Why: a post may come out 0.1 larger, and the cap, a hole, about 0.2 tighter than drawn |
| `cap_wall` | 1.5 mm | 1.2 to 2 | Cap, wall |
| `cap_deep` | 1.6 mm | 1.2 to 3 | Cap, how far it reaches over the post. Why: the post with the least plain round has about 1.8 below its top |
| `long` | 30 mm | 26 to 40 | Length, from the thumb end to where it stands on the post. Why: the deepest post lies 18.0 below the rim; 12 stay above it for the fingers |
| `foot_d` | 20 mm | 16 to 26 | Thumb end, across |
| `floor_deep` | 2.6 mm | 2.4 to 2.8 | Pocket for the screw's head, down to its floor. Why: a DIN 912 M3 head is 2.86 to 3.0 high, so it stands out 0.26 to 0.40; as a multiple of the 0.2 layers the floor prints where it is drawn |
| `head_d` | 7 mm | 6.6 to 7.6 | Pocket for the screw's head, across. Why: wider than the 5.5 head, so that an M4 insert, 6.34 across, does not touch the plastic |
| `pilot` | 2.7 mm | 2.5 to 2.8 | Hole that the M3 screw cuts its thread in. Rough: holes come out 0.1 to 0.2 tighter than drawn; the screw cuts its thread once |

## Joystick clamp (`parts/joystick_clamp.step`)

Material: PETG.

Assumed: the joystick board, 34 x 26 to 35.5 x 28 mm.

| Name | Value | Range | Note |
|---|---|---|---|
| `t` | 5 mm | 4.4 to 5.4 | Thickness. Why: a hard click of 30 N should bend it by no more than about 0.15 |
| `bar` | 3 mm | 2.4 to 4 | Bar width. Rough: allows for boards from 34 x 26 to 35.5 x 28 |

## Joystick mount test (`parts/joystick_test.step`)

Material: PETG, printed with the front's settings. Print it before the front. It is not part of the remote.

It is cut out of the front at the place of the left stick, so it has no sizes of its own and follows every change of the front. These named sizes of the front decide it:

| Name in the front | Value | What it decides here |
|---|---|---|
| `land` | 10.5 mm | Height of the pads and posts, and so of the stick |
| `plug_gap` | 26.8 mm | Opening for the plug and its glue |
| `insert3_d`, `lead3_d`, `mouth3_d`, `sink3_d` | 4, 4.1, 4.8 and 5.8 mm | Pockets for the two M3 inserts |
| `post3_d` | 10 mm | Round tops for the insert alignment tool |
| `post_reach` | 20 mm | Distance of the screws from the middle of the board |

Only two things differ from the front: one pixel pocket at the lower edge is closed, and the name STICK is engraved 0.4 mm deep under the plug.

Assumed: the joystick board and the stick's place on it (photos of the module, good to about 0.5 mm).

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

## Insert practice piece (`parts/insert_practice_piece.step`)

Material: PETG, like the front. Two posts for M3 and two for M4 inserts, to try the iron and the insert alignment tool on before the front. It is not part of the remote.

The pockets, the round tops and the walls round the inserts are the front's. Only the M4 posts are lower: 10.5 mm above the base, 24.7 mm in the front.

| Name | Value | Range | Note |
|---|---|---|---|
| `post3_d` | 10 mm | 9.6 to 10 | M3 posts, across |
| `post4_d` | 11.6 mm | 10 to 12 | M4 posts, across, below their round tops |
| `top_d` | 10 mm | 9 to 12 | All posts, across their tops. The insert alignment tool slips over them |
| `post_top` | 3.1 mm | 3 to 3.6 | Plain round top of the M4 posts |
| `high` | 10.5 mm | 10.5 to 25 | Posts, above the base. Why: as high as the front's joystick posts. The front's M4 posts are 24.7 high; the pocket and the wall round it are the same |
| `insert3_d` | 4 mm | 3.9 to 4.2 | Pocket for M3 inserts |
| `lead3_d` | 4.1 mm | 4 to 4.2 | Lead bore for an M3 insert's narrow end |
| `mouth3_d` | 4.8 mm | 4.7 to 5 | Mouth for an M3 insert's knurl |
| `sink3_d` | 5.8 mm | 5.6 to 6 | Top of the M3 pockets, for the head that presses the insert |
| `insert4_d` | 5.6 mm | 5.5 to 5.8 | Pocket for M4 inserts |
| `lead4_d` | 5.7 mm | 5.6 to 5.8 | Lead bore for an M4 insert's narrow end |
| `mouth4_d` | 6.5 mm | 6.4 to 6.7 | Mouth for an M4 insert's knurl |
| `apart_x` | 24 mm | 22 to 34 | Between the two posts of one size. Why: the tool is 13.5 across and 20 at its thumb end; the name stands between the two posts of a size |
| `apart_y` | 18 mm | 16 to 28 | Between the M3 and the M4 row |
| `long` | 46 mm | 44 to 70 | Base, side to side. Why: it reaches past the tool's thumb end on every post, so a push on the tool's edge still lands above the base |
| `wide` | 40 mm | 38 to 60 | Base, front to back |
| `base_t` | 1.9 mm | 1.5 to 4 | Base, thickness. With the posts it makes 12.4, a multiple of the 0.2 layers |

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
| `d` | 9 mm | 8.8 to 9.4 | Across. Why: TPU gives way, so it holds in the 9.0 mouth by itself and comes out with a needle pushed into the small pit. The pit does not go through, so nothing gets past the cap to the screw. A hex peg of 2.5 or 3 mm would break, and a head's socket is shallow and often dirty. Drawn as wide as its mouth: mouths on this printer come out 0.1 to 0.2 tighter than drawn, which is the press fit |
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
| `gap` | 1.05 mm | 0.7 to 2 | Smallest gap to the dome. Why: the first 1.2 mm stand upright, so no edge curls up; both bevels come above that, on the side one sees. The upright outer edge sits in the front's recess and centers the ring. Three small ribs press it in, so it needs no glue and comes out again to center the stick. Rough: the dome's size and height come from photos of the cap, not from a measurement. If the cap rubs, make the gap wider |
| `high` | 1 mm | 0.6 to 1.2 | Height above the face |
| `across` | 32 mm | 31.6 to 32.1 | Outside diameter |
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
