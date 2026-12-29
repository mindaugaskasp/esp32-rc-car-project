# Every word of the guide's chapters: what each chapter needs and, for each step, its title, its lines and its warning.
# chapters.py draws the same chapters, step for step; build.py joins the two and stops if their steps do not match.
from collections import namedtuple

# lines: one line of the page for each action, parted by \n. warning: None where a step has none
Step = namedtuple('Step', 'title lines warning', defaults=(None,))
# plate, inserts, screws, nuts and extra are shown as written; 'None' is the page's word for nothing needed.
# optional: the note that opens a chapter the car also runs without, as HTML
Chapter = namedtuple('Chapter', 'plate inserts screws nuts steps extra optional', defaults=('', ''))

START = (
    'Bare car',
    'Unplug the battery.\n'
    'Take off the car’s top brace, both side rails, the battery divider, and the motor’s face plate with its hoop.\n'
    'Left and right are as seen from behind the car. The motor is at the rear.')

FINISHED_TITLE = 'The finished car'
CAR_KG_WITHOUT_BUMPER = 3.2     # as the user weighed it. The build adds the front bumper's plate

# estimated top speed for each pinion on the 64T spur gear. Estimates, not measurements
TOP_SPEED_TITLE = 'Estimated top speed'
TOP_SPEED_HEAD = ('Pinion (64T spur)', 'Pack at 7.4 V', 'Fully charged, 8.4 V', 'Current at top speed')
TOP_SPEED = [
    ('16T', 'about 55 km/h', 'about 62 km/h', 'about 20 A'),
    ('21T', 'about 67 km/h', 'about 75 km/h', 'about 33 A'),
    ('24T', 'about 73 km/h', 'about 81 km/h', '42 to 51 A'),
]
TOP_SPEED_NOTES = (
    'Estimates for a 2S LiPo, the 3900 KV motor, 130 mm wheels and the gearboxes’ 38:13 ratio, good to about ±10 km/h. '
    'Air drag sets the top speed; the car’s weight mostly affects acceleration.',
    'The firmware’s drive modes cap the throttle in every mode but Full Power.',
)

CHAPTERS = {
    'brace': Chapter(
        plate='2',
        inserts='4 × M4 insert',
        screws='8 × M3×16',
        nuts='None',
        steps=[
            Step(
                'Melt in four M4 inserts',
                'One M4 insert goes into each of the four holes in the long bar, from the top, the side with the screw pockets.\n'
                'Press each one in until it is level with the surface.',
                warning='The eight holes at the ends stay empty.'),
            Step(
                'Bolt the brace on',
                'Lay the brace on both gearboxes, flat side down.\n'
                'Three inserts sit together and one sits alone: the end with the lone insert goes over the steering.\n'
                'Screw it down with eight M3×16, four at each end.',
                warning='Never use longer screws here. The gearbox holes are 8 mm deep.'),
        ]),
    'rail': Chapter(
        plate='4',
        inserts='6 × M3 insert',
        screws='4 × M3×12, 4 × M3×16, 1 × M3×20',
        nuts='1 × M3 lock nut',
        steps=[
            Step(
                'Melt four M3 inserts into the underside',
                'They go into the four 4 mm holes in a row.\n'
                'Press each one in until it is level.',
                warning='The four smaller holes near the edge stay empty.'),
            Step(
                'Melt two M3 inserts into the wall',
                'They go into the two holes on top of the tall wall, from above.'),
            Step(
                'Clamp the narrow post',
                'Push a lock nut into the slot at the back of the narrow post, nylon ring up, until it clicks in.\n'
                'Put an M3×20 in from below and tighten it.',
                warning='Without this screw, the post can split.'),
            Step(
                'Screw the rail to the car',
                'Thread the battery strap through the rail’s two slots.\n'
                'Set the rail on the car’s left side, narrow post at the motor end.\n'
                'From below, put four M3×12 in at the edge of the car’s frame and four M3×16 further in.',
                warning='Don’t swap the two lengths.'),
        ]),
    'cover': Chapter(
        plate='5',
        inserts='None',
        screws='4 × M3×12',
        nuts='None',
        steps=[
            Step(
                'Screw the cover to the rail',
                'Hold the cover against the battery rail, long sloped edge up and round pockets outward.\n'
                'Put in four M3×12 from the outside.\n'
                'They cut into the plastic, so stop when they are snug.'),
        ]),
    'motor': Chapter(
        plate='6',
        inserts='None',
        screws='2 × M3×8, 3 × M3×20, 1 × M3×18',
        nuts='4 × M3 lock nut',
        extra='8 large M3 washers, 2 cable ties',
        steps=[
            Step(
                'Put in the four lock nuts',
                'Nylon ring up on all four.\n'
                'Two go in from the back, below the round wall.\n'
                'One goes in from the inner side.\n'
                'One drops into the square hole from above.\n'
                'Push each one in until it clicks.',
                warning='Small ribs hold the nuts, so they need a firm push.'),
            Step(
                'Screw the motor to the mount',
                'Take the small gear off the motor.\n'
                'Lay the motor in the cradle, shaft through the round wall, wires at the top.\n'
                'Put in two M3×8 from the gear side, one on each side of the shaft.',
                warning='Only M3×8 here. A longer screw can cut into the motor’s coils.'),
            Step(
                'Tie the motor down',
                'Put two cable ties side by side in the groove, around the motor and the mount.\n'
                'Push both to the steering end of the groove.\n'
                'Pull them tight, heads at the top, and trim the ends.'),
            Step(
                'Screw the mount to the car',
                'Slide the mount in from the car’s right side, until the two keys under it drop into the long slots of the car’s frame.\n'
                'From below, put in three M3×20 and one M3×18, each with two large washers.\n'
                'The M3×18 goes under the motor: towards the steering, on the car’s outer side.\n'
                'Push the small gear on, level with the big one, and fasten it.\n'
                'Leave the four screws slightly loose. They are tightened in Servo-side guard, step 4.',
                warning='Under the motor, use only the M3×18 with both washers. A longer screw presses on the motor.'),
        ]),
    'guard': Chapter(
        plate='5',
        inserts='None',
        screws='6 × M3×25',
        nuts='6 × M3 lock nut',
        steps=[
            Step(
                'Put in five lock nuts',
                'Press one into each six-sided pocket on top, nylon ring up.\n'
                'Press until it sits flush.',
                warning='Small ribs hold the nuts, so they need a firm push.'),
            Step(
                'Fit the motor adjuster',
                'Push a lock nut down into the narrow slot near the rear, nylon ring towards the middle of the car.\n'
                'Turn an M3×25 in from the outside with a long 2.5 mm hex key, until its tip just shows through the nut.'),
            Step(
                'Screw the guard to the car',
                'Slide the guard in from the car’s right side, front end under the steering link.\n'
                'Hook its low lip under the edge of the car’s frame.\n'
                'From below, put in five M3×25: three at the edge, two further in.'),
            Step(
                'Set the gap between the gears',
                'Loosen the motor mount’s four screws, under the car, by one turn.\n'
                'Push the motor outward until the mount touches the adjuster’s tip.\n'
                'Hold a strip of thin paper between the two gears.\n'
                'Turn the adjuster in with the long 2.5 mm hex key, 0.5 mm per turn, until the paper just runs between the gears.\n'
                'Tighten the four screws, then pull the paper out.',
                warning='The wheels must spin freely, and nothing may touch the guard at full steering.'),
        ]),
    'box': Chapter(
        plate='7',
        inserts='2 × M3 insert',
        screws='2 × M4×12',
        nuts='None',
        steps=[
            Step(
                'Melt in two M3 inserts',
                'One goes into the round post at each short end, from above.\n'
                'Press each one in until it is level.',
                warning='The board must not be in the box yet.'),
            Step(
                'Screw the box to the brace',
                'Set the box on the brace, over the two inserts nearest the steering, with the longer space inside towards the steering.\n'
                'Put one M4×12 into the round pocket at each end.'),
        ]),
    'lid': Chapter(
        plate='1',
        inserts='None',
        screws='2 × M3×12',
        nuts='1 printed antenna nut',
        steps=[
            Step(
                'Push the antenna jack through the lid',
                'The jack is the threaded socket on the antenna’s lead.\n'
                'Push it up from the inside, until its six-sided base sits in the pocket.'),
            Step(
                'Turn the printed nut on',
                'Turn it onto the jack from the outside, widened side towards the lid.\n'
                'Stop at finger-tight.\n'
                'If it is too tight or too loose, plate 10 has a tighter nut with one dot and a looser one with three dots.'),
            Step(
                'Stick in four foam pads',
                'Use soft foam, 3 mm thick.\n'
                'One pad goes on each of the four stops inside the lid.'),
            Step(
                'Lay the board in the box',
                'Push the wires onto the board’s pins. The repository’s docs/wiring-car.svg shows which goes where.\n'
                'Put a small cable tie through the tunnel at the steering end, and lead the wires out there.\n'
                'Lower the board in, USB ports towards the motor.\n'
                'Click the antenna lead onto the board, then close the tie.'),
            Step(
                'Screw the lid on',
                'Set the lid on, antenna towards the steering.\n'
                'Put one M3×12 down the channel at each end.\n'
                'Turn both in a little at a time, until snug.\n'
                'Screw the antenna onto the jack, finger-tight.',
                warning='If the lid doesn’t sit flat, look for a trapped wire.\nTo open the lid later, unscrew the antenna first if the key won’t turn past it at the front screw.\nUnscrew the antenna, or use a short or folding one, for rough driving.'),
        ]),
    'esc': Chapter(
        plate='3',
        inserts='None',
        screws='2 × M4×12',
        nuts='None',
        extra='2 cable ties',
        steps=[
            Step(
                'Screw the holder to the brace',
                'Lay a cable tie in each of the two grooves underneath.\n'
                'Put two M4×12 through the holder’s floor into the brace’s two free inserts.\n'
                'It fits either way round. As drawn, the big cradle is at the motor end.'),
            Step(
                'Tie the ESC down',
                'The ESC is the motor’s speed controller.\n'
                'Stick 1 mm foam on the floor and the sides, until the ESC sits snug.\n'
                'Set the ESC in.\n'
                'Lay both ties in the notches on top of the walls and close them over the ESC.',
                warning='Keep the ties off the fan and the wires.'),
            Step(
                'Tie down the wires',
                'Join the ESC’s three motor wires to the motor’s three and cover all bare metal.\n'
                'Tie the joints into the big cradle.\n'
                'Tie the other wires to the shelf at the other end.',
                warning='No wire may hang near the gears, shafts or tires.'),
        ]),
    'frame': Chapter(
        plate='4',
        inserts='None',
        screws='2 × M3×12',
        nuts='None',
        steps=[
            Step(
                'Stick the foam on',
                'Stick 1 mm foam on the rail’s floor, wall, lip and end stops, and under the battery frame’s crossbars.'),
            Step(
                'Lock the battery in',
                'Tilt the battery in, leads at the motor end.\n'
                'Slide the battery frame inward, until its two tabs sit under the inner posts.\n'
                'Put one M3×12 into each round pocket.',
                warning='The space without foam is 140 × 49 × 27 mm. Never force a battery in.'),
            Step(
                'Close the strap and tie the leads',
                'Close the strap over the battery frame.\n'
                'Tie the leads to the slot in the narrow post.'),
        ]),
    'steering': Chapter(
        plate='11, 12, 13 and 18',
        inserts='2 × M3 insert',
        screws='5 × M3×16, 4 × M3×25, 1 × M3×20, 2 × M3×12',
        nuts='6 × M3 lock nut',
        extra='the bearings from the car’s posts and hubs, the wheel axles',
        optional=(
            '<p>Optional. The parts are on plates 11, 12, 13 and 18.</p>'
            '<ul>'
            '<li>Plate 11: two posts, the bar and twelve spacers (six are used).</li>'
            '<li>Plate 12: two hubs.</li>'
            '<li>Plate 13: two servo links, one with one ball printed in and one with both (one link is used).</li>'
            '<li>Plate 18: two wheel links with their balls printed in, four tall spacers and four half balls (two are used).</li></ul>'),
        steps=[
            Step(
                'What it looks like',
                'Two posts turn on the steering base, joined by a bar.\n'
                'Two wheel links join the posts to the hubs.\n'
                'One servo link joins the right post to the servo.'),
            Step(
                'Free the balls',
                'An eye is the ring at a link’s end. Five balls are printed inside their eyes: both ends of each wheel link, and the servo link’s flat eye.\n'
                'Push any M3 screw through each ball and rock it until it snaps free and turns.\n'
                'Plate 13 has two servo links. Try the one with both balls printed in first: if the ball in its upright eye snaps free and turns as easily as the others, use that link.\n'
                'If not, use the other link. Its upright eye takes two half balls: hold them with their wide sides together, stand them on edge, push them through the slot down to the middle, and turn the ball flat until its hole lines up with the eye.',
                warning='Three thin tabs hold each printed ball on the side that lay on the build plate. Scrape off what is left of them.'),
            Step(
                'Fit the posts and the bar',
                'Unplug the battery.\n'
                'Melt an M3 insert into the hole beside the bearing seat of each new post, from the side with the nut pocket.\n'
                'On the car, take off the steering’s cover plate, then its links, bar and posts.\n'
                'Press the bearings from the old posts into the new ones.\n'
                'Put the new posts on their pins, nut pockets up. The one with two arms goes on the right.\n'
                'Turn the front arms outward, like a V, until the holes at their tips are 91 mm apart.\n'
                'Lay the bar on, wide ends to the front, and put an M3×12 through each end into the insert.\n'
                'Put the cover plate back, cut corners towards the servo.',
                warning='The bar must swing freely. If it seems too long, turn the arms further outward.'),
            Step(
                'Put the bearings into the hubs',
                'Take off the wheels and the hubs. Take out their bearings and axles.\n'
                'Press the small bearing, 5 × 10 × 4 mm, into each new hub’s deep seat.\n'
                'Press the big bearing, 10 × 15 × 4 mm, all the way in against the step.\n'
                'Push the wheel axle in from the inside.',
                warning='Push only on a bearing’s outer ring.'),
            Step(
                'Mount the hubs on the suspension arms',
                'Hold each hub between its upper and lower arm, link arm to the rear and collar up.\n'
                'Guide the drive shaft’s end into the axle’s cup.\n'
                'Put an M3×16 through the ball in each arm and into the hub, one from above and one from below.\n'
                'They cut into the plastic, so stop when they are snug.',
                warning='Each hub must turn freely from side to side. The screws that held the hubs fit if they are M3 and 16 to 20 mm long.'),
            Step(
                'Join the wheel links to the posts',
                'Hold a wheel link under the post’s front arm, rib up, with a spacer above its ball and a tall spacer below it.\n'
                'The narrow side of every spacer faces the ball.\n'
                'Put a lock nut into the pocket on top of the arm.\n'
                'Put an M3×25 up from below, through the ball, and tighten it.\n'
                'Do the same on the left side.',
                warning='The screw must not rock, and the link must still tilt.'),
            Step(
                'Join the wheel links to the hubs',
                'Put a tall spacer on the collar of the hub’s arm, then the link’s other ball, then a spacer.\n'
                'The narrow sides face the ball again.\n'
                'Put a lock nut into the pocket under the arm.\n'
                'Put an M3×25 down through them and tighten it.\n'
                'Do the same on the left side.\n'
                'Put the wheels back on.',
                warning='The screw must not rock, and the link must still tilt.'),
            Step(
                'Join the servo link',
                'Stand the car so that no wheel touches the table.\n'
                'Take the servo’s arm off, center the servo with the remote, and put the arm back pointing straight up.\n'
                'Hold the servo link with its plain side up, so its upright eye hangs down to the servo’s arm.\n'
                'At the post’s outer arm: put a spacer on, narrow side up, then the flat eye’s ball. Put an M3×20 down through them, with a lock nut under the arm.\n'
                'At the servo: put an M3×16 through the upright eye’s ball, a spacer (narrow side to the ball) and the arm’s hole 24 mm from its shaft, with a lock nut behind the arm. The eye’s slot faces away from the arm.',
                warning='By hand, turn the wheels fully both ways and lift them fully. Nothing may bind.'),
            Step(
                'Set the middle and the travel',
                'Keep all four wheels off the table and open Servo Alignment on the remote.\n'
                'Set the middle until the wheels point straight ahead.\n'
                'Then set left and right in small steps.\n'
                'Stop just before anything touches, or earlier if the servo hums.',
                warning='Look at two places: the posts beside the front gearbox, and the wheel links beside the tires.'),
        ]),
    'gear': Chapter(
        plate='14',
        inserts='None',
        screws='4 × M4×20',
        nuts='None',
        extra='the four slanted screws from the gearbox',
        optional=(
            '<p>Optional. Plate 14 replaces only the top half of the front gearbox. The upper arms swing freely in it, on four short screws.</p>'),
        steps=[
            Step(
                'Swap the top half',
                'Unplug the battery.\n'
                'Undo the brace’s steering end, the shock mount, the upper arms’ long screws and the four slanted screws.\n'
                'Lift the top off. The gears stay in the bottom half.\n'
                'Lay the new top on, half-round opening to the rear.\n'
                'Put the four slanted screws back, until their heads sit inside the collars.',
                warning='The wheels must turn as freely as before.'),
            Step(
                'Screw the upper arms on',
                'Hold each arm in its slots.\n'
                'Put in one M4×20 from the front and one from the rear, until each head touches the gearbox.\n'
                'Put the shock mount and the brace back.',
                warning='Each arm must drop by its own weight.'),
        ]),
    'shocks': Chapter(
        plate='23 and 24',
        inserts='None',
        screws='4 × M4×35, 4 × M3×25',
        nuts='4 × M3 lock nut',
        optional=(
            '<p>Optional. Stronger mounts for the shocks’ upper ends, front and rear. Print one of the two versions.</p>'
            '<ul>'
            '<li>Plate 23: two mounts in one piece, for 100 mm shocks at the car’s usual height.</li>'
            '<li>Plate 24: two mounts on loose risers. The riser sets the height.</li></ul>'
            '<div class="scroll"><table class="speed"><thead><tr>'
            '<th scope="col">Shocks</th><th scope="col">Riser</th><th scope="col">M4 screw</th>'
            '<th scope="col">Ride height</th></tr></thead><tbody>'
            '<tr><td>100 mm</td><td>10 mm, or one piece</td><td>M4×35</td><td>unchanged</td></tr>'
            '<tr><td>100 mm</td><td>12.5 mm, front only</td><td>M4×35</td><td>nose about 5 mm lower</td></tr>'
            '<tr><td>90 mm</td><td>none</td><td>M4×25</td><td>about 2 mm lower</td></tr>'
            '<tr><td>95 mm</td><td>5 mm</td><td>M4×30</td><td>about 1 mm lower</td></tr>'
            '<tr><td>105 mm</td><td>15 mm</td><td>M4×40</td><td>about 1 mm higher</td></tr>'
            '</tbody></table></div>'
            '<p>Shock lengths are from eye to eye, heights are calculated. '
            'The 5 and 15 mm risers are not on a plate: their STEP files are in the project’s cad/parts folder.</p>'
            '<p>These mounts have no camera fingers.</p>'),
        steps=[
            Step(
                'Pick a version and print it',
                'Print plate 23 or plate 24 in PETG as it lies, without supports or brim.\n'
                'Print one mount first and try a shock on it.'),
            Step(
                'Take off the car’s own mounts',
                'Set the car on a block, so the wheels hang.\n'
                'Take off the rear spoiler, if it is on. Its wing covers the rear mount’s screws.\n'
                'Unscrew the shocks’ upper ends, then the two screws in each mount.'),
            Step(
                'Screw the front mount down',
                'Set the riser on the front gearbox and the mount on it, flat faces to the front. The one-piece mount goes straight on.\n'
                'Put two M4×35 down the shafts and tighten them with a 3 mm hex key.',
                warning='Don’t use longer screws. The holes in the gearbox are 10 mm deep, and these reach 9 mm into them.'),
            Step(
                'Hang the front shocks',
                'Press a lock nut into each six-sided pocket behind the mount, nylon ring out.\n'
                'Put an M3×25 through each shock’s eye, from the front, and into the nut.\n'
                'Tighten until the eye sits firm against the mount. The shock must still swing on its ball.'),
            Step(
                'Do the same at the rear',
                'The rear mount faces backward, and its shocks hang behind it.\n'
                'Press each wheel up as far as it goes, and turn the front wheels fully both ways. Nothing may touch.\n'
                'Put the rear spoiler back on.'),
        ]),
    'bumper': Chapter(
        plate='15',
        inserts='None',
        screws='2 × M4×16',
        nuts='2 × metal M4 washer',
        optional=(
            '<p>Optional. Plate 15 fits the two bumper holes in the front gearbox. Its ends reach past the front tires.</p>'),
        steps=[
            Step(
                'Print it in TPU',
                'Rub a thin layer of glue stick on the build plate. TPU can stick to a bare plate so hard that it won’t come off.\n'
                'Print plate 15 in TPU 95A, flat and without supports.\n'
                'It is 308 mm wide and lies corner to corner on the build plate.\n'
                'Feed the TPU from the external spool holder, not from the AMS, Bambu’s filament changer.',
                warning='Don’t use PETG or ABS. They crack in a hit.'),
            Step(
                'Hang the screws in the bumper',
                'Put a metal washer on each M4×16.\n'
                'Lower one into each open cell from above and set its tip in its hole.\n'
                'Push a 3 mm hex key through the small hole in the nose and turn the screw about three turns, until its tip is through the narrow ring.\n'
                'Both screws now hang in the bumper. Their tips must not stick out of its back.',
                warning='Use the washers, and no longer screws. Without washers the heads can pull through, and the holes in the gearbox are 10 mm deep.'),
            Step(
                'Bolt it to the gearbox',
                'Take the old bumper off.\n'
                'Press the new one flat against the gearbox, curved side forward, and keep it pressed on while you start the screws.\n'
                'Tighten each one through the nose until the plastic just gives.\n'
                'Turn the steering fully both ways: each tire should clear the bumper by about 8 mm.\n'
                'To take the bumper off, undo the screws until it comes away. They stay in it.'),
        ]),
    'shovel': Chapter(
        plate='19',
        inserts='None',
        screws='2 × M4×16',
        nuts='2 × metal M4 washer',
        optional=(
            '<p>Optional. Plate 19 goes on in place of the front bumper, in the same two holes. It parts snow to both sides.</p>'
            '<ul>'
            '<li>Only one of bumper, V snow shovel and snow plow is on the car at a time. Each keeps its own two screws.</li></ul>'),
        steps=[
            Step(
                'Print it in TPU',
                'Rub a thin layer of glue stick on the build plate, so the TPU comes off again.\n'
                'Print plate 19 in TPU 95A, upside down on its flat top edge, without supports or brim.\n'
                'It lies from corner to corner of the build plate, with the two knobs beside it.\n'
                'Feed the TPU from the external spool holder, not from the AMS.',
                warning='The outer third of each side is a thin wall, 100 mm tall. It can sway near the top of the print.'),
            Step(
                'Hang the screws in the shovel',
                'Push a knob onto the head of each M4×16, as far as it goes.\n'
                'Put a metal washer on each screw.\n'
                'Turn each one by its knob into its hole in the back wall, from the blade’s side, about three turns, until its tip is through the narrow ring.\n'
                'Both screws now hang in the shovel.',
                warning='Don’t use longer screws. The holes in the gearbox are 10 mm deep.'),
            Step(
                'Bolt it on in place of the bumper',
                'Take the bumper off.\n'
                'Press the shovel flat against the gearbox, the blade’s hollow side forward.\n'
                'Reach in from above, behind the blade, and turn both knobs finger-tight.\n'
                'If a knob slips on its screw, put a 3 mm hex key through its hole.\n'
                'To take the shovel off, undo the knobs until it comes away. The screws stay in it.',
                warning='Push snow slowly. A fast hit can pull the screws out of the gearbox.'),
        ]),
    'plow': Chapter(
        plate='20, 21 and 22',
        inserts='2 × M3 insert',
        screws='2 × M4×16, 7 × M3×20, 2 × M3×12',
        nuts='7 × M3 lock nut, 2 × metal M4 washer',
        optional=(
            '<p>Optional. Plates 20, 21 and 22 make a snow plow that goes on in place of the front bumper, in the same two holes. Its blade rests on the road on a soft strip, rises and falls with the car’s nose, and faces straight or 25° to either side. A screw sets how high its edge rides.</p>'
            '<ul>'
            '<li>Only one of bumper, V snow shovel and snow plow is on the car at a time. Each keeps its own two screws.</li></ul>'),
        steps=[
            Step(
                'Print the parts',
                'Print plates 20 and 21 in PETG and plate 22 in TPU 95A, all without supports or brim.\n'
                'Plate 21: the two blade halves stand on end, 172 mm tall. Clean the build plate first.\n'
                'Plate 22: rub a thin layer of glue stick on the build plate first, and feed the TPU from the external spool holder, not from the AMS.'),
            Step(
                'Melt two inserts into the swivel',
                'Turn the swivel over, ears up.\n'
                'Press an M3 insert into each of the two pockets between the ears, until it is level with the plastic.\n'
                'Check from the plain side that the small hole above each one is clear.'),
            Step(
                'Slide in the edge strips',
                'Each strip has one bump, near one end.\n'
                'Push the other end into the slot under a blade half, thick side in the wide part of the slot.\n'
                'It slides freely. Push on until the bump snaps into the hole.\n'
                'A worn strip pulls out the same way.'),
            Step(
                'Screw the blade to the push frame',
                'Push both halves onto the push frame’s long front bar, with the bar between the two fins on the blade’s back. The halves meet in the middle.\n'
                'Two holes of each half line up with the bar. Under each is a six-sided pocket: press an M3 lock nut into it, nylon ring down, and hold it there with a finger.\n'
                'Put an M3×20 down through the fins and the bar into each nut, and tighten with a 2.5 mm hex key.'),
            Step(
                'Hinge the push frame to the swivel',
                'Set the swivel onto the push frame, plain face up, its two ears between the frame’s two lugs and its tab pointing at the blade.\n'
                'Put an M3×20 through each lug and ear from outside, each with a lock nut on the inner side of its ear.\n'
                'Tighten until the play is gone, then back off a quarter turn.',
                warning='The push frame must swing freely on the swivel.'),
            Step(
                'Fit the height screw',
                'Slide an M3 lock nut into the slot of the small block on the push frame, under the swivel’s tab, from the blade’s side.\n'
                'Put an M3×20 down through the tab’s slot and the block into the nut.\n'
                'Turn it in until its head stands about 3 mm above the tab.'),
            Step(
                'Bolt the mount to the car',
                'Take the bumper off.\n'
                'Put a metal washer on each M4×16. Turn each into its hole in the mount from the front, about three turns, until its tip is through the narrow ring. Both screws now hang in the mount.\n'
                'Press the mount flat against the gearbox, shelf low and pointing forward, and keep it pressed on while you start both screws.\n'
                'Tighten each one with a 3 mm hex key until its washer sits flat and the mount no longer moves. Don’t force them.',
                warning='Don’t use longer screws. The holes in the gearbox are 10 mm deep.'),
            Step(
                'Hang the blade under the mount',
                'Stand the blade in front of the car, with the swivel under the mount’s shelf.\n'
                'Swing it until both inserts show through the middle two of the shelf’s four holes. The blade then faces straight ahead.\n'
                'Put an M3×12 down through each and tighten with a 2.5 mm hex key, until the swivel lies flat against the shelf.',
                warning='No longer than 12 mm, or the screws push against the push frame.'),
            Step(
                'Set its facing and its height',
                'Facing: take both M3×12 out, swing the blade, and put them back in two neighboring holes. The two on the car’s left: the snow goes to the right, as drawn. The two on the car’s right: it goes to the left. The middle two: straight ahead.\n'
                'Height: on level ground, turn the screw in the swivel’s tab from above with a 2.5 mm hex key, until its head just touches the tab. The edge then rests on the ground.\n'
                'On rough ground, turn it further in. Each turn lifts the edge about 5 mm. Stop at 4 turns, about 20 mm.\n'
                'Never turn it out more than 5 turns from touching, or its tip leaves the nut’s nylon ring.\n'
                'It suits a few centimeters of fresh snow, at walking pace. Wet or packed snow will spin the wheels.',
                warning='Stop before a curb. Nothing lifts the blade over it.'),
        ]),
    'spoiler': Chapter(
        plate='16',
        inserts='None',
        screws='2 × M4×16',
        nuts='2 × metal M4 washer',
        optional=(
            '<p>Optional. Plate 16 fits the two holes in the rear face of the rear gearbox.</p>'
            '<ul>'
            '<li>Fit it after everything else at the rear. The wing covers the rear shock mount’s two screws.</li>'
            '<li>The notches under the wing let a 2.5 mm hex key reach the rear shocks’ upper screws, at the usual shock height.</li></ul>'),
        steps=[
            Step(
                'Print it',
                'Print plate 16 in PETG as it lies, upside down on the wing’s top.\n'
                'It needs no supports and no brim.'),
            Step(
                'Screw it to the rear gearbox',
                'Hold the post flat on the rear face of the rear gearbox, wing up.\n'
                'Put a metal washer on each M4×16.\n'
                'Screw them into the two holes from behind, with a 3 mm hex key.\n'
                'Tighten until each washer sits flat and the post no longer moves. Don’t force them.',
                warning='Don’t use longer screws. The holes in the gearbox are 10 mm deep.'),
        ]),
    'phone': Chapter(
        plate='9 and 17',
        inserts='1 × M3 insert',
        screws='4 × M3×25, 2 × M3×12, 1 × M3×16, 4 × M3×16 from the brace',
        nuts='7 × M3 lock nut',
        optional=(
            '<p>Optional, for filming.</p>'
            '<ul>'
            '<li>Plate 17: the rail, the base and the knob.</li>'
            '<li>Plate 9: the holder and the jaw.</li></ul>'),
        steps=[
            Step(
                'Melt in one M3 insert',
                'It goes into the single hole near the rail’s open end, from above.\n'
                'Press it in until it is level with the rail’s floor.'),
            Step(
                'Screw the rail to the brace',
                'Take out the four M3×16 at the brace’s motor end. Keep them for step 6.\n'
                'Set the rail on the brace, its closed end to the car’s left and its higher wall to the front.\n'
                'Put in four M3×25.',
                warning='Never use longer screws here. The gearbox holes are 8 mm deep.'),
            Step(
                'Slide the base into the rail',
                'Hold the base with its ears up and the hole in its foot to the car’s right.\n'
                'Slide its foot into the rail from the car’s right, until it touches the closed end.'),
            Step(
                'Lock the base with the hand screw',
                'Push an M3×16 through the knob from its flat side.\n'
                'Turn a lock nut onto it, down into the knob’s pocket, and tighten it.\n'
                'Turn the hand screw through the foot into the insert, until the base sits firm.',
                warning='To take the stand off later, turn the hand screw out and slide the base out to the car’s right.'),
            Step(
                'Screw the jaw on loosely',
                'Press two lock nuts firmly into the pockets on the holder’s phone side, nylon rings facing you.\n'
                'From the other side, put two M3×12 through the jaw’s long slots into the nuts. Leave them loose.'),
            Step(
                'Hang the holder between the ears',
                'On each side, put one of the kept M3×16 through the round hole and one through the curved slot, each with a lock nut on the inside.\n'
                'Tighten the round-hole screws until the holder still tilts. Leave the slot screws loose.'),
            Step(
                'Clamp the phone and set its tilt',
                'Stick 1 mm foam where the phone rests.\n'
                'Lay the phone in sideways, back against the holder and cameras forward.\n'
                'Push the jaw down and tighten its two screws.\n'
                'Set the tilt, then tighten the screws in the curved slots.\n'
                'It fits phones 66 to 86 mm wide and up to 13 mm thick.',
                warning='Strap the phone to the brace as well. Take the stand off for normal driving.'),
        ]),
}
