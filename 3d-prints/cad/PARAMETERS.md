# Named sizes of the printed parts

These are the CAD model's named sizes. The STEP files here are generated from the model: change a size in the model and export again.

## Accessory rail (`parts/accessory_rail.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `foot_deep` | 22 mm | 20 to 22 | Foot, front to back, at its underside |
| `foot_long` | 59 mm | 50 to 59 | Foot, side to side |
| `foot_t` | 3 mm | 2.8 to 3.2 | Thickness of the foot at its two long edges |
| `land` | 0.6 mm | 0.4 to 1 | Upright part of each long edge, under its 45 degree slope. Why: a sharp bottom edge prints wider than drawn and would jam in the rail |
| `play` | 0.25 mm | 0.1 to 0.3 | Play on each side of the foot |
| `lock_x` | 51 mm | 46 to 53 | Hand screw, from the foot's left end |
| `lock_d` | 3.4 mm | 3.2 to 3.6 | Hole in the foot for the M3 hand screw |
| `insert_d` | 4 mm | 3.9 to 4.2 | Hole for the hand screw's M3 heat insert |
| `seat_t` | 5.4 mm | 5.4 to 6.4 | Plastic under each screw's head. Why: a screw's head sits 5.4 above the brace, as on the phone base before, so the same 25 long screws still reach… |
| `floor_t` | 8.6 mm | 8.6 to 9.6 | Thickness under the foot. Why: the four heads have to lie below the foot |
| `bolt_d` | 3.4 mm | 3.2 to 3.6 | Holes for the four M3 screws |
| `head_d` | 6.4 mm | 6 to 6.8 | Pocket for a screw's head |
| `rear_y` | -9.35 mm | -10 to -8 | Rear edge of the foot, from the brace's end. Why: the foot's rear edge passes under the middle rib of the rear shock mount, which starts 12.4 above the brace |
| `rear_h` | 3.2 mm | 3 to 3.4 | Height of the rear wall above the floor |
| `front_h` | 4.4 mm | 3.4 to 5 | Height of the front wall above the floor. Why: the ESC holder's wire shelf starts 17.4 from the brace's end, from 12 above the brace |
| `wall` | 4 mm | 3 to 5 | Thickness of the two walls at the floor |
| `left_x` | -22 mm | -24 to -20 | Left end of the foot, from the car's middle |
| `stop_t` | 3.85 mm | 3 to 5 | Thickness of the stop at the left end |
| `tab` | 3 mm | 2.6 to 3.2 | Floor in front of the front wall. Why: the two front screws stand in this strip, in front of the front wall and under the ESC holder's shelf |

## Antenna nut (`parts/antenna_nut.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `bore` | 6.2 mm | 5.9 to 6.5 | Hole, before printing shrinks it. Why: the person has no metal nut or washer |
| `tall` | 2 mm | 1.6 to 4 | Height. Rough: about 3.1 is free under a fully tightened antenna, worked out from a photo |
| `flats` | 12 mm | 10 to 14 | Width across flats |

## Arm ball, printed in place (`parts/arm_ball.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `ball_r` | 5.1 mm |  | Radius |
| `half` | 4 mm |  | Half the height. Why: the hub's two necks stand just this far from the balls' middles, so the balls can't be lower or higher |
| `hole_d` | 3.5 mm | 3.3 to 3.6 | Hole for the M3 screw, as in the car's own ball |

## Ball end spacer (`parts/steer_spacer.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `high` | 1.5 mm | 1 to 2.5 | Height |
| `tip_d` | 4.4 mm | 4 to 5 | Width at the ball |

## Battery frame (`parts/battery_frame.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `bar_t` | 11 mm | 7 to 11 | Thickness of the crossbars |
| `spine_t` | 5 mm | 4 to 9 | Thickness of the spine |
| `spine_w` | 14 mm | 10 to 20 | Width of the spine |
| `spine_x` | -41.5 mm |  | Middle of the spine, over the battery's middle |
| `screw_d` | 3.4 mm | 3.2 to 3.6 | Holes for the M3 screws |
| `screw_l` | 12 mm | 12 to 14 | Screw length |
| `head_d` | 6.8 mm | 6.4 to 7.2 | Pocket for a screw's head, across. Why: the owner asked for recessed screws |
| `head_deep` | 4.8 mm | 3.8 to 5 | Depth of that pocket |

## Battery rail (`parts/battery_rail.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `rail_l` | 138 mm |  | Length of the side wall, as the old rail |
| `rail_h` | 40 mm | 25 to 45 | Height of the side wall, as the old rail |
| `rail_out` | 75 mm |  | Outer face, from the car's middle |
| `rail_x` | 72 mm |  | Side screws, from the car's middle |
| `wall` | 9 mm | 6 to 10 | Thickness of the side wall. Why: thicker than the old rail's 6, on the inside only, since the battery now pushes on it in a crash |
| `side_gap` | 1 mm | 0.5 to 2 | Foam at each side of the battery |
| `end_gap` | 1 mm | 0.5 to 2 | Foam at each end of the battery |
| `foam_under` | 1 mm | 0 to 2 | Foam under the battery |
| `lip_t` | 6 mm | 3 to 6.5 | Thickness of the inner lip |
| `lip_h` | 9 mm | 6 to 14 | Height of the inner lip above the floor |
| `floor_t` | 10.6 mm | 8 to 12 | Floor thickness. Why: deep enough for a 5.7 insert with solid plastic left between its screw and the battery, and strong enough for… |
| `stop_h` | 14.5 mm | 12 to 20 | Height of the end stops above the floor |
| `mid_w` | 14 mm | 12 to 16 | Width of the rear post, between the battery's wires |
| `mid_h` | 17 mm | 16 to 20 | Height of the rear post above the floor |
| `post_bolt` | 4.6 mm | 4.4 to 5 | Steel screw in the rear post, behind its front face. Why: the printed layers alone would split at the foot of so narrow a post, so a steel screw from below clamps them… |
| `post_nut_z` | 19 mm | 18 to 20 | Underside of the lock nut in the rear post |
| `post_bolt_l` | 20 mm |  | Length of the rear post's screw. Why: the owner only has cap screws, so its head sinks into a round pocket |
| `post_head` | 3.3 mm | 3.1 to 4 | Depth of its head pocket |
| `ramp_low` | 6 mm | 4 to 8 | Floor height behind the battery, under its wires |
| `stop_foot` | 15 mm | 9 to 15 | Length of the rear stop's foot |
| `front_foot` | 16 mm | 10 to 16 | Length of the front stop's foot |
| `stop_top` | 5 mm | 4 to 8 | Thickness of an end stop at its top |
| `front_y` | 48 mm |  | Middle of the front crossbar. Why: the owner wants the battery held in every position, so a printed frame over its top hooks into two posts on… |
| `rear_y` | -42 mm |  | Middle of the rear crossbar |
| `foam_top` | 1 mm | 0.5 to 2 | Squeezed foam on top of the battery |
| `bar_w` | 18 mm | 14 to 19 | Width of a crossbar |
| `post_w` | 24 mm | 19 to 24 | Width of an inner post |
| `post_out` | -10 mm | -11 to -9.5 | Outer face of the inner posts, from the car's middle |
| `tab_t` | 5.5 mm | 4 to 6 | Thickness of the frame's tabs |
| `tab_w` | 11 mm | 8 to 12 | Width of the frame's tabs |
| `tab_play` | 0.6 mm | 0.2 to 0.6 | Room around a tab |
| `roof_t` | 5 mm | 4 to 6 | Plastic over a tab |
| `cap_nut_deep` | 8 mm | 6 to 9 | Depth of the holes for the frame's inserts |
| `root_r` | 3.4 mm | 1 to 3.4 | Rounding where the wall, lip and stops meet the floor. Why: rounded inside corners spread the load in a crash; small enough to stay clear of the battery's own rounded… |
| `strap_w` | 20.4 mm | 17 to 26 | Room for a strap's width |
| `strap_t` | 2.2 mm | 2 to 3 | Room for a strap's thickness |
| `strap_y` | 3 mm |  | Middle of the strap |
| `nut_hole` | 4 mm | 3.9 to 4.6 | Hole for an M3 insert |
| `nut_l` | 5.7 mm | 3 to 6 | M3 insert length |
| `nut_deep` | 7 mm | 5.7 to 7 | Depth of an M3 insert's hole |
| `pilot` | 2.8 mm | 2.5 to 3 | Side screw holes, which M3 screws cut into |
| `floor_x` | 55 mm |  | Floor screws, from the car's middle. Why: the owner asked to use these free floor holes as well as the side ones |
| `chassis_t` | 10 mm |  | Thickness of the chassis plates |
| `screw_l` | 16 mm | 12 to 16 | Floor screw length |
| `bolt_h` | 3.6 mm | 2 to 4 | Room above the chassis's round bolt heads. Rough: seen in a photo, not measured |
| `cover_1` | -53 mm |  | Edge cover screw, rear |
| `cover_2` | -12 mm |  | Edge cover screw, second |
| `cover_3` | 28 mm |  | Edge cover screw, third |
| `cover_4` | 56 mm |  | Edge cover screw, front |
| `cover_z` | 5.4 mm |  | Height of the edge cover's screws |
| `cover_deep` | 11 mm | 10 to 12 | Depth of the edge cover's holes |
| `post_flats` | 5.7 mm | 5.6 to 6 | Lock nut's slot, across its flats. Why: 5.9 wide and 6.6 high, the slot let the nut slide back out, and ride up when the screw met it |
| `post_grip` | 0.25 mm | 0.1 to 0.3 | How far each small rib in that slot reaches in, to hold the nut |

## Brace (`parts/brace.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `length` | 264 mm |  | Length, as the car's own brace. Why: the owner asked for a straight swap, so the length, bolt pattern and flat underside copy the car's own brace |
| `end_w` | 30 mm |  | Width of the end plates and pads |
| `bar_w` | 15 mm | 12 to 30 | Width of the bar between the pads |
| `bolt_d` | 3.4 mm | 2.8 to 3.6 | Bolt holes in the end plates |
| `head_d` | 6.4 mm | 6 to 6.8 | Recess for an end bolt's head. Rough: a standard M3 cap head is 5.5 across and 3 tall, and a button head 5.7; the car's own bolts weren't measured |
| `head_deep` | 3 mm | 1.6 to 3.4 | Depth of that recess |
| `own_t` | 10 mm |  | Thickness of the car's own brace. Why: the car's own brace is 10 thick here |
| `rise` | 2.6 mm | 0 to 6 | Extra thickness on top, for the inserts. Why: the underside has to stay flat and level over the driveshaft and spur gear, so the extra thickness goes on top |
| `insert_l` | 8.1 mm | 4 to 10 | Brass insert length |
| `insert_d` | 6.34 mm | 5 to 8 | Brass insert outside diameter, measured |
| `insert_hole` | 5.6 mm | 5 to 7 | Hole for a brass insert |
| `insert_wall` | 2.1 mm | 1.5 to 4 | Least plastic around an insert |
| `insert_room` | 1.9 mm | 0.5 to 4 | Space under an insert for melted plastic |
| `screw_hole` | 4.5 mm | 4.2 to 5 | Open hole under an insert, for the M4 screw. Why: the owner wants the holes open, so a longer screw can pass right through |
| `box_end` | 234.5 mm | 225 to 240 | Antenna end of the ESP32 box, from the motor end |
| `esc_y` | 58.5 mm | 55 to 62 | Middle of the ESC tray, from the motor end. Rough: the ESC tray isn't designed yet; it's taken as 57 x 42, with its screws under the ESC |
| `esc_step` | 36 mm | 24 to 40 | Between the ESC inserts, lengthways |
| `esc_side` | 8 mm | 0 to 9 | ESC inserts, from the middle |
| `pad_r` | 9 mm | 7 to 14 | Pad length beyond each insert |
| `loop_len` | 6 mm | 5 to 8 | Length of a cable hook |
| `loop_gap` | 6.5 mm | 5 to 8 | Slit between two hooks, where a cable goes in |
| `loop_wall` | 2 mm | 2 to 2.5 | Outer wall of a hook |
| `loop_t` | 2.4 mm | 2 to 3 | Thickness of a hook's floor or roof |
| `loop_low` | 8 mm | 6 to 9 | Height of a floor hook's outer wall, below the box |
| `tie_len` | 11 mm | 10 to 13 | Length of the cable-tie bridge |
| `tie_open` | 6 mm | 5 to 7 | Opening for a cable tie |
| `wing_l` | 10 mm | 6 to 11 | Length of the two wings under the wire cradle. Why: the owner suggested a strut under the ESC holder's wire cradle, touching this brace, against a pull downward |
| `wing_y` | 15 mm | 14 to 16 | Wings, from the ESC tray's middle |

## Bump stop (`parts/bump_stop_3.step`, `parts/bump_stop_4.step`, `parts/bump_stop_5.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `grooves` | 4 | 3 to 5 | Grooves, one for each 3.9 of height above 1.8. Why: more grooves make it taller, so it touches earlier and has more way to give |
| `bore` | 3.2 mm | 3.0 to 3.6 | Hole for the shock's shaft. Rough: shafts of shocks like these are 3.0 to 3.5 across |
| `outside` | 10 mm | 9.4 to 10.4 | Outside, clear of the spring. Rough: springs like these are about 12.3 wide inside |
| `neck` | 5 mm | 4.8 to 5.6 | Outside at the necks. Why: a solid ring of this plastic is almost as hard as metal, 480 N at a squeeze of 3 |
| `slit` | 1 mm | 0.8 to 1.4 | Slit, to clip it on |
| `land` | 0.6 mm | 0.4 to 1 | Upright part of a neck |
| `rim` | 0.8 mm | 0.6 to 1.2 | Upright edge of a disc |
| `foot` | 1.4 mm | 1.3 to 2 | Lowest disc. Why: upright for more than 1.2 above the bed, or the edge curls up |
| `head` | 1.2 mm | 1 to 2 | Uppermost edge, which meets the shock's body |

## Cable clip (`parts/cable_clip.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `wide` | 9 mm | 7 to 9 | Width |
| `band` | 1.8 mm | 1.6 to 3 | Thickness of the band |
| `front_t` | 1.6 mm | 1.2 to 1.8 | Thickness in front of the mount. Why: the hand screw's knob passes 2.3 in front of the mount when an accessory is lifted off |
| `web_front` | 5.6 mm |  | Front of the shock mount, with 0.1 of play. Why: the shock mount's own sizes: its front is 5.5 ahead of its screws, it is 15 deep, the opening is 9 high and… |
| `web_deep` | 15.2 mm | 14.8 to 15.4 | Depth of the shock mount, with play |
| `web_low` | 8.8 mm | 8.4 to 9 | Top of the opening under the mount, with 0.2 of play |
| `web_top` | 27.1 mm | 27 to 27.6 | Saddle on top of the mount |
| `lip` | 1.8 mm | 1.2 to 2.4 | Lips that snap under the mount |
| `hook_y` | 24 mm | 20 to 30 | Hook, behind the mount's screws |
| `reach` | 56 mm | 40 to 57 | End of the strip, behind the mount's screws. Why: it ends just before the ESP32 box |
| `strip_t` | 3 mm | 2.4 to 3.6 | Thickness of the strip under the joint. Rough: the kit's joint is about 30 long, 9 wide and 7 thick, read from the shop's photo |
| `brace_z` | 12.6 mm |  | Top of the brace |
| `mouth` | 1 mm | 0.8 to 2 | Gap of the hooks. Why: the hooks hold the 8 wires of four lamps, up to 1.6 thick each |

## Edge cover (`parts/edge_cover.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `thick` | 6.2 mm | 4 to 7 | Thickness of the cover |
| `cover` | 9.6 mm | 0 to 9.8 | How far it reaches down over the frame's edge |
| `high` | 13 mm | 11 to 24 | How far it reaches up the rail |
| `gap` | 0.4 mm | 0.2 to 0.8 | Room beside the frame's edge |
| `head_d` | 6.6 mm | 6.2 to 7 | Pocket for a screw's head, across |
| `head_deep` | 3.1 mm | 2 to 3.2 | Depth of that pocket |
| `screw_d` | 3.4 mm | 3.2 to 3.6 | Holes for the M3 screws |

## ESC holder (`parts/esc_holder.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `pocket_w` | 40.6 mm | 38 to 42 | Room for the ESC, across. Why: the owner wants other ESCs to fit without a new holder |
| `pocket_l` | 54.2 mm | 52 to 56 | Room for the ESC, lengthways |
| `wall` | 3 mm | 1.6 to 4 | Wall thickness |
| `side_h` | 9 mm | 5 to 10 | Side height beside the ESC. Why: under 10, so the vents above the ESC's solid part stay open |
| `foam_low` | 1 mm | 0.5 to 3 | Foam under the ESC |
| `solid` | 5 mm | 3 to 6 | Plastic under the M4 heads. Why: one more than the ESP32 box has, to carry bigger ESCs of about 120 g |
| `head_deep` | 4.3 mm | 3.1 to 4.5 | M4 head pocket depth, for cap heads, which are 4 tall |
| `head_d` | 8.6 mm | 8.2 to 9.5 | M4 head pocket diameter |
| `screw_d` | 4.6 mm | 4.2 to 5 | M4 screw clearance |
| `switch_room` | 28 mm | 24 to 32 | Opening for the switch. Rough: the switch is allowed 24 long and 10 out, as its size and place come from photos |
| `switch_reach` | 11 mm | 9 to 14 | Room out to the switch guard |
| `guard_h` | 14 mm | 8 to 18 | Switch guard height |
| `shelf` | 11 mm | 8 to 12 | Wire shelf length |
| `tie_w` | 8.4 mm | 5.5 to 8.8 | Slots for the wires' cable ties, long enough for ties 7.6 wide. Why: the owner asked for room for bigger cable ties too |
| `tie_t` | 6.4 mm | 2 to 6.6 | Slots for the wires' cable ties, width. Why: the owner asked for these to be twice as wide, so thick ties and straps go through easily |
| `esc_tie` | 6.2 mm | 4.4 to 6.2 | Grooves for the ESC's two cable ties, for ties up to 4.8 wide. Why: the owner found the first print's grooves, 5.6 wide and 2 deep, too tight |
| `tie_deep` | 2.4 mm | 2 to 2.6 | Depth of those grooves |
| `cradle_w` | 22 mm | 14 to 24 | Room for the motor's connectors, across. Rough: gold connectors about 8 thick with their sleeves, judged from a photo |
| `cradle_h` | 26 mm | 16 to 28 | Height of the connector cradle |
| `cradle_l` | 62 mm | 24 to 66 | Length of the connector cradle |
| `tie_top` | 21.2 mm | 20 to 24.3 | Innermost tie over the ESC, from its middle. Why: the owner wanted wider ties to have more of the ESC to grip |
| `tie_top_2` | 23.1 mm | 21 to 24.3 | Outermost tie over the ESC, from its middle |
| `notch_deep` | 1.5 mm | 0.8 to 2.5 | Depth of the notches |
| `rib_h` | 5 mm | 2 to 6 | Height of the cradle's V ribs. Why: the owner suggested it |
| `rib_w` | 3 mm | 2 to 4 | Width of the cradle's V ribs |

## Floor, front half (`parts/floor_front.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `plate_t` | 10 mm |  | Plate's thickness |
| `tip` | 178 mm |  | Front end, ahead of the old rail's middle |
| `hinge_x` | 21 mm |  | Lower arms' hinges, from the car's middle |
| `hinge_z` | -5 mm |  | Hinges, below the plate's top |
| `outer_l` | 25 mm |  | Length of the outer hinge screws, M4 cap head. Why: the outer heads stand on the end face, 4 high, and stay 1 behind the gearbox's face |
| `inner_l` | 20 mm |  | Length of the inner hinge screws, M4 cap head |
| `thread_d` | 3.6 mm | 3.4 to 3.8 | Holes in the hinge lugs. Why: the screws cut their own thread in all three lugs |
| `head_d` | 7.6 mm | 7.4 to 8 | Pockets for M4 cap heads, which are 7 across and 4 high |
| `tip_gap` | 0.6 mm |  | Between the two screws' tips, inside the middle lug |
| `key_room` | 28 mm | 26 to 32 | Length of the channels behind the inner lugs: the screw going in, then a hex key's short leg |
| `key_swing` | 10 mm |  | Length of their wide ends, where the key's long leg swings. Why: no longer and wider than a 3 mm key needs, because the plate bends most just here, behind the gearbox |
| `key_side` | 5.8 mm | 5.4 to 7.6 | Half the width of those ends |
| `joint_d` | 3.5 mm | 3.4 to 3.8 | Holes for the screws that join the halves. Why: 4 before, so a screw found no hold |
| `m4_hole` | 4.4 mm |  | Holes for M4 screws that go on into another part |
| `m4_deep` | 4.4 mm | 4.2 to 5 | Pockets for M4 heads in the underside |
| `m3_hole` | 3.4 mm |  | Holes for M3 screws that go on into another part |
| `m3_head` | 6.2 mm | 6 to 6.5 | Pockets for M3 cap heads, which are 5.5 across and 3 high |
| `m3_deep` | 3.6 mm | 3.4 to 3.8 | Depth of those pockets under the battery rail. Why: an M3x12 then reaches 5.6 into the battery rail's insert |

## Floor, front half, posts for other servos (`parts/floor_front_servo.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `post_x` | 45 mm | 43 to 47 | Outer face of the servo's posts, from the car's middle |

## Floor, rear half (`parts/floor_rear.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `plate_t` | 10 mm |  | Plate's thickness |
| `tail` | 152 mm |  | Rear end, behind the old rail's middle |
| `hinge_x` | 21 mm |  | Lower arms' hinges, from the car's middle |
| `hinge_z` | -5 mm |  | Hinges, below the plate's top |
| `outer_l` | 25 mm |  | Length of the outer hinge screws, M4 cap head. Why: the outer heads stand on the end face, 4 high, and stay 1 behind the gearbox's face |
| `inner_l` | 20 mm |  | Length of the inner hinge screws, M4 cap head |
| `thread_d` | 3.6 mm | 3.4 to 3.8 | Holes in the hinge lugs. Why: the screws cut their own thread in all three lugs |
| `head_d` | 7.6 mm | 7.4 to 8 | Pockets for M4 cap heads, which are 7 across and 4 high |
| `lug_x` | 27 mm | 26.5 to 28 | Outer end of the middle lugs, from the car's middle. Why: 28 in the car's file, where the rear arms' inner webs cut 0.6 into these lugs |
| `tip_gap` | 0.6 mm |  | Between the two screws' tips, inside the middle lug |
| `key_room` | 28 mm | 26 to 32 | Length of the left channel behind the inner lug: the screw going in, then a hex key's short leg |
| `key_room_right` | 24.6 mm | 24.2 to 25 | Length of the right channel. Why: shorter, as the motor's rear slot starts here |
| `key_swing` | 10 mm |  | Length of the left channel's wide end, where the key's long leg swings. Why: no longer and wider than a 3 mm key needs, because the plate bends most just here, ahead of the gearbox |
| `key_side` | 5.8 mm | 5.4 to 7.6 | Half the width of the channels' wide ends |
| `m4_hole` | 4.4 mm |  | Holes for M4 screws that go on into another part |
| `m4_deep` | 4.4 mm | 4.2 to 5 | Pockets for M4 heads in the underside |
| `m3_hole` | 3.4 mm |  | Holes for M3 screws that go on into another part |
| `m3_head` | 6.2 mm | 6 to 6.5 | Pockets for M3 cap heads, which are 5.5 across and 3 high |
| `m3_deep` | 3.6 mm | 3.4 to 3.8 | Depth of those pockets under the battery rail. Why: an M3x12 then reaches 5.6 into the battery rail's insert |
| `guard_deep` | 5 mm | 4.8 to 5.2 | Depth of those pockets under the servo-side guard. Why: an M3x20 then ends level with the lock nut's top in the servo-side guard, as the M3x25 did |
| `shaft_near` | 23.5 mm | 23.2 to 24 | Motor's shaft at its nearest, from the car's middle. Why: 32 long before, far more than the gears need |
| `shaft_far` | 29.5 mm | 28.5 to 31 | Motor's shaft at its farthest: 28 teeth, and room to swing the gears apart |
| `inner_bolt` | -14.2 mm |  | Mount's inner screws, from the shaft |
| `outer_bolt` | 5 mm |  | Mount's outer screws, from the shaft |
| `slot_w` | 4 mm |  | Width of the slots, as in the car's file |
| `slot_rear` | -78.5 mm |  | Rear slot |
| `slot_front` | -43.5 mm |  | Front slot |
| `bar_w` | 15 mm |  | Width of the clamp bars. Why: washers 9 across lay half over the slot, dug into the plastic and let the screws slip |
| `bar_end` | 5 mm |  | Clamp bars, beyond their screws |
| `bar_play` | 0.2 mm |  | Room round a clamp bar |
| `motor_floor` | 3.5 mm | 3.4 to 4 | Plate left between the motor's mount and the clamp bars. Why: under the motor an M3x12 then ends 6.5 above the plate, like the M3x18 today, and stays 0.5 below the motor |
| `stop_x` | -1.75 mm |  | Inner stop's screw, from the car's middle |
| `stop_y` | -60.5 mm |  | Inner stop's screw |
| `stop_deep` | 4 mm | 3.6 to 4.4 | Depth of the pocket for its head |
| `servo_head_deep` | 2 mm | 1.8 to 2.2 | Pocket for the head of the joint screw under the servo, an M4x8. Why: it stood 2.2 high just where a taller servo's case ends, and would have limited its size |
| `shaft_x` | 27.65 mm | 23.5 to 29.5 | Motor's shaft as drawn |

## Front adapter (`parts/front_adapter.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `wall` | 1.5 mm | 1.3 to 3 | Thickness of the jaws' outer walls. Why: this wall is meant to be the weak link |
| `cap_top` | 21 mm | 18 to 21 | Top, from the screws |
| `cap_half` | 13.2 mm | 12 to 13.2 | Half the width of the cap over the socket |
| `screw_x` | 20 mm |  | The accessory's screws, from the middle |
| `front_t` | 8.6 mm | 8.4 to 10 | Thickness of the front, round the inserts. Why: a Ruthex M4 insert is 8.1 long |
| `insert_d` | 5.6 mm | 5.5 to 5.7 | Holes for two Ruthex M4 x 8.1 heat inserts |

## Front bumper (`parts/front_bumper.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `tall` | 24 mm | 20 to 30 | Height |
| `end_tall` | 14 mm | 10 to 20 | Height at the two outer tips |
| `screw_x` | 20 mm |  | Screws, from the middle, as on the old bumper |
| `screw_d` | 4.2 mm | 4 to 4.5 | Holes for the M4 screws |
| `washer_d` | 10.5 mm | 9.5 to 12 | Pockets for M4 washers |
| `keeper_d` | 3 mm | 2.6 to 3.8 | Narrow ring in each screw hole. Why: 3.0, down from 3.4 |

## Front hub (`parts/front_hub_right.step`, `parts/front_hub_left.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `big_d` | 15.2 mm | 15 to 15.6 | Inner seat, for the 10 x 15 x 4 bearing. Why: the bearing fits well in the car's own hubs, so this seat is exactly as wide as there |
| `small_d` | 10.3 mm | 10 to 10.6 | Outer seat, for the 5 x 10 x 4 bearing. Why: the owner's print was a bit too tight at 10.2, 2026-12-30, so it is 0.1 wider than in the car's own hubs |
| `pin_r` | 23.5 mm |  | Link's hole, behind the turning line |
| `link_d` | 3.3 mm | 3.1 to 3.5 | Hole for the link's M3 screw |
| `neck` | 5.2 mm | 4.8 to 6.4 | Width of the necks at their weak spot. Why: the hub is meant to give first when a front wheel hits a curb, before the arms and the bottom plate |
| `neck_z` | 11.8 mm |  | Weak spots, above and below the axle. Why: just below the screws' tips, so no steel holds a cracked neck together |
| `neck_r` | 2.5 mm |  | Rounding of the notches |
| `hole_end` | 12.3 mm | 12 to 12.4 | Bottom of the arms' screw holes, from the axle. Why: the M3 x 16 ends 12.8 from the axle |
| `rim` | 1.6 mm | 1.2 to 2 | Raised rim round the inner bearing. Why: with narrow necks the wall over this bearing bends more when the tire slides sideways into a curb |
| `push_d` | 3.1 mm | 3 to 3.4 | Holes for the hex key, in front of the axle and behind it. Why: a bearing sits tight and there was nothing to push on |
| `push_r` | 8.25 mm | 8 to 8.5 | Those holes, from the axle. Why: far enough out for the key to press on the big bearing's outer ring only, and to leave a firm wall round the… |
| `notch_r` | 4.8 mm | 4.5 to 4.85 | How far the two notches in the lip reach out, from the axle. Why: the small bearing's lip still touches its outer ring all round, so it holds as well as before |
| `pin_lean` | 12 deg | 0 to 15 | How far the link's screw leans outward. Why: upright, the ball ends reached the end of their tilt with the suspension arms hanging 18 degrees, and the… |

## Front lower arm (`parts/arm_front_lower_right.step`, `parts/arm_front_lower_left.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `length` | 84.97 mm |  | Hinge to ball, along the arm. Why: hinge, ball and shock screw stand to each other exactly as in the car's own arm, 85 from hinge to ball |
| `ball_z` | -2.5 mm |  | Ball, from the hinge's height |
| `bed` | -6.5 mm | -6.5 to -5 | Underside |
| `top` | 8 mm | 5 to 9 | Top of the box between hinge and shock. Why: today's arm is a flat 8 thick lattice |
| `half_w` | 15.2 mm | 14.8 to 15.2 | Outer sides of the knuckles, from the middle. Why: 11 wide gaps between the floor's lugs |
| `slot_half` | 4.8 mm | 4.8 to 5.2 | Inner sides of the knuckles, from the middle |
| `hinge_d` | 4.2 mm | 4.1 to 4.5 | Hinge holes. Why: 4.5 today, on a 4 mm screw |
| `foot_1` | 45.48 mm |  | Shock's inner hole, from the hinge. Why: the car's own hole, so ride height and stiffness stay as they are now |
| `foot_step` | 7.5 mm | 7.4 to 7.5 | Outer hole, beyond the inner one. Why: further out the car sits about 7 lower and a wheel's springing is about a quarter stiffer |
| `foot_z` | -1.8 mm |  | Shock's holes, from the hinge's height |
| `boss_y` | 20 mm |  | Shock's face, from the middle. Why: the shock's eye sits against this face, in the same plane as on the car's own arm |
| `bolt_d` | 3.2 mm | 3.1 to 3.5 | Holes for the shock's M3 x 25. Why: the same screw, nut and grip as in the new shock mount |
| `nut_w` | 5.55 mm | 5.5 to 5.7 | Slots for an M3 nut, dropped in from above, across its flats. Why: at 5.7 an ordinary nut turned in the printed slot |
| `nut_room` | 4.2 mm | 4.1 to 4.4 | Slots, along the screw. Why: long enough for a lock nut, 4 thick |
| `grip` | 0.15 mm | 0.05 to 0.25 | How far the ribs beside a nut reach in. Why: the ribs give way to the widest nut and still hold the narrowest one, so neither turns or falls out before… |
| `stop` | 0.3 mm | 0.2 to 0.4 | How far the ribs behind an ordinary nut reach in. Why: they stop an ordinary nut from sliding back, and only a lock nut's round collar passes between them |
| `push_d` | 3.2 mm | 3 to 3.6 | Holes in the underside, below the nuts. Why: a nut has to come out again |
| `nut_floor` | 9.9 mm | 9 to 11 | From the shock's face to the nut's seat |
| `seat_r` | 5.3 mm | 5.25 to 5.4 | Round seat of the ball. Why: 0.2 of room round the printed ball, as in the steering links, which print and turn well |
| `mouth_r` | 4.6 mm | 4.5 to 4.7 | Openings above and below the ball |

## Front socket (`parts/front_socket.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `screw_x` | 20 mm |  | Screws, from the middle, as on the bumper |
| `screw_d` | 4.3 mm | 4.2 to 4.5 | Holes for the M4 screws |
| `seat_t` | 5 mm | 4.8 to 7.2 | Plastic under each washer. Why: with a 0.8 washer an M4 x 16 then reaches 10.2 into the gearbox |
| `head_d` | 10.4 mm | 9.6 to 10.6 | Pockets for the M4 washers and heads |
| `deep` | 10.5 mm | 10.4 to 12 | Thickness. Why: the heads lie 0.7 below the front, so a foot slides past them |
| `neck` | 26 mm | 25 to 27 | Half the width beside the gearbox |
| `neck_t` | 3.2 mm | 3 to 4 | Thickness there, in front of which the flanks start |
| `lip` | 5.5 mm | 4 to 6 | How far each flank leans out, at 45 degrees |
| `play` | 0.25 mm | 0.2 to 0.3 | Play between a foot and each face. Why: 0.25 slides well on the accessory rail |
| `low` | -14.6 mm |  | Underside |
| `top` | 11.6 mm | 11 to 11.8 | Top. Why: two screw collars on the gearbox's upper half start at 12.3 |
| `lock_y` | 9 mm | 9 to 9.5 | Hand screw, from the gearbox. Why: a hand screw's knob has to turn in front of the gearbox, so its thread stands further forward than the rest |
| `boss_w` | 9 mm | 8 to 10 | Half the width of the thicker middle |
| `boss_y` | 14.5 mm | 14 to 15 | Front of the thicker middle |
| `insert_d` | 4 mm | 3.9 to 4.2 | Hole for the hand screw's M3 insert |

## Front upper arm (`parts/arm_front_upper.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `length` | 82.99 mm |  | Hinge to ball, along the arm. Why: 83 from hinge to ball, as in the car's own arm, so the wheel stands and moves as today |
| `ball_z` | 1.2 mm |  | Ball, from the hinge's height |
| `bed` | 5.2 mm |  | Flat top, which lies on the print bed |
| `under` | -3.4 mm | -4 to -2.5 | Underside of the legs |
| `half_w` | 14.8 mm | 14.5 to 14.8 | Outer sides of the knuckles, from the middle. Why: the slots in the gearbox's top reach from 4.5 to 15 |
| `slot_half` | 4.7 mm | 4.7 to 5 | Inner sides of the knuckles, from the middle |
| `leg` | 8 mm | 6 to 9 | Width of the two legs. Why: two legs that spread to the hinge take a knock from ahead better than today's lattice, with a quarter less… |
| `neck_half` | 5.4 mm | 5 to 6.5 | Half the width where the tire's inner side comes closest. Why: narrow, so the tire's inner side has room at full lock with the wheel hanging |
| `hinge_d` | 4.2 mm | 4.1 to 4.5 | Hinge holes |
| `seat_r` | 5.3 mm | 5.25 to 5.4 | Round seat of the ball, 0.2 larger than the ball |
| `mouth_r` | 4.6 mm | 4.5 to 4.7 | Openings above and below the ball |

## Gearbox bottom (`parts/gearbox_bottom.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `body_x` | 25 mm |  | Half the width of the body, as today |
| `body_y` | 30 mm |  | End face, from the middle, as today |
| `tall` | 25 mm |  | Underside, below the seam, as today |
| `column_x` | 27.5 mm | 26 to 28 | Outer side of the two corner columns, from the middle |
| `front_round` | 5 mm | 3 to 6 | Rounding of the corners at the end face. Why: a sharp corner is where a knock starts a crack |
| `rear_round` | 8 mm | 4 to 9 | Rounding of the corners at the snout |
| `slant_d` | 3.6 mm | 3.4 to 3.8 | Holes for the four slanted screws. Why: the holes were 3.8, and an M4 thread is 4.0 across, so the four screws that hold both halves together had 0.1… |
| `slant_deep` | 26 mm | 17 to 26 | Depth of those holes below the seam, along the screw. Why: the holes ended above the tips of the floor's screws, so in a landing only the layers between them held the… |
| `plate_d` | 3.5 mm | 3.4 to 3.6 | Holes for the floor's four M4 screws, as today |
| `plate_deep` | 11.5 mm | 10 to 12 | Depth of the holes for the floor's screws. Why: the screws only reached 6 into holes 10 deep |
| `insert_d` | 5.6 mm | 5.5 to 5.7 | Pockets for two Ruthex M4 x 8.1 heat inserts. Why: bumper, shovel, plow mount and spoiler share these two holes, and every change wore the plastic thread |
| `insert_deep` | 9.6 mm | 9.1 to 10 | Depth of the pockets, 1.5 more than the insert |
| `pinion_seat_d` | 10.1 mm | 10 to 10.3 | Seats of the drive gear's two 5 x 10 x 4 bearings, on the seam. Why: the owner's hub print was a bit too tight at 10.0, 2026-12-30, so these seats are 0.1 wider too |

## Gearbox top (`parts/gearbox_top.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `hinge_x` | 21 mm |  | Upper arms' hinges, from the middle |
| `hinge_z` | 20 mm |  | Hinges, above the seam |
| `swing_r` | 8 mm | 7.6 to 8.4 | Room round each hinge. Why: the car's own part has a flat floor 5 under the hinges, so the arms' corners, which reach 6.3, rubbed and… |
| `thread_d` | 3.6 mm | 3.4 to 3.8 | Holes in the middle lugs. Why: one screw used to run the whole length, 50 long with a nut |
| `pass_d` | 4.4 mm | 4.2 to 4.6 | Holes in the outer lugs |
| `head_d` | 7.6 mm | 7.4 to 8 | Pockets for the hinge screws' heads and the slanted screws' heads at the snout |
| `slant_d` | 4.4 mm | 4.2 to 4.6 | Holes for the four slanted screws. Why: at 4, an M4 screw cut a thread here too, and couldn't pull the halves together |
| `end_seat` | 5 mm | 4.8 to 5.2 | Plastic under the heads at the end face, along the screw. Why: the two cap heads stand 1.8 out of the end face, and what bolts to that face leaves room for them |
| `end_head_d` | 7.7 mm | 7.6 to 7.8 | Pockets for those two heads. Why: 7 across and square at the rim, a cap head must not sit on the rounding at the bottom |
| `end_hinge_d` | 7.4 mm | 7.3 to 7.6 | Pockets for the hinge screws' heads at the end face |
| `pocket_round` | 0.3 mm | 0.2 to 0.3 | Rounding of the floor under the slanted screws' heads at the end face. Why: the layers part first at the sharp corner of a pocket's floor |
| `column_x` | 27.5 mm | 26 to 28 | Outer side of the two corner columns at the end face, as on the lower half |
| `pinion_seat_d` | 10.1 mm | 10 to 10.3 | Seats of the drive gear's two 5 x 10 x 4 bearings, on the seam. Why: the owner's hub print was a bit too tight at 10.0, 2026-12-30, so these seats are 0.1 wider too |

## Gearbox top, rear (`parts/gearbox_top_rear.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `hinge_x` | 21 mm |  | Upper arms' hinges, from the middle |
| `hinge_z` | 20 mm |  | Hinges, above the seam |
| `swing_r` | 8 mm | 7.6 to 8.4 | Room round each hinge, for today's arms and the redrawn ones. Why: the car's own part has a flat floor 5 under the hinges, so the arms' corners, which reach 6.3, rubbed and… |
| `thread_d` | 3.6 mm | 3.4 to 3.8 | Holes in the middle lugs. Why: one screw used to run the whole length, 50 long with a nut |
| `pass_d` | 4.4 mm | 4.2 to 4.6 | Holes in the outer lugs |
| `head_d` | 7.6 mm | 7.4 to 8 | Pockets for the hinge screws' heads and the slanted screws' heads at the snout |
| `slant_d` | 4.4 mm | 4.2 to 4.6 | Holes for the four slanted screws. Why: at 4, an M4 screw cut a thread here too, and couldn't pull the halves together |
| `end_seat` | 4.5 mm | 4.2 to 5 | Plastic under the heads at the end face, along the screw. Why: in the car's own part it is 5, and the cap heads stand 1.8 out of the end face |
| `end_head_d` | 7.4 mm | 7.3 to 7.6 | Pockets for those two heads |
| `column_x` | 27.5 mm | 26 to 28 | Outer side of the two corner columns at the end face, as on the new lower half |
| `pinion_seat_d` | 10.1 mm | 10 to 10.3 | Seats of the drive gear's two 5 x 10 x 4 bearings, on the seam. Why: the owner's hub print was a bit too tight at 10.0, 2026-12-30, so these seats are 0.1 wider too |

## Grille guard (`parts/grille_guard.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `fitted` | 1 | 0 to 1 | 1 as it sits on the bumper, 0 flat as it prints |
| `tube` | 6 mm | 5 to 7 | Width of the tubes |
| `edge` | 1.4 mm | 0.8 to 1.6 | Bevel along the front |
| `tall` | 64 mm | 40 to 68 | Top, above the deck. Why: higher than the front shocks and their mount, which end 42 above the deck |
| `side_top` | 55 mm | 34 to 62 | Top of the side loops, above the deck |
| `cross` | 27 mm | 14 to 40 | Cross tube's middle, above the deck |
| `out` | 138 mm | 128 to 146 | Side loops' outer tube, along the guard from the middle |
| `round` | 16 mm | 8 to 24 | Radius of the corners |
| `strip_l` | 11 mm | 8 to 14 | Length of the bending strips |
| `strip_t` | 2 mm | 1.5 to 2.4 | Thickness of the bending strips. Why: bent once by 19 degrees over 11, a 2.0 thick strip stretches by about 3 percent |
| `foot_t` | 4 mm | 3 to 4 | Thickness of the inner feet |

## Half ball, 8.8 mm (`parts/half_ball.step`)

No named sizes.

## Hand screw knob (`parts/lock_knob.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `across` | 14 mm | 12 to 14 | Width across the flats. Why: it has to turn between the rail's two lips, which are 17 apart |
| `tall` | 6.6 mm | 6 to 8 | Height |
| `screw_d` | 3.3 mm | 3.2 to 3.5 | Hole for the screw |
| `nut_flats` | 5.6 mm | 5.5 to 5.8 | Nut pocket, across its flats |
| `nut_deep` | 3.6 mm | 3.4 to 3.8 | Depth of the nut pocket. Why: the nut stands 0.4 proud, so the nut presses on the foot and not the knob |

## Lid (`parts/lid.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `joint_gap` | 0.3 mm | 0.2 to 0.5 | Gap between lid and box wall |
| `skirt` | 1.8 mm | 1.6 to 2.4 | Thickness of the overlapping skirt |
| `head_room` | 6.9 mm | 5.5 to 12 | Room above the board. Why: the first lid pressed on the radio module |
| `top_t` | 2.4 mm | 1.8 to 4 | Top thickness |
| `side_t` | 2 mm | 1.6 to 3 | Wall thickness above the joint |
| `foam_gap` | 2.2 mm | 2 to 3 | Gap for foam over the USB ports and pins |
| `solder_h` | 1.2 mm | 0.5 to 2 | Height of the solder tips. Rough: solder tips of the pin rows, by eye from a photo |
| `jack_y` | 45 mm | 44.8 to 45.1 | Antenna, along the box. Why: as far to the front as the wall allows |
| `jack_z` | 35.4 mm | 35.3 to 35.6 | Antenna's height above the box's floor |
| `house_out` | 19 mm | 18.8 to 20 | Outside of the antenna block, from the middle. Why: the jack's seat stands clear of the joint with the box |
| `panel` | 3.2 mm | 2.4 to 3.4 | Plastic behind the antenna nut. Rough: how long the thread is comes from a photo |
| `jack_room` | 0.05 mm | 0 to 0.6 | Clearance around the antenna thread |
| `hook_mouth` | 1.3 mm | 1 to 1.8 | Mouth of the antenna wire hooks. Rough: the antenna lead looks 1.1 to 1.4 thick in a photo |
| `lug_t` | 6 mm | 4 to 7 | Plastic under the lid's screw heads. Why: the tops slope at 45 degrees, so the lid still prints on its flat top without supports |
| `lid_head` | 7 mm | 6 to 7.5 | Room for the lid's screw heads. Rough: a standard M3 button head is 5.7 across and a cap head 5.5 |

## Link ball, printed in place (`parts/link_ball.step`)

No named sizes.

## Motor clamp bar, front (`parts/motor_clamp_bar_front.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `spacing` | 19.2 mm |  | Between the mount's two screws |
| `beyond` | 5 mm |  | Bar beyond each screw |
| `wide` | 15 mm |  | Width |
| `thick` | 2.6 mm | 2.4 to 2.7 | Thickness. Why: thick enough that an M3x16 ends 0.7 below the roof of its hole in the motor's mount, and thin enough that its… |
| `bolt_hole` | 3.2 mm |  | Holes for M3 screws |
| `washer_d` | 9.8 mm |  | Pocket for the washer under the motor. Why: under the motor the M3x12 has to end 6.5 above the plate, so its washer lies deeper |
| `washer_deep` | 1.4 mm | 1.2 to 1.6 | Its depth |

## Motor clamp bar, rear (`parts/motor_clamp_bar_rear.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `spacing` | 19.2 mm |  | Between the mount's two screws |
| `beyond` | 5 mm |  | Bar beyond each screw |
| `wide` | 15 mm |  | Width |
| `thick` | 2.6 mm | 2.4 to 2.7 | Thickness. Why: thick enough that an M3x16 ends 0.7 below the roof of its hole in the motor's mount, and thin enough that its… |
| `bolt_hole` | 3.2 mm |  | Holes for M3 screws |
| `notch_w` | 11 mm | 7 to 11.6 | Width of the notch. Why: without it the bar had to come off first |
| `notch_deep` | 4.5 mm | 4 to 4.8 | Depth of the notch |
| `notch_x` | -0.4 mm |  | Middle of the notch, from the bar's middle |

## Motor clamp strip, metal (`parts/motor_clamp_strip.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `spacing` | 19.2 mm |  | Between the mount's two screws |
| `beyond` | 5 mm |  | Strip beyond each screw |
| `wide` | 15 mm |  | Width |
| `thick` | 1.5 mm |  | Thickness |

## Motor inner stop (`parts/motor_stop.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `high` | 8.6 mm |  | Height |
| `below` | 1.6 mm |  | Plastic under the insert. Why: the screw pulls the insert down onto this floor, into the plastic |
| `insert_d` | 4 mm | 3.9 to 4.1 | Hole for a Ruthex RX-M3x5.7 insert, pressed in from the top |
| `bolt_hole` | 3.4 mm |  | Hole for an M3x12 from below |

## Motor mount (`parts/motor_mount.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `axis_z` | 25.5 mm |  | Height of the motor's shaft. Why: half a millimeter above the big gear's shaft, so the nut under a 37 motor still fits |
| `motor_d` | 37 mm | 35.5 to 37 | Largest motor diameter. Why: the owner wants other motors to fit without a new mount |
| `face_y` | -75 mm |  | Motor's front face, as in the old mount |
| `plate_t` | 4 mm | 3.5 to 6 | Thickness of the face plate. Why: the owner asked for a slimmer face plate |
| `foot_t` | 6 mm | 6 to 7 | Thickness of the plate's foot, round the rear nuts |
| `foot_h` | 10.4 mm | 10 to 10.8 | Height of the thick foot's back edge |
| `step_h` | 1 mm | 0.8 to 2 | Slope from the foot up to the thin plate |
| `bolt_circle` | 25 mm |  | Circle of the motor's face screws |
| `boss_d` | 14 mm | 12 to 15 | Hole for the ring around the motor's shaft |
| `base_h` | 13 mm | 9 to 14 | Height of the cradle's inner side |
| `inner_x` | 21.5 mm | 19.5 to 22 | Base's inner side, from the shaft |
| `outer_x` | 19.5 mm | 18 to 20 | Base's outer side, from the shaft |
| `side_x` | 22 mm | 20 to 24 | Cradle's outer side, from the shaft |
| `rear_slot` | -78.5 mm |  | Rear slot |
| `front_slot` | -43.5 mm |  | Front slot |
| `slot_w` | 4 mm |  | Slot width |
| `nose` | 8 mm | 0 to 8 | Extra length of the base, toward the front. Why: the owner asked for a longer base under the motor's wire end |
| `cap_room` | 1 mm | 0.5 to 2 | Extra room under the motor's black end cap |
| `nut_flats` | 5.7 mm | 5.6 to 6 | Nut pocket, across its flats. Why: at 5.9 the nuts fell out of the first print while it was being fitted |
| `nut_grip` | 0.25 mm | 0.1 to 0.3 | How far each small rib in a nut pocket reaches in, to hold the nut. Why: at 0.2 the nuts could still slide back while a screw was being started |
| `nut_h` | 4.4 mm | 4 to 4.6 | Height of a nut pocket |
| `nut_z` | 4 mm | 3 to 5 | Plastic under each nut |
| `low_nut_z` | 3 mm | 2.8 to 3.2 | Plastic under the nut below the motor |
| `bolt_hole` | 3.4 mm | 3.2 to 3.4 | Hole for an M3 screw |
| `inner_bolt` | -14.2 mm |  | Inner slot screws, from the shaft. Why: the slots in the chassis start 8 from the car's middle |
| `outer_bolt` | 5 mm |  | Outer slot screw, from the shaft |
| `push_x` | 16 mm |  | Flat for the adjuster screw, from the shaft. Why: clears the servo-side guard's 15 high pad, so the mount can slide over it |
| `wing_z` | 16.5 mm | 16.5 to 20 | Underside of the cradle's outer side, over the pad |
| `band_w` | 9.9 mm | 9 to 11 | Groove for two cable ties side by side, up to 4.8 wide each |
| `band_y` | -52 mm |  | Cable ties, from the old rail's middle. Why: at -52.3 the motor adjuster in the guard rubbed on the rear tie |

## Off-road front bumper (`parts/offroad_bumper.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `top` | 28 mm | 24 to 30 | Deck, above the screws |
| `low` | 12 mm | 8 to 12 | Lower edge in the middle, below the screws. Why: no lower than the bumper that it replaces, 69 above the ground |
| `nose` | 76 mm | 70 to 80 | Front, from the adapter's face |
| `flat_half` | 58 mm | 54 to 64 | Half the flat middle |
| `bend_x` | 112 mm | 104 to 118 | Second bend, from the middle |
| `bend_y` | 57 mm | 52 to 64 | Second bend, from the adapter's face |
| `tip_x` | 154 mm | 150 to 154 | Outer end, from the middle. Why: the owner chose 308 wide, to cover the wheels |
| `tip_y` | 28 mm | 26 to 36 | Outer end, from the adapter's face |
| `tip_low` | 0 mm | -8 to 6 | Lower edge at the outer end, from the screws |
| `skin` | 2.1 mm | 2 to 3.2 | Outer walls |
| `deck` | 1.2 mm | 0.96 to 2 | Deck. Why: thin, so that it buckles in a hit and leaves the folding to the upright walls |
| `chin_z` | 3 mm | 0 to 6 | Where the lower edge starts to slope back |
| `chin_a` | 40 deg | 25 to 45 | Slope of the lower edge, from upright |
| `strut` | 2.4 mm | 2.1 to 3.6 | Struts between the walls |
| `back_t` | 2.8 mm | 2.1 to 4 | Wall at the back |
| `leg` | 4.5 mm | 4 to 6 | Legs and ring behind the walls |
| `inner_low` | 6 mm | 0 to 8 | Lower edge of the walls inside |
| `screw_x` | 20 mm |  | Screws, from the middle, as in the adapter |
| `screw_d` | 4.2 mm | 4 to 4.5 | Holes for the M4 screws |
| `washer_d` | 10.5 mm | 9.5 to 12 | Seats for the M4 washers |
| `keeper_d` | 3 mm | 2.6 to 3.8 | Narrow ring in each screw hole. Why: tested on a printed strip of rings from 3.0 to 3.8 |
| `lamp_z` | 13 mm | 11 to 15 | Lamps, above the screws |
| `lamp_apart` | 19 mm | 17 to 21 | Between the two lamps of a side |
| `lamp_d` | 13.6 mm | 11 to 14 | Lamp, at its rim |
| `lamp_in` | 12 deg | 0 to 19 | Lamps turned forward from their face |
| `lamp_down` | 4 deg | 0 to 8 | Lamps turned down |
| `lens_d` | 5.3 mm | 5.1 to 5.6 | Slot for the LED's lens. Rough: only the lens, 5 across, is known |
| `collar_d` | 5.9 mm | 5.4 to 6.8 | Springy cradle for the LED's collar |
| `cradle_l` | 5.5 mm | 4 to 7 | Length of the cradle |
| `prong_t` | 2 mm | 1.6 to 2.6 | Thickness of the cradle's two prongs |
| `collar_at` | 10 mm | 9 to 11 | Front of the collar, behind the lamp's rim |
| `lug_x` | 47 mm |  | Guard's inner feet, from the middle |
| `lug_out` | 14 mm | 12 to 20 | Guard's outer feet, from the second bend |
| `lug_z` | 16 mm | 12 to 18 | Guard's screws, above the bumper's |
| `lug_w` | 10 mm |  | Width of the guard's inner feet |
| `foot_w` | 6.4 mm |  | Room for the guard's outer feet, which are 6 wide |
| `tube_t` | 6 mm |  | Thickness of the guard |
| `pad` | 1.8 mm |  | Pads in front of the guard's inner feet. Why: the guard's inner feet are 4 thick, and the lock nuts sit behind them |
| `mouth` | 1 mm | 0.8 to 2 | Gap of the wire hooks |
| `hook_t` | 3 mm | 2.4 to 5 | Thickness of the ribs at the wire hooks |
| `plug_z` | 10.5 mm | 9 to 12 | Under the plug of the lamps' wires, above the screws |

## Phone base (`parts/phone_base.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `bolt_d` | 3.4 mm | 3.2 to 3.6 | Holes for the M3 screws |
| `ear_t` | 5.8 mm | 4 to 6 | Thickness of an ear |
| `ear_in` | 13.3 mm | 13 to 14 | Inner side of an ear, from the middle. Why: wide apart, so a side jolt can't bend them, and the same as before, so the printed holder fits |
| `pivot_y` | 6 mm |  | Pivot, from the brace's end |
| `pivot_z` | 28 mm | 20 to 30 | Pivot, above the brace. Why: 10 higher than on the first base |
| `lock_r` | 14 mm |  | Lock screws, from the pivot |
| `body_t` | 1.8 mm | 1 to 3 | Height at which the ears' front starts to lean forward, above the foot |
| `web_h` | 7.2 mm | 0 to 7.6 | Height of the wall between the ears, above the foot. Why: a solid wall joins the two ears up to here, as a jolt bends them hardest just above the foot |
| `ear_front` | 8.3 mm | 8 to 8.5 | Front of the ears at the foot, from the brace's end. Why: the ears pass over the rail's front wall when the stand slides |
| `ear_rear` | -0.8 mm | -1 to 0 | Rear of the ears beside the rib, from the brace's end. Why: the left ear passes the middle rib of the rear shock mount when the stand slides |
| `rib_top` | 27.8 mm | 27.6 to 30 | Height at which the ears step back, above the brace |

## Phone holder (`parts/phone_holder.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `wide` | 44 mm | 36 to 60 | Width of the holder |
| `plate_t` | 8 mm |  | Thickness of the plate behind the phone |
| `face_y` | 4 mm |  | Side of the plate that the phone rests on |
| `low_z` | 23 mm |  | Bottom of the holder, above the pivot |
| `lip_t` | 4.5 mm | 3 to 6 | Thickness of the lip under the phone |
| `room` | 14 mm | 10 to 18 | Room for the phone's thickness. Why: phones are 7 to 9 thick, up to 13 in a case |
| `flange` | 5.6 mm | 4 to 6 | Thickness of the two flanges between the ears |
| `nut_z` | 65 mm |  | Clamp screws, above the pivot |
| `nut_x` | 15 mm |  | Clamp screws, from the middle |
| `nut_deep` | 5.7 mm | 5.5 to 5.9 | Depth of the nut pockets |
| `nut_flats` | 5.7 mm | 5.6 to 6 | Nut pocket, across its flats. Why: at 5.9 the nuts fell out while a screw was being started |
| `nut_grip` | 0.2 mm | 0.1 to 0.3 | How far each small rib in a nut pocket reaches in, to hold the nut |

## Phone jaw (`parts/phone_jaw.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `jaw_t` | 5.5 mm |  | Thickness of the sliding plate. Why: a 12 long screw then ends level with the phone's side of the holder |
| `arm_t` | 4.5 mm | 3 to 6 | Thickness of the arm over the phone |

## Phone stand knob (`parts/stand_knob.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `across` | 10 mm | 9 to 10.2 | Width. Why: it has to pass the head of the holder's pivot screw |
| `head_z` | 8 mm | 7.8 to 8.4 | Seat of the screw's head, above the underside. Why: the screw's tip then has to rise only 4.6 to leave the insert, and the knob stays 1.5 below the pivot screw's… |
| `head_d` | 5.9 mm | 5.8 to 5.95 | Seat of the screw's head, across. Why: round, so only the screw's head goes in |
| `head_deep` | 0.6 mm | 0.4 to 1 | Its depth |
| `slope` | 1.5 mm | 1 to 1.5 | The top's 45 degree slope |
| `screw_d` | 3.3 mm | 3.2 to 3.5 | Hole for the screw |
| `nut_flats` | 5.6 mm | 5.5 to 5.8 | Nut's pocket, across its flats |
| `nut_deep` | 3.6 mm | 3.4 to 3.8 | Its depth. Why: a lock nut stands 0.4 proud, so the nut presses on the foot and not the knob |
| `groove_r` | 1 mm | 0.8 to 1.2 | Rounding of the ten finger grooves |
| `groove_deep` | 0.5 mm | 0.3 to 0.6 | Their depth |

## Plough blade, one half (`parts/plough_blade.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `long` | 172.5 mm |  | Length of one half |
| `wall` | 4 mm | 3 to 5 | Thickness of the curved wall. Why: 4, up from 2.4 |
| `screw_d` | 3.6 mm | 3.3 to 3.8 | Holes for the M3 screws |

## Plough edge strip (`parts/plough_edge.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `long` | 172.5 mm |  | Length, as one blade half |

## Plough mount (`parts/plough_mount.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `screw_x` | 20 mm |  | Screws, from the middle, as on the bumper |
| `screw_d` | 4.2 mm | 4 to 4.5 | Holes for the M4 screws |
| `keeper_d` | 3.4 mm | 3 to 3.8 | Narrow ring in each screw hole. Why: 3.4 here, not the 3.0 that was snug on the TPU test strip |
| `angle_d` | 3.5 mm | 3.3 to 3.7 | The four holes for the two M3 screws that set the blade's angle |

## Plough push frame (`parts/plough_frame.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `screw_d` | 3.4 mm | 3.2 to 3.6 | Holes for the M3 screws in the tongue |
| `pin_d` | 3.5 mm | 3.3 to 3.7 | Hinge holes |
| `height_d` | 3.4 mm | 3.2 to 3.6 | Hole for the ride-height screw |

## Plough swivel (`parts/plough_swivel.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `insert_d` | 4 mm | 3.9 to 4.2 | Pockets for the two M3 heat inserts |
| `screw_d` | 3.4 mm | 3.2 to 3.6 | Holes for the two M3 screws, above the inserts |
| `pin_d` | 3.5 mm | 3.3 to 3.7 | Hinge holes |

## Rear adapter (`parts/rear_adapter.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `wall` | 1.8 mm | 1.3 to 3 | Thickness of the jaws' outer walls. Why: these walls are meant to be the weak link, before the gearbox splits at its inserts |
| `cap_top` | 26 mm | 21 to 30 | Top, from the screws. Why: the back leans on the gearbox up here |
| `cap_half` | 13.2 mm | 12 to 13.2 | Half the width of the cap over the socket |
| `screw_x` | 20 mm |  | The accessory's screws, from the middle |
| `front_t` | 8.6 mm | 8.4 to 10 | Thickness of the front, round the inserts. Why: a Ruthex M4 insert is 8.1 long |
| `insert_d` | 5.6 mm | 5.5 to 5.7 | Holes for two Ruthex M4 x 8.1 heat inserts |
| `arm_in` | 27.5 mm | 27 to 29 | Inner side of the two arms, from the middle. Why: the spoiler's feet reach 25.5 out, and its hex key passes beside them |
| `arm_t` | 8.5 mm | 7 to 9 | Width of the arms. Why: the wires lie in a channel in the left arm's top, with 1.7 of plastic on each side |
| `back` | 51 mm | 50.5 to 56 | End of the arms, where the bumper lies, from the gearbox. Why: the spoiler's post ends 49.35 behind the gearbox, so the bumper stays 1.65 clear of it |
| `pad_out` | 45.5 mm | 45 to 47 | Outer side of the bumper's seats, from the middle |
| `pad_t` | 10 mm | 9.6 to 12 | Thickness of those seats |
| `arm_low` | -12 mm | -14 to -3 | Lower edge of the arms, from the screws |
| `bumper_x` | 40 mm | 39 to 41 | The bumper's screws, from the middle |
| `bumper_z` | 6 mm | 4 to 8 | The bumper's screws, above the spoiler's |
| `nut_seat` | 15.4 mm | 15 to 15.6 | Seat of the hand screw's lock nut, above the screws |
| `press` | 0.35 mm | 0.25 to 0.45 | How far the four ribs reach that take out the play |
| `wire_w` | 5 mm | 4 to 5.2 | Channel for the lamps' wires |

## Rear hand screw knob (`parts/rear_knob.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `grip_d` | 20 mm | 16 to 22 | Grip, across |
| `grip_z` | 8.6 mm | 8 to 10 | Height of the grip. Why: it ends level with the underside of the car's bottom plate just ahead of it, so stones don't reach it first |
| `tall` | 32 mm |  | Whole height |
| `neck_d` | 10.8 mm | 10.4 to 11.2 | Neck, across. Why: a hit on the grip leans the neck on the socket's bore, and doesn't bend the screw |
| `nut_flats` | 5.6 mm | 5.5 to 5.8 | Lock nut's pocket, across its flats |
| `nut_deep` | 4.2 mm | 4.1 to 4.4 | Its depth |
| `web` | 2.8 mm | 2.6 to 3 | Plastic between nut and screw head |
| `head_d` | 6.2 mm | 6 to 6.6 | Bore for the screw's head and the hex key |
| `screw_d` | 3.3 mm | 3.2 to 3.5 | Hole for the screw |
| `bar_d` | 2.8 mm | 2.7 to 3.2 | Hole across the grip |

## Rear hub (`parts/rear_hub.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `toe` | 1.5 deg | 0 to 2.5 | Toe-in of the wheel. Why: rear wheels that point slightly inward steady a fast car in a straight line |
| `pin_z` | 24.75 mm |  | Pins above and below the axle, as today |
| `pin_x` | -4.5 mm |  | Pins inside the zero, as today |
| `pin_d` | 3.6 mm | 3.4 to 3.8 | Holes for the M4 x 25 pins. Why: 4.5 today on a 4 mm screw, in lugs 9 long, so the wheel could turn about 3 degrees by itself |
| `lug_w` | 9.6 mm | 9 to 9.7 | Lugs, in the arms' 10 wide gaps |
| `outer` | 9.5 mm |  | Outer face |
| `inner` | -2.5 mm |  | Inner face |
| `big_d` | 15 mm | 14.9 to 15.3 | Inner seat, for the 10 x 15 x 4 bearing. Why: the bearing fits well in the car's own rear hubs, so this seat is exactly as wide as there |
| `small_d` | 10.1 mm | 9.9 to 10.3 | Outer seat, for the 5 x 10 x 4 bearing. Why: the owner's print was a bit too tight at 10.0, 2026-12-30, so it is 0.1 wider than in the car's own hubs |
| `big_end` | 3.5 mm | 2.5 to 4.5 | Inner seat's end, where the big bearing and with it the axle stop. Why: 2.5 was printed with the lip at 1.0, and the pin of the wheel's hex didn't go into the axle's cross hole,… |
| `lip` | 1 mm | 0.8 to 1.2 | Lip outside the small bearing. Why: it only keeps the small bearing in |
| `push_d` | 3.1 mm | 3 to 3.4 | Holes for the hex key, in front of the axle and behind it. Why: a bearing sits tight and there was nothing to push on |
| `push_r` | 8.1 mm | 7.9 to 8.3 | Those holes, from the axle. Why: far enough out for the key to press on the big bearing's outer ring only |
| `notch_r` | 4.8 mm | 4.5 to 4.85 | How far the two notches in the lip reach out, from the axle. Why: the small bearing's lip still touches its outer ring all round, so it holds as well as before |

## Rear lower arm (`parts/arm_rear_lower_right.step`, `parts/arm_rear_lower_left.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `pin_x` | 78.97 mm |  | Hinge to the hub's pin, along the arm. Why: hinge, hub pin and shock screw stand to each other exactly as in the car's own arm, 79 from hinge to pin |
| `pin_z` | -2.5 mm |  | Hub's pin, from the hinge's height |
| `bed` | -6.5 mm | -6.5 to -5 | Underside |
| `top` | 8 mm | 5 to 9 | Top of the box between hinge and shock. Why: today's arm is a flat 8 thick lattice |
| `half_w` | 15.2 mm | 14.8 to 15.2 | Outer sides of the knuckles, from the middle. Why: 11 wide gaps between the floor's lugs |
| `slot_half` | 4.8 mm | 4.8 to 5.2 | Inner sides of the knuckles, from the middle |
| `hinge_d` | 4.2 mm | 4.1 to 4.5 | Holes at the hinge and at the hub's pin. Why: 4.4 and 4.5 today, on a 4 mm screw |
| `fork_half` | 5 mm |  | Half the gap for the hub's lug, as today |
| `foot_1` | 44.97 mm |  | Shock's inner hole, from the hinge. Why: the car's own hole, so ride height and stiffness stay as they are now |
| `foot_1_z` | -1.85 mm |  | Its height, from the hinge's |
| `foot_2` | 52.47 mm |  | Shock's outer hole, from the hinge. Why: further out the car sits about 7 lower and a wheel's springing is about a quarter stiffer |
| `foot_2_z` | -2 mm |  | Its height, from the hinge's |
| `boss_y` | 20 mm |  | Shock's face, from the middle. Why: the shock's eye sits against this face, in the same plane as on the car's own arm |
| `bolt_d` | 3.2 mm | 3.1 to 3.5 | Holes for the shock's M3 x 25. Why: the same screw, nut and grip as in the new shock mount |
| `nut_w` | 5.55 mm | 5.5 to 5.7 | Slots for an M3 nut, dropped in from above, across its flats. Why: at 5.7 an ordinary nut turned in the printed slot |
| `nut_room` | 4.2 mm | 4.1 to 4.4 | Slots, along the screw. Why: long enough for a lock nut, 4 thick |
| `grip` | 0.15 mm | 0.05 to 0.25 | How far the ribs beside a nut reach in. Why: the ribs give way to the widest nut and still hold the narrowest one, so neither turns or falls out before… |
| `stop` | 0.3 mm | 0.2 to 0.4 | How far the ribs behind an ordinary nut reach in. Why: they stop an ordinary nut from sliding back, and only a lock nut's round collar passes between them |
| `push_d` | 3.2 mm | 3 to 3.6 | Holes in the underside, below the nuts. Why: a nut has to come out again |
| `nut_floor` | 9.9 mm | 9 to 11 | From the shock's face to the nut's seat |
| `pin_head_d` | 7.6 mm | 7.4 to 8 | Pocket for the M4 cap head, which is 7 across and 4 high. Why: head and nut are sunk, so an M4 x 25 is enough and nothing stands out towards the rim, which passes close by |
| `pin_head_deep` | 4 mm |  | Its depth |
| `pin_nut_w` | 7.1 mm | 7.05 to 7.3 | Pocket for the M4 lock nut, across the flats |
| `pin_nut_deep` | 6 mm |  | Its depth |

## Rear socket (`parts/rear_socket.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `screw_x` | 20 mm |  | Screws, from the middle, as on the bumper |
| `screw_d` | 4.3 mm | 4.2 to 4.5 | Holes for the M4 screws |
| `seat_t` | 5 mm | 4.8 to 7.2 | Plastic under each washer. Why: with a 0.8 washer an M4 x 16 then reaches 10.2 into the gearbox |
| `head_d` | 10.4 mm | 9.6 to 10.6 | Pockets for the M4 washers and heads |
| `deep` | 10.5 mm | 10.4 to 12 | Thickness. Why: the heads lie 0.7 below the front, so a foot slides past them |
| `neck` | 26 mm | 25 to 27 | Half the width beside the gearbox |
| `neck_t` | 3.2 mm | 3 to 4 | Thickness there, in front of which the flanks start |
| `lip` | 5.5 mm | 4 to 6 | How far each flank leans out, at 45 degrees |
| `play` | 0.25 mm | 0.2 to 0.3 | Play between a foot and each face. Why: 0.25 slides well on the accessory rail |
| `low` | -14.6 mm |  | Underside |
| `top` | 11.6 mm | 11 to 11.8 | Top. Why: two screw collars on the gearbox's upper half start at 12.3 |
| `lock_y` | 9 mm | 9 to 9.5 | Hand screw, from the gearbox. Why: a hand screw's knob has to turn in front of the gearbox, so its thread stands further forward than the rest |
| `boss_w` | 9 mm | 8 to 10 | Half the width of the thicker middle |
| `boss_y` | 14.5 mm | 14 to 15 | Front of the thicker middle |
| `insert_d` | 4 mm | 3.9 to 4.2 | Hole for the hand screw's M3 insert |
| `bore_r` | 6 mm | 5.8 to 6.2 | Bore for the knob's neck. Why: under the car's tail there are at least 18 of free room round the knob, except at its front |
| `bore_top` | 7 mm | 6.6 to 7.2 | End of that bore, where the knob presses. Why: the knob's screw is an M3 x 20, the longest that has its thread up to the head |

## Rear spoiler (`parts/rear_spoiler.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `span` | 160 mm | 140 to 170 | Width |
| `post_deep` | 30 mm | 24 to 32 | Depth of the post, front to back |
| `wall` | 2.8 mm | 1.6 to 3 | Thickness of the post's rear and side walls |
| `front_wall` | 2.4 mm | 2 to 3 | Thickness of the post's front wall, which lies on the gearbox |
| `foot_t` | 7.2 mm | 6 to 8 | Thickness at the screws |
| `screw_x` | 20 mm |  | Screws, from the middle, as on the car's own spoiler |
| `screw_z` | -35 mm |  | Screws, below the gearbox's top |
| `screw_d` | 4.3 mm | 4.2 to 4.5 | Holes for the M4 screws |
| `ear_x` | 25.5 mm | 25 to 27 | Outer side of a foot, from the middle |
| `plate_t` | 3 mm | 2 to 4 | Thickness of an end plate |
| `notch_d` | 6 mm | 5.5 to 7 | Notches in the ribs for the hex key to the shocks' upper screws. Why: the front rib's lower edge stood 0.8 in the way of a straight 2.5 key, 4 behind the screw's head, so the key… |
| `head_pocket_d` | 8 mm | 7.6 to 8.4 | Pockets for the heads of the gearbox's two slanted screws |
| `head_reach` | 9.5 mm | 9.2 to 9.8 | End of those pockets, above the gearbox's seam along the screw. Rough: from the car's file, where the seat is 5 above the seam and a cap head 4 high |

## Rear step bumper (`parts/rear_step_bumper.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `half` | 118 mm | 80 to 120 | Half the width. Why: it covers more than half of each tire from behind and stays 34 inside the tires' outer sides, so in a turn… |
| `tube_d` | 24 mm | 23 to 26 | Tube, across |
| `tube_z` | 6 mm | 4 to 8 | Tube's middle, above the gearbox's screws |
| `skirt` | 5 mm | 4 to 6 | Straight part of the tube's section, before it turns round |
| `skin` | 2.8 mm | 2.1 to 3 | Walls of the tube |
| `bend_x` | 86 mm | 80 to 100 | Where the ends start to sweep forward, from the middle |
| `sweep` | 8 deg | 0 to 9 | Sweep of the ends |
| `lamp_1` | 57 mm | 54 to 60 | Inner lamps, from the middle |
| `lamp_2` | 75 mm | 72 to 78 | Outer lamps, from the middle |
| `lamp_d` | 12.5 mm | 11 to 13.6 | Lamp, at its rim |
| `lamp_deep` | 11.5 mm | 10 to 12.5 | Front of an LED's collar, behind the tube's rearmost line |
| `lens_d` | 5.3 mm | 5.1 to 5.6 | Hole for the LED's lens. Rough: only the lens, 5 across, is known |
| `collar_d` | 5.9 mm | 5.4 to 6.8 | Springy socket for the LED's collar |
| `prong_t` | 1.8 mm | 1.4 to 2.4 | Thickness of the socket's four fingers |
| `mouth` | 1 mm | 0.8 to 2 | Gap of the wire gates |
| `hoop_low` | -30 mm | -40 to -20 | Underside of the hoop, from the gearbox's screws |
| `hoop_top_x` | 64 mm | 50 to 70 | Hoop where it leaves the tube, from the middle |
| `hoop_low_x` | 42 mm | 30 to 50 | Hoop's lower corners, from the middle |
| `hoop_w` | 8 mm | 6 to 10 | Hoop's tube, across |
| `step_x` | 31 mm | 20 to 34 | Half the length of the step |
| `step_deep` | 13 mm | 8 to 16 | Depth of the step |
| `seat_t` | 7.2 mm | 6 to 8 | Plastic under each washer |
| `screw_d` | 4.2 mm | 4 to 4.5 | Holes for the M4 screws |
| `washer_d` | 10.5 mm | 9.5 to 11 | Pockets for the M4 washers and heads |

## Rear upper arm (`parts/arm_rear_upper.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `pin_x` | 77.5 mm |  | Hinge to the hub's pin. Why: 77.5 from hinge to pin, as in the car's own arm, so the wheel stands and moves as today |
| `bed` | -4 mm |  | Underside, from the hinge. Why: the car's own rear top has its slots' floor just below here |
| `top` | 3.2 mm | 3 to 4 | Top between the knuckles, from the hinge |
| `half_w` | 14.8 mm | 14.5 to 14.8 | Outer sides of the knuckles, from the middle. Why: the slots in the gearbox's top reach from 4.5 to 15 |
| `slot_half` | 4.7 mm | 4.7 to 5 | Inner sides of the knuckles, from the middle |
| `fork_half` | 5 mm |  | Half the gap for the hub's lug, as today |
| `hinge_d` | 4.2 mm | 4.1 to 4.5 | Holes at the hinge and at the hub's pin. Why: 4.5 today, on a 4 mm screw |
| `pin_head_d` | 7.6 mm | 7.4 to 8 | Pocket for the M4 cap head, which is 7 across and 4 high. Why: head and nut are sunk, so an M4 x 25 is enough and nothing stands out towards the rim, which passes close by |
| `pin_head_deep` | 4 mm |  | Its depth |
| `pin_nut_w` | 7.1 mm | 7.05 to 7.3 | Pocket for the M4 lock nut, across the flats |
| `pin_nut_deep` | 6 mm |  | Its depth |

## Screw knob (`parts/screw_knob.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `across` | 19 mm | 16 to 20 | Width across the flats. Why: the two screws are 40 apart and a rib of the shovel passes 33 out, so it can't be wider |
| `tall` | 8 mm | 7 to 10 | Height |
| `head_d` | 6.6 mm | 6.4 to 6.9 | Pocket for the screw's head, tight on it |
| `head_deep` | 3.7 mm | 3.5 to 3.9 | Depth of the pocket |
| `key_d` | 4.4 mm | 4 to 5 | Hole for a 3 mm hex key |

## Servo link (`parts/servo_link.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `span` | 58.3 mm | 55 to 62 | Between the two balls |
| `thick` | 5 mm | 4.6 to 6 | Thickness of the upright eye |
| `waist` | 5.2 mm | 4.8 to 5.6 | Width of the strip at its weak spot. Why: this link is meant to give first when a front wheel hits a curb, before the servo's gears |
| `waist_r` | 6 mm | 5 to 8 | Rounding on both sides of the weak spot. Why: in a sharp corner a crack starts much sooner, and at a force that varies from print to print |
| `waist_y` | 12 mm |  | Weak spot, from the middle toward the servo's eye. Why: between the eyes, both halves stay on their screws and nothing falls into the steering |

## Servo spacer (`parts/servo_spacer_1.step`, `parts/servo_spacer_2.step`, `parts/servo_spacer_3.step`, `parts/servo_spacer_5.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `thick` | 1 mm | 1 to 5 | Thickness: 1, 2, 3 or 5, as in the file's name |
| `wide` | 7.2 mm |  | Width. Why: 0.4 narrower than the posts on the servo's side, so it stays clear of the case |
| `high` | 9.4 mm |  | Height |
| `hole` | 4.4 mm |  | Hole for the ear's M4 screw |

## Servo-side guard (`parts/servo_guard.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `guard_h` | 40 mm | 30 to 45 | Height, as the old rail |
| `edge_x` | 72 mm |  | Edge screws, from the car's middle |
| `floor_x` | 55 mm |  | Floor screws, from the car's middle |
| `horn_out` | 68.5 mm | 66 to 73 | Outer end of the servo's horn, from the car's middle |
| `horn_gap` | 6.9 mm | 5 to 9 | Room beside the horn |
| `wall` | 8.2 mm | 3 to 9 | Wall thickness. Why: one flat outer face prints on the bed, so the layers run along the wall and a knock can't peel them apart |
| `foot_t` | 10 mm | 7 to 11 | Thickness of the foot |
| `pad_t` | 15 mm | 10 to 17 | Height of the pads around the screws |
| `rib_t` | 6 mm | 3 to 7 | Thickness of the ribs |
| `nut_flats` | 5.7 mm | 5.6 to 6 | Nut pocket, across its flats. Why: at 5.9 the nuts fell out, or moved when a screw was started |
| `nut_grip` | 0.2 mm | 0.1 to 0.3 | How far each small rib in a nut pocket reaches in, to hold the nut |
| `nut_deep` | 4.1 mm | 4 to 5 | Depth of a nut pocket |
| `bolt_hole` | 3.4 mm | 3.2 to 3.6 | Hole for an M3 screw |
| `chassis_t` | 10 mm |  | Thickness of the chassis plates |
| `edge_t` | 7 mm |  | Plate above the heads of the edge screws |
| `screw_l` | 25 mm | 20 to 30 | Screw length |
| `push_y` | -58.5 mm |  | Motor adjuster, from the old rail's middle |
| `adjust_l` | 25 mm | 25 to 30 | Length of the adjuster screw |
| `push_z` | 7 mm | 6 to 9 | Height of the motor adjuster |
| `cover` | 9.6 mm | 0 to 9.8 | How far the wall reaches down over the frame's edge |
| `pad_x` | 68 mm | 62.5 to 68.2 | Inner side of the front pad, from the car's middle. Why: the head of the servo's front mounting screw hit this pad's inner side on the first print, by several mm |
| `cheek_x` | 73 mm | 71.5 to 75 | Inner face of the thicker parts, from the car's middle. Why: it stays 4 clear of the arm and its link, which reach 68.5 from the middle, and leaves both nut pockets open |
| `beam_x` | 72.4 mm | 71.5 to 75 | Inner face of the beam, from the car's middle. Why: it doubles the wall where a knock bends it hardest, but stays under the bolt in the arm, which never comes… |
| `beam_h` | 17 mm | 8 to 18 | Height of the beam |
| `lip_t` | 2.4 mm | 2 to 4 | Thickness of the lip under the frame |
| `lip_x` | 69 mm | 66 to 73 | Inner edge of the lip, from the car's middle |

## Shock mount (`parts/shock_mount.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `hole_z` | 20 mm |  | Shock screws, above the underside. Why: the car's own mount has its shock screws here, 30 above the gearbox |
| `hole_x` | 30 mm |  | Shock screws, from the middle. Why: the owner wants the shocks to fit exactly as on the car's own mount, so these are its sizes |
| `front_y` | 5.5 mm |  | Front face, from the gearbox screws. Why: the shock's eye sits against this face, in the same plane as on the car's own mount |
| `pad` | 5 mm | 4.5 to 5 | Plastic around a shock screw. Why: the shock's top cap turns close under here, and the car's own mount has just this much below its screws |
| `deep` | 15 mm | 14 to 16 | Depth of the body |
| `end_deep` | 14 mm | 13 to 15 | Depth of the ends |
| `screw_x` | 15 mm |  | Gearbox screws, from the middle |
| `screw_d` | 4.4 mm | 4.3 to 4.6 | Holes for the M4 gearbox screws |
| `head_d` | 7.6 mm | 7.4 to 8 | Shafts for the heads and the key |
| `seat_z` | 16 mm | 15 to 16 | Plastic under a gearbox screw's head |
| `bolt_d` | 3.2 mm | 3.1 to 3.5 | Holes for the shocks' M3 screws. Why: the same hole, nut pocket and grip as in the steering posts, which hold their ball joints with the same M3… |
| `nut_w` | 5.7 mm | 5.6 to 5.9 | Pocket for an M3 lock nut, across the flats |
| `nut_floor` | 9.9 mm | 9 to 11 | From the shock's eye to the nut's seat. Why: 9.9 of plastic, as in the posts, so the same M3 x 25 reaches right through the nut |
| `room_d` | 25.2 mm | 25 to 26 | Room kept free round a shock. Why: no plastic may stand within half of this round a shock's axis where the car's own mount has none |
| `weak_deep` | 5 mm | 4 to 5.5 | Depth of the groove across each end, the weak spot. Why: the mount is meant to give first in a hard landing |
| `weak_x` | 22.3 mm |  | Grooves, from the middle |
| `weak_r` | 2.5 mm |  | Rounding of the grooves' floor. Why: in a sharp corner a crack starts much sooner, and at a force that varies from print to print |
| `foot` | 0 mm | 0 to 15 | Riser built in, below the underside |

## Shock mount riser (`parts/shock_mount_riser_5.step`, `parts/shock_mount_riser_10.step`, `parts/shock_mount_riser_12_5.step`, `parts/shock_mount_riser_15.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `thick` | 10 mm | 5 to 15 | Thickness, in steps of 5. Why: 5 more or less moves the shock's top by 5, which is one step of shock length, or about 11 of ride height |
| `front_y` | 5.5 mm | 5 to 5.5 | Front face, from the gearbox screws, level with the mount's |
| `rear_y` | 7.5 mm | 7 to 8 | Rear face, from the gearbox screws, level with the mount's |
| `screw_x` | 15 mm |  | Gearbox screws, from the middle |
| `screw_d` | 4.4 mm | 4.2 to 4.6 | Holes for the M4 screws |

## Shock mount, one piece (`parts/shock_mount_one_piece.step`)

The shock mount with its named size `foot` at 10 mm, and an opening below. Its other sizes are the shock mount's.

| Name | Value | Range | Note |
|---|---|---|---|
| `arch_h` | 9 mm | 6 to 11 | Height of the opening below |
| `arch_w` | 14 mm | 10 to 16 | Width of the opening at the gearbox |

## Snow shovel, V version (`parts/snow_shovel_v.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `screw_x` | 20 mm |  | Screws, from the middle, as on the bumper |
| `screw_d` | 4.2 mm | 4 to 4.5 | Holes for the M4 screws |
| `keeper_d` | 3 mm | 2.6 to 3.8 | Narrow ring in each screw hole. Why: 3.0, down from 3.4 |

## Steering bar (`parts/steer_bar.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `span` | 80 mm |  | Between its holes, as the two pins |
| `wide` | 8 mm | 7 to 9 | Width |
| `thick` | 5.6 mm | 4 to 6 | Thickness |
| `bolt_d` | 3.1 mm | 3 to 3.4 | Holes for the M3 screws. Rough: it turns on the screws' threads |

## Steering base (`parts/steering_base.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `pin_x` | 40 mm |  | Pins, from the middle |
| `pin_d` | 10 mm | 9.9 to 10.1 | Pins, for the 10 x 20 x 6 bearings. Why: the bearings run on these pins today, so their size stays |
| `pin_top` | 35.1 mm |  | Top of the pins, where the cover plate lies |
| `seat_z` | 29 mm |  | Where the bearings lie |
| `relief` | 0.4 mm | 0.3 to 0.6 | The rest of the top, below that seat. Why: today the whole top is level with the bearings' seat, so the turning posts rub on it |
| `beam_z` | 10.4 mm | 8 to 10.5 | Height of the beam in its middle. Why: the center shaft's sleeve turns above the middle |
| `bolt_d` | 3.3 mm | 3.2 to 3.5 | Holes through the pins. Why: today's two screws cut their thread in the pins, and pull straight at the layers |
| `nut_w` | 5.7 mm | 5.6 to 5.9 | Slots for the M3 lock nuts, pushed in from the outer sides |
| `nut_top` | 18.55 mm |  | The nuts' upper side, above the floor |
| `m4_x` | 37 mm |  | The floor's two M4 screws, from the middle. Why: the servo's jerks worked screws loose in plain plastic |
| `m4_insert_d` | 5.6 mm | 5.5 to 5.7 | Pockets for Ruthex M4 x 8.1 heat inserts |
| `m4_deep` | 9.6 mm | 9.1 to 10 | Their depth |
| `m3_x` | 45 mm |  | The floor's two M3 screws, from the middle |
| `m3_insert_d` | 4 mm | 3.9 to 4.2 | Pockets for Ruthex M3 x 5.7 heat inserts |
| `m3_deep` | 7.2 mm | 6.7 to 8 | Their depth |
| `screw_y` | 0.2 mm |  | All four, ahead of the pins |

## Steering cover plate (`parts/steering_cover_plate.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `pin_x` | 40 mm |  | Pins, from the middle |
| `thick` | 4 mm |  | Thickness, as today |
| `end_r` | 8 mm | 7 to 8 | Round ends, over the bearings |
| `waist` | 5.6 mm | 5 to 8 | Half the width in the middle |
| `hole_d` | 3.2 mm | 3.1 to 3.4 | Holes for the M3 x 25 screws. Why: tight on the M3 screws, so the plate holds the two pins at their distance |

## Steering post, left (`parts/steer_post_left.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `plate_t` | 6 mm |  | Thickness, as the old post |
| `bore` | 20 mm | 19 to 22 | Seat for the bearing. Rough: the same bore as the old post, so the bearing fits as it does now |
| `arm` | 28 mm | 24 to 30 | Link's hole, from the pivot |
| `lean` | 11.5 deg | 8 to 20 | How far the arm points outward. Why: 15 suited links that lay level |
| `bar_r` | 14.5 mm |  | Hole for the bar between the posts, from the pivot. Why: at 14, the bar touched the plate on top at full lock |
| `bolt_d` | 3.2 mm | 3.1 to 3.5 | Holes for the ball joints' M3 screws |
| `boss_h` | 6.5 mm | 2 to 9 | How much thicker the front arm is underneath. Why: at 2.5, the links ran down to the wheels at 25 degrees |
| `pin_lean` | 10 deg | 0 to 15 | How far the wheel link's screw leans outward |
| `ball_z` | -10 mm |  | The wheel link's ball, below the plate |
| `nut_floor` | 14.4 mm |  | From the ball to the nut's seat |
| `insert_d` | 4 mm | 3.9 to 4.2 | Hole for the bar screw's M3 heat insert |

## Steering post, right (`parts/steer_post_right.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `plate_t` | 6 mm |  | Thickness, as the old post |
| `bore` | 20 mm | 19 to 22 | Seat for the bearing. Rough: the same bore as the old post, so the bearing fits as it does now |
| `arm` | 28 mm | 24 to 30 | Link's hole, from the pivot |
| `lean` | 11.5 deg | 8 to 20 | How far the arm points outward. Why: 15 suited links that lay level |
| `bar_r` | 14.5 mm |  | Hole for the bar between the posts, from the pivot. Why: at 14, the bar touched the plate on top at full lock |
| `bolt_d` | 3.2 mm | 3.1 to 3.5 | Holes for the ball joints' M3 screws |
| `boss_h` | 6.5 mm | 2 to 9 | How much thicker the front arm is underneath. Why: at 2.5, the links ran down to the wheels at 25 degrees |
| `servo_r` | 21 mm | 19 to 24 | Servo link's hole, from the pivot. Why: further out, the link's play turns the wheels less |
| `sweep` | 25 deg | 15 to 45 | How far that arm points to the rear. Why: at 41, this arm came nearly in line with the servo's link at full left lock, so a straight push hardly turned… |
| `pin_lean` | 10 deg | 0 to 15 | How far the wheel link's screw leans outward |
| `ball_z` | -10 mm |  | The wheel link's ball, below the plate |
| `nut_floor` | 14.4 mm |  | From the ball to the nut's seat |
| `insert_d` | 4 mm | 3.9 to 4.2 | Hole for the bar screw's M3 heat insert |

## Tall ball spacer (`parts/steer_spacer_tall.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `high` | 2 mm | 1.5 to 3 | Height |

## Tub (`parts/base.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `side_room` | 0.3 mm | 0.2 to 1 | Gap beside the board, as its size is unmeasured |
| `shrink` | 0.003 | 0 to 0.01 | PETG shrinkage allowed for |
| `hole_extra` | 0.2 mm | 0 to 0.6 | Extra for holes that print small |
| `wall` | 1.6 mm | 1.2 to 3 | Wall thickness |
| `rim_wall` | 2 mm | 1.8 to 3 | Wall thickness inside the lid. Why: the first box had a 1.2 rim here, and it snapped off between its layers when the lid was forced |
| `rim_end` | 2.4 mm | 2 to 3 | The same at the two ends |
| `end_extra` | 1.8 mm | 0.8 to 3 | Extra thickness of the end walls. Why: the lid's screws pull on the end walls, and the wire exit weakens one, so they're thicker below the lid |
| `floor_t` | 2.4 mm | 1.6 to 4 | Floor thickness |
| `wire_room` | 13 mm | 10 to 18 | Room under the jumper plugs. Why: the owner asked for enough room for wires on many pins: a bend of about 5 inside plus several layers of wire |
| `rim_below` | 2.5 mm | 1 to 6 | Rim height below the board |
| `overlap` | 4.2 mm | 3 to 6 | Height of the wall inside the lid |
| `bay` | 17.2 mm | 14 to 30 | Length of the antenna bay |
| `tab_solid` | 4 mm | 2 to 6 | Plastic under the screw heads. Why: 4 of plastic stays under the screw head, for hard landings |
| `screw_d` | 4.4 mm | 2 to 5 | Mounting screw clearance, for M4 |
| `head_d` | 8.4 mm | 3.5 to 9 | Screw head pocket diameter. Rough: a standard round (pan) M4 head is 8 across and 3.1 tall; the owner's own screws weren't measured |
| `head_deep` | 3.4 mm | 1 to 4.5 | Screw head pocket depth |
| `tab_edge` | 2.3 mm | 1.6 to 5 | Plastic beside the screw heads |
| `wire_slot_w` | 15.6 mm | 8 to 16 | Width of the wire exit. Why: the owner asked for the exit to be 30% bigger, so it grew that much both ways |
| `wire_slot_h` | 7.3 mm | 4 to 7.5 | Height of the wire exit |
| `wire_x` | -3.1 mm | -6 to 0 | Wire exit, from the middle. Why: off to one side, so the wires don't cross the mounting screw and the wall stays whole where that screw pulls… |
| `lid_insert` | 4 mm | 3.9 to 4.2 | Hole for the lid's M3 inserts |
| `lid_insert_l` | 5.7 mm | 3 to 6 | Length of the lid's M3 inserts |
| `hook_room` | 9 mm | 5 to 12 | Room for cables in the side hook, across |
| `hook_h` | 16 mm | 12 to 20 | Height of the side hook |
| `hook_l` | 16 mm | 8 to 30 | Length of the side hook |

## Wall bracket (`parts/wall_bracket.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `wall_z` | -100 mm | -110 to -98 | Wall, from the socket's screws. Why: with its suspension hanging, the tires' feet are 96 below the socket's screws |
| `bar_t` | 9 mm | 7 to 10 | Thickness of the bar on the wall |
| `bar_x` | 58 mm | 55 to 60 | Half the length of the bar |
| `screw_x` | 50 mm | 48 to 51 | Wall screws, from the middle |
| `screw_y` | 9 mm |  | Wall screws, above the gearbox's face |
| `screw_d` | 5.4 mm | 4.8 to 5.6 | Holes for the wall screws |
| `csk_d` | 10.6 mm | 9 to 11 | Countersinks for their heads |
| `high` | 28 mm | 20 to 32 | Upper side |
| `low` | -2 mm |  | Lower side in front, clear of the front lower arms while the car is lifted |
| `foot_y` | -34 mm | -50 to -20 | Lower end of the two feet on the wall |
| `foot_z` | 58 mm | 40 to 60 | How far the feet run forward under the legs |
| `ledge_x` | 28.6 mm | 28.5 to 29 | Inner edge of the two ledges, from the middle. Why: the car's floor reaches 28 to each side |
| `leg_t` | 6 mm | 5 to 8 | Thickness of the two legs |
| `cross_z` | -33 mm | -40 to -30 | Front of the crossbar, under the car's floor |
| `cross_t` | 9 mm | 7 to 12 | Thickness of the crossbar |
| `step` | 9.5 mm | 8 to 12 | Height of the steps at the ledges' front ends. Why: a knock from below or a bump has to lift the whole car this far before it can come off |
| `tip_t` | 5 mm | 4 to 6 | Thickness of those steps |
| `room` | 1.2 mm | 0.8 to 2 | Play of the socket between the steps and the stops behind it |

## Wheel link (`parts/wheel_link.step`)

| Name | Value | Range | Note |
|---|---|---|---|
| `span` | 58.3 mm | 55 to 62 | Between the two balls |
| `thick` | 5 mm | 4.6 to 6 | Thickness of the eyes. Why: 6 thick, as the car's own, the eye met the spacers at 16 degrees of tilt |
