# Every word of the guide's chapters: what each chapter needs and, for each step, its title, its lines and its warning.
# chapters.py draws the same chapters, step for step; car_guide.py joins the two and stops if their steps do not match.
from collections import namedtuple

# lines: one line of the page for each action, parted by \n. warning: None where a step has none.
# more: what stands under the lines, as HTML
Step = namedtuple('Step', 'title lines warning more', defaults=(None, ''))
# plate, inserts, screws, nuts and extra are shown as written; 'None' is the page's word for nothing needed.
# plate is '' where a chapter prints nothing. optional: the note that opens a chapter the car also runs without, as HTML.
# note: the same for a chapter that the car needs
Chapter = namedtuple('Chapter', 'plate inserts screws nuts steps extra optional note', defaults=('', '', ''))

ORIGINAL_CAR_URL = 'https://github.com/HydranceAK/Upgraded-100km-h-3d-Printed-RC-Car'
WIRING_LINK = '<p>Pins and wires: <a href="#wiring-car">Wiring</a>.</p>'
FIRMWARE_LINK = '<p>How to load it: <a href="https://github.com/mindaugaskasp/esp32-rc-car-project#firmware">Firmware</a>.</p>'

# plate 2's servo posts stand 45 mm from the car's middle, and the servo's arm has to stand 64 mm from it
EAR_TO_ARM_WITHOUT_SPACERS_MM = 64 - 45
SERVO_SPACERS_MM = [(), (1,), (2,), (3,), (3, 1), (5,), (5, 1), (5, 2), (5, 3), (5, 3, 1), (5, 3, 2)]
SERVO_SPACER_TABLE = (
    '<div class="scroll"><table class="speed"><thead><tr>'
    '<th scope="col">From ear to arm</th><th scope="col">Behind each ear, with plate 2</th></tr></thead><tbody>'
    + ''.join('<tr><td>%d mm</td><td>%s</td></tr>' % (EAR_TO_ARM_WITHOUT_SPACERS_MM - sum(spacers),
                                                      ' + '.join(map(str, spacers)) + ' mm' if spacers else 'none')
              for spacers in SERVO_SPACERS_MM)
    + '</tbody></table></div>')

SERVO_ALIGNMENT_KEYS = (
    '<div class="scroll"><table class="speed"><thead><tr><th scope="col">On the remote</th><th scope="col">What it does</th></tr></thead><tbody>'
    '<tr><td>Click the right stick</td><td>opens the menu, goes to the next page</td></tr>'
    '<tr><td>Left stick up or down</td><td>moves in the menu, changes a value</td></tr>'
    '<tr><td>Right stick to the right</td><td>opens a menu line</td></tr>'
    '<tr><td>Hold the right stick pressed</td><td>leaves without saving</td></tr></tbody></table></div>')

START = (
    'Build the whole car',
    'You also need the remote: it centers the servo and drives the car.\n'
    'Left and right are as seen from behind the car. The motor is at the rear.\n'
    'Leave the battery unplugged until a step asks for it.\n'
    'This car improves on the original work of Hydrance Robotics: the Upgraded 100 km/h 3D Printed RC Car by HydranceAK.')

FINISHED_NAME = 'Finished car'
FINISHED_TIPS = '\n'.join([
    'Click a name to go to that part.',
    'Steer, press the suspension or spin the wheels with the controls below, or pull a wheel.',
    'See through shows the shafts and gears.',
    'Choose a crash to see which parts give first: red, then orange, then yellow.',
])
FINISHED_TITLE = 'The finished car'
CAR_KG_WITHOUT_BUMPER = 3.2     # as the user weighed it, with lighter prints. weights.py adds what changed since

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
    'On 3S, 16T gives about 80 km/h, or 90 km/h fully charged, at 40 to 50 A. From 21T on, the current passes the ESC’s 60 A.',
    'The firmware’s drive modes cap the throttle in every mode but Full Power.',
)

WEIGHT_MAP_TITLE = 'Where the weight sits'
WEIGHT_MAP_LINES = (
    'Front {front}, rear {rear}. Left {left}, right {right}. The cross marks the balance point, about {height} mm above the ground.',
    'A bigger circle is heavier. The figure on each wheel is the weight it carries.',
    'With the spoiler the rear carries {rear_with_spoiler}. With the phone stand and a phone it carries {rear_with_phone}, '
    'and the balance point rises to about {height_with_phone} mm, so the car rolls over sooner.',
    'Estimated: printed parts from their slices, bought parts from shop figures, fitted to {measured:g} kg measured '
    'without the bumper and with lighter printed parts.',
)

CRASH_TITLE = 'What gives first in a crash'
CRASH_NOTES = (
    'Choose a crash below the car to watch it. The force is the push at that wheel, bumper, spoiler or antenna. '
    'Next to it is the speed, or the drop on one wheel, that makes such a push.',
    'Calculated for a short load, from each part’s shape and print settings. Parts within about a third of each other may swap places. '
    'The speeds are rougher: they rest on assumed tires and shocks. It likely takes more speed than shown, because the rest of the car also bends.',
)

CHAPTERS = {
    'floor': Chapter(
        plate='1 or 2, and 3',
        inserts='None',
        screws='3 × M4×10, two of them with low round heads, 1 × M4×8',
        nuts='None',
        steps=[
            Step(
                'Pick a front half',
                'The front half of the bottom plate comes in two versions. Your servo decides which one you print.\n'
                'Push the servo’s arm on. Measure from the back of the servo’s ears, the tabs with the screw holes, to the inner side of the arm.\n'
                '17 mm: print plate 1.\n'
                'Any other size: print plate 2. Its servo posts are 2 mm shorter, and the table shows which spacers go behind each ear.\n'
                'In the car, the arm then stands 64 mm from the car’s middle.',
                more=SERVO_SPACER_TABLE),
            Step(
                'Join the halves',
                'Lay the rear half’s step on the front half’s tongue, screw pockets facing down.\n'
                'On the left, put in two M4×10 with low round heads. The battery rail lies on them and leaves 3.6 mm for their heads.\n'
                'On the right, put in an M4×10, and an M4×8 in the sunk hole under the servo’s place.\n'
                'They cut their own threads: stop when snug.',
                warning='No cap heads on the left. They are 4 mm high.'),
        ]),
    'gear': Chapter(
        plate='4 and 5',
        inserts='4 × M4 insert',
        screws='8 × M4×16, 8 × M4×30',
        nuts='None',
        extra='the two differentials with their drive gears, 4 bearings 10 × 15 × 4 mm, 4 bearings 5 × 10 × 4 mm',
        steps=[
            Step(
                'Melt in four M4 inserts',
                'Press two M4 inserts into the flat end face of each gearbox bottom, until they’re level.\n'
                'They hold the front quick connect and the spoiler.'),
            Step(
                'Screw the bottoms down',
                'Set one on each end of the bottom plate, inserts outward.\n'
                'From below, put four M4×16 into each. Their heads sink into the bottom plate.\n'
                'They cut their own threads: stop when snug.',
                warning='No longer than 16 mm. The holes end 1 mm beyond their tips.'),
            Step(
                'Lay the gears in',
                'Each gearbox has seats for two 10 × 15 × 4 mm bearings, one on each side of the differential, and for two 5 × 10 × 4 mm bearings on the drive gear’s shaft.\n'
                'Grease the gears and lay them in with their bearings, the drive gear’s shaft pointing to the car’s middle.'),
            Step(
                'Check the two ring gears',
                'Each differential has a big ring gear on one side.\n'
                'Front: on the car’s left. Rear: on the car’s right.',
                warning='With both ring gears on the same side, the front and rear wheels would turn against each other.'),
            Step(
                'Close the gearboxes',
                'The top from plate 4 goes on the front gearbox, half-round opening to the rear.\n'
                'The top from plate 5 goes on the rear one, flat end face to the rear.\n'
                'Put four slanted M4×30 into each, two from each end, until their heads touch the plastic.',
                warning='Turn each shaft by hand. The gears should run freely.'),
        ]),
    'arms': Chapter(
        plate='6, 7, 8 and 9',
        inserts='None',
        screws='12 × M4×20, 8 × M4×25, 4 × M3×16',
        nuts='4 × M4 lock nut',
        extra='the four drive shafts and four wheel axles, 4 bearings 5 × 10 × 4 mm, 4 bearings 10 × 15 × 4 mm',
        steps=[
            Step(
                'Free the balls in the front arms',
                'Each front arm has a ball printed inside the eye at its end.\n'
                'Turn it by hand until it moves freely.\n'
                'If an M4 screw binds in an arm’s hinge later, turn a 4 mm drill bit through the hole by hand.'),
            Step(
                'Put the bearings into the four hubs',
                'All bearings go in from the hub’s inner side, the small one first.\n'
                'Press the small bearing, 5 × 10 × 4 mm, into the deep seat until it touches the ring at the end, and the big one, 10 × 15 × 4 mm, in after it.\n'
                'Push the wheel axle in from the inside until it stops. Its cross hole should stand clear of the hub: the wheel’s pin goes through it later.\n'
                'To take the bearings out later, remove the axle. Push the big one out with a 2.5 mm hex key through the two holes in the outer face, a little on each side in turn. Then push the small one out through the two notches.',
                warning='Push only on a bearing’s outer ring.'),
            Step(
                'Hinge the front arms',
                'Lower arms go into the bottom plate, the two shock holes to the front. Put an M4×25 into each from the front, and an M4×20 from the middle, through the channel in the underside.\n'
                'Upper arms go into the gearbox’s slots, flat side up. Put an M4×20 into each from the front and one from the rear.\n'
                'Use a 3 mm hex key and stop when the head touches.',
                warning='Each arm should drop by its own weight.'),
            Step(
                'Hinge the rear arms',
                'Lower arms: the two shock holes to the rear, an M4×25 from the rear and an M4×20 from the middle.\n'
                'Upper arms: flat side down, an M4×20 from each end.',
                warning='Put these screws in before the motor.'),
            Step(
                'Mount the front hubs',
                'Each front hub has a small arm of its own. Point it to the rear, its raised ring up.\n'
                'Hold the hub between the upper and lower suspension arms.\n'
                'Set a drive shaft into the differential, and guide its other end into the axle’s cup.\n'
                'Put an M3×16 through the ball in each arm and into the hub, one from above and one from below.\n'
                'They cut their own threads: stop when snug.',
                warning='Each hub should turn freely from side to side.\nUse nothing longer than M3×16 here. The hub’s necks are meant to break first in a crash, and a longer screw would hold them together.'),
            Step(
                'Mount the rear hubs',
                'Both rear hubs are the same part. Turn the arrows to the front on both sides: the wheels then point 1.5° inward, which keeps a fast car straight.\n'
                'Set the drive shafts in as at the front.\n'
                'Put an M4×25 into the round pocket at each arm’s end. It cuts its thread in the hub: stop when the head touches.\n'
                'Turn an M4 lock nut onto its tip, in the six-sided pocket on the other side.',
                warning='Each hub should swing freely with its arms.'),
        ]),
    'shocks': Chapter(
        plate='10 or 11',
        inserts='None',
        screws='4 × M4×35, 8 × M3×25',
        nuts='8 × M3 lock nut',
        note=(
            '<p>Choose the mount by your shocks’ length, from eye to eye.</p>'
            '<div class="scroll"><table class="speed"><thead><tr>'
            '<th scope="col">Shocks</th><th scope="col">Riser</th><th scope="col">M4 screw</th>'
            '<th scope="col">Ride height</th></tr></thead><tbody>'
            '<tr><td>100 mm</td><td>10 mm, or one piece</td><td>M4×35</td><td>as drawn</td></tr>'
            '<tr><td>100 mm</td><td>12.5 mm, front only</td><td>M4×35</td><td>nose about 5 mm lower</td></tr>'
            '<tr><td>90 mm</td><td>none</td><td>M4×25</td><td>about 2 mm lower</td></tr>'
            '<tr><td>95 mm</td><td>5 mm</td><td>M4×30</td><td>about 1 mm lower</td></tr>'
            '<tr><td>105 mm</td><td>15 mm</td><td>M4×40</td><td>about 1 mm higher</td></tr>'
            '</tbody></table></div>'
            '<p>The heights are calculated. '
            'The 5 and 15 mm risers aren’t on a plate: their STEP files are in the project’s cad/parts folder.</p>'),
        steps=[
            Step(
                'Pick a version',
                'Plate 10 is one piece, for 100 mm shocks. Plate 11 has the same mount on a riser, which sets the ride height.'),
            Step(
                'Screw the front mount down',
                'Set the mount on the front gearbox, flat face to the front. A mount from plate 11 goes on its riser.\n'
                'Put two M4×35 down the shafts and tighten them with a 3 mm hex key.',
                warning='Don’t use longer screws. The holes in the gearbox are 10 mm deep, and these reach 9 mm into them.'),
            Step(
                'Hang the front shocks',
                'Above: press a lock nut into each six-sided pocket behind the mount, nylon ring out. Put an M3×25 through the shock’s eye, from the front, and into the nut.\n'
                'Below: use the lower arm’s inner hole. Press a lock nut down into the slot behind it, nylon ring away from the shock.\n'
                'Put an M3×25 through the shock’s lower eye, from the front, and into the nut.\n'
                'Tighten until each eye sits firm. The shock should still swing on its ball.\n'
                'The arm’s outer hole lowers the car about 7 mm and makes the springs about a quarter stiffer. Use the same holes left and right.\n'
                'To take a nut out of the arm, remove the screw and push the nut up from below with a 2.5 mm hex key.'),
            Step(
                'Do the same at the rear',
                'The rear mount faces backward, and its shocks hang behind it.\n'
                'It takes the same screws and nuts: two M4×35 and four M3×25. Here the M3×25 go in from the rear.\n'
                'Press each wheel hub up all the way. Nothing should touch.'),
        ]),
    'shaft': Chapter(
        plate='12',
        inserts='2 × M4 insert, 2 × M3 insert',
        screws='2 × M4×16, 2 × M3×16',
        nuts='None',
        extra='the big gear with 64 teeth, the 5 mm rod, 2 couplers',
        note='The steering base goes in first, because it runs under the shaft. The rest of the steering would hide the front coupler, so it follows in the next chapter.',
        steps=[
            Step(
                'Melt four inserts into the base',
                'Turn the steering base over.\n'
                'Press an M4 insert into each of the two larger holes, and an M3 insert into each of the two smaller ones outside them, until they’re level.'),
            Step(
                'Screw the base down',
                'Set the base on the bottom plate, just behind the front gearbox, its wider foot to the right.\n'
                'From below, put an M4×16 into each M4 insert and an M3×16 into each M3 insert.'),
            Step(
                'Put the big gear on',
                'Slide the big gear onto the rear gearbox’s shaft, until the shaft’s cross pin sits in the gear’s slot.'),
            Step(
                'Cut the rod to length',
                'Measure from the end of one gearbox shaft to the end of the other. In the drawing it’s 176 mm, but measure yours.\n'
                'Cut the rod to that length. It should just fit between the two shafts.',
                warning='Carbon dust is harmful. Wear a mask when you cut the rod, and wipe the dust up wet.'),
            Step(
                'Fit the center shaft',
                'Slide both couplers onto the rod and hold it between the two gearboxes’ shafts.\n'
                'Slide each coupler half onto its shaft and fasten it. Tighten the front one fully now: with the steering on, the hex key doesn’t reach it.\n'
                'Turn the rod by hand. All four wheel axles should turn the same way.',
                warning='The shaft should run straight and not touch anything.'),
        ]),
    'steering': Chapter(
        plate='12, 13 and 14',
        inserts='2 × M3 insert',
        screws='2 × M3×12, 6 × M3×25',
        nuts='6 × M3 lock nut',
        extra='2 bearings 10 × 20 × 6 mm, the servo with two M4 screws',
        note=(
            '<ul>'
            '<li>Plate 12: the cover plate, printed with the steering base.</li>'
            '<li>Plate 13: two posts, the bar and twelve spacers. Four are used here, two in Servo link.</li>'
            '<li>Plate 14: two wheel links with their balls printed in, and four tall spacers.</li></ul>'),
        steps=[
            Step(
                'What it looks like',
                'Two posts turn on the steering base, each on its own bearing. A bar joins them, and the cover plate holds them down.\n'
                'Two wheel links join the posts to the hubs.\n'
                'The servo turns the right post through the servo link, which goes on after the wheels.'),
            Step(
                'Free the balls',
                'An eye is the ring at a link’s end. Each wheel link has a ball printed inside each of its eyes.\n'
                'Push any M3 screw through each ball and rock it until it snaps free and turns.',
                warning='Three thin tabs hold each printed ball on the side that lay on the build plate. Scrape off what is left of them.'),
            Step(
                'Put inserts and bearings into the posts',
                'Melt an M3 insert into the hole beside the bearing seat of each post, from the side with the nut pocket.\n'
                'Press a 10 × 20 × 6 mm bearing into each post.'),
            Step(
                'Fit the posts and the bar',
                'Put the posts on the base’s pins, nut pockets up. The one with two arms goes on the right.\n'
                'Turn both posts until their front arms spread outward, like a V. The holes at the tips should be 91 mm apart.\n'
                'Lay the bar on, wide ends to the front, and put an M3×12 through each end into the insert.',
                warning='The bar should swing freely. If it seems too long, turn the front arms further outward.'),
            Step(
                'Screw the cover plate on',
                'Push an M3 lock nut into the slot on each outer side of the base, nylon ring down.\n'
                'Lay the cover plate on the two pins. It fits either way around.\n'
                'Put an M3×25 down through the plate and each pin into the nut, and tighten it.',
                warning='Both posts should still turn freely.'),
            Step(
                'Join the wheel links to the posts',
                'Start on the right. Hold a wheel link under the post’s front arm, rib up, with a spacer above its ball and a tall spacer below it.\n'
                'The narrow side of every spacer faces the ball.\n'
                'Put a lock nut into the pocket on top of the arm.\n'
                'Put an M3×25 up from below, through the ball, and tighten it.\n'
                'Do the same on the left side.',
                warning='The screw shouldn’t rock, and the link should still tilt.'),
            Step(
                'Join the wheel links to the hubs',
                'Start on the right. Put a tall spacer on the raised ring of the hub’s arm, then the link’s other ball, then a spacer.\n'
                'The narrow sides face the ball again.\n'
                'Put a lock nut into the pocket under the arm.\n'
                'Put an M3×25 down through them and tighten it.\n'
                'Do the same on the left side.',
                warning='The screw shouldn’t rock, and the link should still tilt.'),
            Step(
                'Screw the servo on',
                'Take the servo’s arm off for now.\n'
                'Hold the servo against its two posts, shaft to the outside and nearer the rear. On the front half with the shorter posts, put the spacers from the first step behind both ears.\n'
                'Put an M4 screw through each ear, and its spacers if there are any, into the post.\n'
                'Pick the screws’ length so that they reach 8 to 10 mm into the post: add the thickness of the ear and of its spacers.'),
        ]),
    'motor': Chapter(
        plate='15',
        inserts='None',
        screws='2 × M3×8, 3 × M3×16, 1 × M3×12',
        nuts='4 × M3 lock nut',
        extra='the motor, the small gear with its lock screw and a hex key for it, 4 large M3 washers, 2 cable ties',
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
                'Lay the motor in the cradle, shaft through the round wall, wires at the top.\n'
                'Put in two M3×8 from the gear side, one on each side of the shaft.',
                warning='Only M3×8 here. A longer screw can cut into the motor’s coils.'),
            Step(
                'Tie the motor down',
                'Put two cable ties side by side in the groove, around the motor and the mount.\n'
                'Push both along the groove, away from the gear side.\n'
                'Pull them tight, heads at the top, and trim the ends.'),
            Step(
                'Slide the mount in',
                'Push the small gear loosely onto the motor’s shaft. Later there is no room for it. You lock it at the end of this chapter.\n'
                'Slide the mount in from the car’s right side, until the two keys under it drop into the long slots of the bottom plate.'),
            Step(
                'Screw the mount to the car',
                'From below, lay a clamp bar into each of the two pockets.\n'
                'Nearer the steering: the bar with the round recess. The recess goes to the car’s outer side.\n'
                'Nearer the rear: the bar with the notch. The notch points to the rear.\n'
                'Put a large washer on each screw. The M3×12 goes through the recess, under the motor, the three M3×16 into the other holes.\n'
                'Leave the four screws slightly loose. The next chapter, Gear gap, tightens them.\n'
                'To take the rear right lower arm off later, pull its middle screw out through the notch.',
                warning='Under the motor, use only the M3×12. A longer screw presses on the motor.\nUse washers 0.8 mm thick, like the printed ones on plate 15. With thinner ones the screws reach the ends of their holes.'),
            Step(
                'Lock the small gear',
                'Slide the small gear along the shaft until it’s level with the big one.\n'
                'If the shaft has a flat side, turn the gear until its small screw sits on it.\n'
                'Tighten the screw. It needs a small hex key, usually 1.5 mm.\n'
                'Try to turn and pull the gear by hand. It shouldn’t slip.',
                warning='If this screw is loose, the motor spins but the car doesn’t drive.'),
        ]),
    'gap': Chapter(
        plate='15',
        inserts='1 × M3 insert',
        screws='1 × M3×12',
        nuts='None',
        steps=[
            Step(
                'Set the gap between the gears',
                'The motor mount’s four screws, under the car, are still slightly loose.\n'
                'Hold a strip of thin paper between the two gears.\n'
                'Push the motor toward the big gear, until the gears hold the paper.\n'
                'Tighten the four screws, then pull the paper out.',
                warning='All four wheel axles should turn freely by hand.'),
            Step(
                'Lock the motor from the inner side',
                'Melt an M3 insert into the motor stop, from above, until it’s level.\n'
                'Set the stop on the bottom plate, beside the motor mount. Turn it until its edge touches the mount: a 2.5 mm hex key in the hole in its side helps.\n'
                'Put an M3×12 up from below into the insert and tighten it.\n'
                'To set another gap later, loosen this screw first.'),
        ]),
    'rail': Chapter(
        plate='16',
        inserts='6 × M3 insert',
        screws='8 × M3×12, 1 × M3×20',
        nuts='1 × M3 lock nut',
        steps=[
            Step(
                'Melt four M3 inserts into the underside',
                'They go into the four 4 mm holes in a row.\n'
                'Press each one in until it’s level.',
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
                'Screw the rail to the bottom plate',
                'Thread the battery strap through the rail’s two slots.\n'
                'Set the rail on the car’s left side, narrow post at the motor end.\n'
                'From below, put in eight M3×12: four at the edge of the bottom plate, four further in, into the inserts.',
                warning='No longer than 12 mm.'),
        ]),
    'brace': Chapter(
        plate='17',
        inserts='4 × M4 insert',
        screws='8 × M3×16',
        nuts='None',
        steps=[
            Step(
                'Melt in four M4 inserts',
                'One M4 insert goes into each of the four holes in the long bar, from the top, the side with the screw pockets.\n'
                'Press each one in until it’s level with the surface.',
                warning='The eight holes at the ends stay empty.'),
            Step(
                'Bolt the brace on',
                'Lay the brace on both gearboxes, flat side down.\n'
                'Three inserts sit together and one sits alone: the end with the lone insert goes over the steering.\n'
                'Screw it down with eight M3×16, four at each end.',
                warning='Never use longer screws here. The gearbox holes are 8 mm deep.'),
        ]),
    'esc': Chapter(
        plate='18',
        inserts='None',
        screws='2 × M4×12',
        nuts='None',
        extra='2 cable ties',
        steps=[
            Step(
                'Screw the holder to the brace',
                'Lay a cable tie in each of the two grooves underneath.\n'
                'Put two M4×12 through the holder’s floor into the brace’s two inserts nearest the motor.\n'
                'It fits either way around. As drawn, the big cradle is at the motor end.'),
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
                'Tie the other wires to the shelf at the other end. The ESC’s thin plug with three wires goes on to the ESP32 box.',
                warning='No wire should hang near the gears, shafts or tires.',
                more=WIRING_LINK),
        ]),
    'box': Chapter(
        plate='19',
        inserts='2 × M3 insert',
        screws='2 × M4×12',
        nuts='None',
        steps=[
            Step(
                'Melt in two M3 inserts',
                'One goes into the round post at each short end, from above.\n'
                'Press each one in until it’s level.',
                warning='Keep the board out of the box until this is done.'),
            Step(
                'Screw the box to the brace',
                'Set the box on the brace, over the two free inserts, with the longer space inside toward the steering.\n'
                'Put one M4×12 into the round pocket at each end.'),
        ]),
    'lid': Chapter(
        plate='20',
        inserts='None',
        screws='2 × M3×12',
        nuts='1 printed antenna nut',
        steps=[
            Step(
                'Push the antenna jack through the lid',
                'The jack is the threaded socket on the antenna’s lead.\n'
                'Slide it into the tunnel in the lid’s left wall from the inside, thread first, its lead tipped down.\n'
                'Push until its six-sided base sits at the end of the tunnel.\n'
                'Lay the lead’s spare length in the hook, as one loose ring.'),
            Step(
                'Turn the printed nut on',
                'Turn it onto the jack from the lid’s left side, widened side toward the lid.\n'
                'Stop at finger-tight.\n'
                'If it’s too tight or too loose, plate 20 also has a tighter nut with one dot and a looser one with three dots.'),
            Step(
                'Stick in four foam pads',
                'Use soft foam, 3 mm thick.\n'
                'One pad goes on each of the four stops inside the lid.'),
            Step(
                'Wire the board',
                'Load the car’s firmware first, over USB, with nothing else connected to the board.\n'
                'Push the signal wires of the servo and the ESC onto the pins in the picture, and the voltage sensor’s onto its pin if you fit one.\n'
                'The BEC is the ESC’s own 5.5 V supply. Its wire goes to the board’s 5V pin and to the servo’s plus.\n'
                'Join all grounds at one point: the ESC’s, the servo’s, the board’s and the sensor’s.',
                warning='The BEC goes to 5V, never to 3V3.\nKeep the battery unplugged. Never connect USB while the ESC feeds the board.',
                more=WIRING_LINK + FIRMWARE_LINK),
            Step(
                'Lay the board in the box',
                'Put a small cable tie through the tunnel at the steering end, and lead the wires out there.\n'
                'Lower the board in, USB ports toward the motor.\n'
                'Click the antenna lead onto the board, then close the tie.'),
            Step(
                'Screw the lid on',
                'Set the lid on, the jack on the left, at the steering end.\n'
                'Put one M3×12 down the channel at each end.\n'
                'Turn both in a little at a time, until snug.\n'
                'Screw the antenna onto the jack, finger-tight.',
                warning='If the lid doesn’t sit flat, look for a trapped wire.'),
            Step(
                'Set the antenna',
                'The antenna needs an elbow that bends at its base. Bend it to a right angle.\n'
                'Turn the antenna around the jack until it points where you want it.\n'
                'Up: for range and speed runs.\n'
                'Lying back along the car: for rough driving. The range is shorter then, so try it at a walk first.',
                warning='Lay it back, not forward. Forward, its tip hits the ground when the car tips over its nose.'),
        ]),
    'frame': Chapter(
        plate='16',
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
                'Lay the battery frame on the battery. Slide it toward the car’s middle, until its two tabs sit under the inner posts.\n'
                'Put one M3×12 into each round pocket.',
                warning='The space without foam is 140 × 49 × 27 mm. Never force a battery in.'),
            Step(
                'Close the strap and tie the leads',
                'Close the strap over the battery frame.\n'
                'Tie the leads to the slot in the narrow post.'),
        ]),
    'wheels': Chapter(
        plate='',
        inserts='None',
        screws='None',
        nuts='None',
        extra='4 hex adapters 12 mm with their pins, 4 wheels with their nuts',
        steps=[
            Step(
                'Lock the wheel axles with their pins',
                'Pull each axle outward until it stops. Its cross hole then stands clear of the hub.\n'
                'Turn the axle until the hole lies level, so the pin can’t fall out.\n'
                'Push the pin through until it sticks out equally on both sides. The axle can no longer slide back into the hub.'),
            Step(
                'Slide the hex adapters over the pins',
                'The adapter’s slot faces the hub. Push the adapter on until the pin lies in the slot.\n'
                'The adapter keeps the pin in, and the pin turns the wheel.'),
            Step(
                'Put the wheels on',
                'The wheels cover the hubs’ screws, so check those first.\n'
                'Push each wheel on until the adapter sits in its six-sided recess. The axle’s thread then sticks out of the rim.'),
            Step(
                'Lock the wheels with their nuts',
                'Turn a nut onto each axle’s thread and tighten it. It presses the wheel against the hex adapter, so both stay on.',
                warning='Turn the steering fully both ways by hand and press each wheel up all the way. Nothing should touch.'),
        ]),
    'servo': Chapter(
        plate='21',
        inserts='None',
        screws='1 × M3×20, 1 × M3×16',
        nuts='2 × M3 lock nut',
        extra='2 spacers from Steering',
        note=(
            '<ul>'
            '<li>Plate 21: two servo links, one with both balls printed in and one with a single ball. You need one of them.</li>'
            '<li>The four half balls are for the link with a single ball. It takes two.</li></ul>'),
        steps=[
            Step(
                'Free the servo link’s balls',
                'Take the link with both balls printed in.\n'
                'Push any M3 screw through each ball and rock it until it snaps free and turns. Scrape off what is left of its tabs.\n'
                'If both turn easily, use this link and skip the next step.'),
            Step(
                'Fit two half balls, if a ball is stuck',
                'Take the other link and two half balls. Free its printed ball like the others.\n'
                'Hold the halves together, wide sides touching. On edge, push them into the slot of the empty eye.\n'
                'Turn the ball until its hole lines up with the eye.'),
            Step(
                'Center the servo',
                'Stand the car so that no wheel touches the table, plug the battery in and turn the remote on.\n'
                'On the remote, open Calibration, then Servo Alignment. Its first page holds the servo in its middle.\n'
                'Push the servo’s arm onto its shaft, pointing straight up.\n'
                'Unplug the battery. To leave the page without saving, hold the right stick pressed.',
                more=SERVO_ALIGNMENT_KEYS),
            Step(
                'Join the servo link to the post',
                'Hold the servo link with its plain side up, so its upright eye hangs down to the servo’s arm.\n'
                'Put a spacer on the post’s outer arm, narrow side up, then the ball of the flat eye.\n'
                'Put an M3×20 down through them and turn a lock nut on under the arm.'),
            Step(
                'Join the servo link to the servo',
                'With half balls, turn the slot of the upright eye away from the servo’s arm.\n'
                'Put a spacer between the ball and the arm, narrow side to the ball.\n'
                'Use the arm’s hole 24 mm from the servo’s shaft. Put an M3×16 through the ball, the spacer and the arm.\n'
                'Turn a lock nut on, on the outer side of the arm.',
                warning='Turn the wheels fully both ways by hand and lift them as far as they go. Nothing should bind.'),
            Step(
                'Set the middle and the travel',
                'Keep all four wheels off the table, plug the battery in and open Servo Alignment on the remote.\n'
                'Set the middle until the wheels point straight ahead.\n'
                'The remote asks whether the wheels turned left. If they turned right, click the right stick twice to swap the direction.\n'
                'Set left and right in small steps. Stop just before anything touches, or earlier if the servo hums.\n'
                'Go through to the last page and click once more: only that saves.',
                warning='Look at two places: the posts beside the front gearbox, and the wheel links beside the tires.',
                more=SERVO_ALIGNMENT_KEYS),
        ]),
    'metal': Chapter(
        plate='',
        inserts='None',
        screws='the ones from the printed links',
        nuts='4 × plain M3 nut, and the lock nuts from the printed links',
        extra='4 rod ends, M3 threaded steel rod in 2 pieces of 42 mm',
        optional=(
            '<p>Optional. Two metal wheel links against play in the steering.</p>'
            '<ul>'
            '<li>The rod ends are the aluminum M3 kind for 1/10 crawlers, each with its own ball.</li>'
            '<li>Keep the printed servo link. It breaks first in a hit and protects the servo.</li></ul>'),
        steps=[
            Step(
                'Try one rod end first',
                'Put an M3 screw through the ball of one rod end, with a spacer on each side, narrow sides to the ball. Tighten a nut on it.\n'
                'Screw a long M3 screw or the uncut rod into the rod end.\n'
                'Hold the ball still and tilt the rod to one side, then to the other. Measured 40 mm from the ball, it should move at least 16 mm to each side.',
                warning='If it moves less, keep the printed links: the steering would bind when a wheel hangs low.'),
            Step(
                'Build two links',
                'Cut two pieces of rod, about 42 mm long (2 mm more or less is fine).\n'
                'Spin a plain nut onto each end, then a rod end, at least 6 mm deep.\n'
                'Set the middles of the two balls 58 mm apart.\n'
                'Turn both eyes the same way.\n'
                'Hold the rod end and tighten the nut hard against it.',
                warning='The nuts stop the links from unscrewing. Don’t leave them out.'),
            Step(
                'Swap the wheel links',
                'Unplug the battery and take the front wheels off.\n'
                'Take the printed wheel links off. Keep their screws, lock nuts and spacers.\n'
                'Lay each new link on a printed one. The holes should line up.\n'
                'At each post, as before: spacer above the ball, tall spacer below it, M3×25 from below.\n'
                'At each hub, the other way around from before: spacer on the hub’s arm, then the ball, then the tall spacer, M3×25 from above.\n'
                'The narrow side of every spacer faces the ball.\n'
                'Put the wheels back on. Turn them fully both ways, once with the car pressed down and once with the wheels hanging.',
                warning='Nothing should bind or click. Tighten the four link screws again after the first drives.'),
        ]),
    'guard': Chapter(
        plate='22',
        inserts='None',
        screws='4 × M3×25, 2 × M3×20, 4 × M3×12',
        nuts='6 × M3 lock nut',
        note='<p>Fit the guards last, when everything they cover is set and works.</p>',
        steps=[
            Step(
                'Put in five lock nuts',
                'The bigger part is the servo-side guard. Press a lock nut into each six-sided pocket on top, nylon ring up.\n'
                'Press until it sits flush.',
                warning='Small ribs hold the nuts, so they need a firm push.'),
            Step(
                'Fit the motor adjuster',
                'Push a lock nut down into the narrow slot near the rear, nylon ring toward the middle of the car.\n'
                'Turn an M3×25 in from the outside with a long 2.5 mm hex key, until its tip just shows through the nut.'),
            Step(
                'Slide the guard in',
                'Unplug the battery and point the wheels straight ahead.\n'
                'Hold the guard at the car’s right side, between the tires, about 10 mm further forward than its place.\n'
                'Push it in and move it back as it goes in. Hook its low lip under the edge of the bottom plate.'),
            Step(
                'Screw the guard to the car',
                'From below, put in three M3×25 at the edge and two M3×20 further in.',
                warning='Don’t swap the two lengths.\nTurn the wheels fully both ways by hand. Nothing should touch the guard.'),
            Step(
                'Close the adjuster up to the motor',
                'Turn the adjuster in with the long 2.5 mm hex key, 0.5 mm per turn.\n'
                'Stop when its tip touches the motor mount. It shouldn’t push the mount.',
                warning='Don’t drive without the guard. The adjuster keeps the motor from being pushed away from the big gear.\nFor another gap later, turn the adjuster back first.'),
            Step(
                'Screw the edge cover to the battery rail',
                'Hold the edge cover against the battery rail, on the car’s left side, long sloped edge up and round pockets outward.\n'
                'Put in four M3×12 from the outside.\n'
                'They cut their own threads: stop when snug.'),
        ]),
    'quick': Chapter(
        plate='23',
        inserts='1 × M3 insert',
        screws='2 × M4×16, 1 × M3×25',
        nuts='1 × M3 lock nut, 2 × metal M4 washer',
        optional=(
            '<p>Optional. The bumpers, the V snow shovel and the snow plow slide onto it, and the wall bracket holds the car by it.</p>'
            '<ul>'
            '<li>Plate 23: the socket, three adapters and a hand knob.</li>'
            '<li>In a hard hit the adapter breaks before the gearbox does. Keep a spare.</li></ul>'),
        steps=[
            Step(
                'Melt an insert into the socket',
                'Press an M3 insert into the hole on top of the socket, until it’s level.'),
            Step(
                'Screw the socket to the front gearbox',
                'Hold it on the front face of the gearbox, the hole with the M3 insert up.\n'
                'Put a metal washer on each M4×16 and turn both into the gearbox’s inserts with a 3 mm hex key.\n'
                'Tighten until each washer sits flat. The socket stays on the car.',
                warning='No longer than 16 mm.'),
            Step(
                'Make the hand screw',
                'Push the M3×25 through the knob from its flat side.\n'
                'Turn the lock nut onto it, up into the knob’s pocket, and tighten it.\n'
                'It locks any accessory you put on the car.'),
        ]),
    'bumper': Chapter(
        plate='24',
        inserts='2 × M4 insert',
        screws='2 × M4×16',
        nuts='2 × metal M4 washer',
        optional=(
            '<p>Optional. Plate 24 goes on the front quick connect. Its ends reach past the front tires.</p>'),
        steps=[
            Step(
                'Print it in TPU',
                'Rub a thin layer of glue stick on the build plate, or the TPU sticks too hard.\n'
                'Print plate 24 in TPU 95A, flat and without supports.\n'
                'It’s 308 mm wide and lies corner to corner on the build plate.\n'
                'Feed the TPU from the external spool holder, not from the AMS.',
                warning='Don’t use PETG or ABS. They crack in a hit.'),
            Step(
                'Melt two inserts into an adapter',
                'Take one of the three adapters of the quick connect. It stays on this accessory.\n'
                'Press an M4 insert into each of its two holes from the front, until it’s level.'),
            Step(
                'Hang the screws in the bumper',
                'Put a metal washer on each M4×16.\n'
                'Lower one into each open cell from above and set its tip in its hole.',
                warning='Use the washers, or the heads can pull through. Don’t use longer screws: they hit the ends of their holes.'),
            Step(
                'Turn each screw through its ring',
                'A narrow ring in each hole keeps the screw from falling out.\n'
                'Push a 3 mm hex key through the small hole in the front of the bumper.\n'
                'Turn the screw about three turns, until its tip is through the ring. The tip shouldn’t stick out at the bumper’s back.'),
            Step(
                'Bolt it to the adapter',
                'Press the bumper flat against the front of the adapter, the side with the inserts, and keep it pressed on while you start the screws.\n'
                'Tighten each one through the small hole in the bumper’s front, until the plastic just gives.\n'
                'The screws stay in the bumper when you undo them.'),
            Step(
                'Slide the bumper onto the car',
                'The bumper and its adapter are one piece now, curved side forward.\n'
                'The socket is the part that stays on the front gearbox. Hold the bumper above it and slide the adapter down over the socket, until it stops.\n'
                'Turn the hand screw in from above, finger-tight. It locks the bumper on the car.\n'
                'Turn the steering fully both ways: no tire should touch the bumper.\n'
                'To take the bumper off, stand the car on its wheels and undo the hand screw. Lift the bumper 27 mm and pull it forward.'),
        ]),
    'offroad': Chapter(
        plate='25 and 26',
        inserts='2 × M4 insert',
        screws='2 × M4×16, 2 × M3×16',
        nuts='2 × M3 lock nut, 2 × metal M4 washer, 2 × large M3 washer',
        extra='for the lamps a 5 mm LED light kit and a cable tie up to 2.5 mm wide',
        optional=(
            '<p>Optional. Plates 25 and 26 make an off-road bumper that goes on the front quick connect instead of the front bumper.</p>'
            '<ul>'
            '<li>Its four lamps take 5 mm LEDs with a plastic collar, from a light kit. It works without them too.</li>'
            '<li>The tube guard is for looks and light knocks. Don’t lift the car by it.</li></ul>'),
        steps=[
            Step(
                'Print the parts',
                'Plate 25, the body: rub a thin layer of glue stick on the build plate and print it in TPU 95A, without supports. Feed the TPU from the external spool holder, not from the AMS.\n'
                'Plate 26, the tube guard, the cable clip and an adapter: print them in PETG.',
                warning='Don’t print the body in PETG or ABS. They crack in a hit.'),
            Step(
                'Melt two inserts into the adapter',
                'Take the adapter from plate 26. It stays on this bumper.\n'
                'Press an M4 insert into each of its two holes from the front, until it’s level.'),
            Step(
                'Hang the screws in the bumper',
                'Put a metal washer on each M4×16.\n'
                'From below, set each one in its hole in the back wall.',
                warning='Use the washers, and don’t use longer screws.'),
            Step(
                'Turn each screw through its ring',
                'A narrow ring in each hole keeps the screw from falling out.\n'
                'Push a 3 mm hex key through one of the two holes in the bumper’s front, under the winch.\n'
                'Turn the screw about three turns, until its tip is through the ring. The tip shouldn’t stick out at the bumper’s back.'),
            Step(
                'Bend the guard’s sides back',
                'Hold the middle hoop and bend each side back at its thin strips, until it follows the bumper’s front.\n'
                'Bend slowly, and only once.'),
            Step(
                'Fit the guard',
                'Push its two middle feet and two outer feet down through the slots in the bumper’s top, as far as they go.\n'
                'Put an M3×16 with a large washer through the front into each middle foot, and a lock nut behind it.\n'
                'Hold the nut with pliers and tighten with a 2.5 mm hex key until the plastic just gives.'),
            Step(
                'Bolt it to the adapter',
                'Press the bumper’s back flat against the front of the adapter, the side with the inserts.\n'
                'Reach both M4×16 with a 3 mm hex key through the two holes under the winch, and tighten until the plastic just gives.'),
            Step(
                'Push the LEDs in (optional)',
                'Turn the bumper over. Hold a white LED under each lamp, lens forward.\n'
                'Press it in until its collar snaps into the holder and touches the wall in front.\n'
                'If one is loose, put a drop of hot glue at the open side of the holder.'),
            Step(
                'Lay the wires in the hooks (optional)',
                'Bend the black sleeves on the LEDs’ wires toward the middle of the bumper.\n'
                'Press the wires one by one into the hooks on the ribs.\n'
                'Lead them out at the back, on the car’s left.'),
            Step(
                'Slide the bumper onto the car',
                'The bumper and its adapter are one piece now.\n'
                'The socket is the part that stays on the front gearbox. Hold the bumper above it and slide the adapter down over the socket, until it stops.\n'
                'Turn the hand screw in from above, finger-tight. It locks the bumper on the car.\n'
                'Turn the steering fully both ways: no tire should touch the bumper.\n'
                'To take the bumper off, stand the car on its wheels and undo the hand screw. Lift the bumper 27 mm and pull it forward.'),
            Step(
                'Snap the cable clip on (optional)',
                'Lead the wires past the left side of the hand screw and through the opening under the front shock mount.\n'
                'Push the clip down over the middle of the mount, its long strip to the rear, until both lips snap in below.\n'
                'Press the wires into the clip’s hook.',
                warning='The clip fits the one-piece shock mount. The mount with risers has no opening below.'),
            Step(
                'Lead the wires to the ESP32 box (optional)',
                'Unplug the battery and take the lid off the box.\n'
                'Lay the kit’s thick joint on the clip’s strip and hold it with a cable tie.\n'
                'Lead its last two wires in through the tunnel at the box’s steering end, beside the others.\n'
                'Connect red to the BEC’s 5.5 V and black to ground.\n'
                'Tie spare wire and the red LEDs to the brace, clear of the steering.\n'
                'Before you take the bumper off, pull its LEDs out of the lamps and the wires out of the hooks. Hang them in the hook on top of the clip.',
                warning='Check that the kit is rated for 5.5 V. Don’t connect it to the board’s 3V3 pin or straight to the battery.'),
        ]),
    'shovel': Chapter(
        plate='27',
        inserts='2 × M4 insert',
        screws='2 × M4×16',
        nuts='2 × metal M4 washer',
        optional=(
            '<p>Optional. Plate 27 goes on the front quick connect instead of the bumper. It pushes snow to both sides.</p>'
            '<ul>'
            '<li>Only one front accessory is on the car at a time. Each keeps its own adapter and screws.</li></ul>'),
        steps=[
            Step(
                'Print it in TPU',
                'Rub a thin layer of glue stick on the build plate.\n'
                'Print plate 27 in TPU 95A, upside down on its flat top edge, without supports or brim.\n'
                'It lies from corner to corner of the build plate, with the two knobs beside it.\n'
                'Feed the TPU from the external spool holder, not from the AMS.',
                warning='The outer third of each side is a thin wall, 100 mm tall. It can sway near the top of the print.'),
            Step(
                'Melt two inserts into an adapter',
                'Take one of the three adapters of the quick connect. It stays on this accessory.\n'
                'Press an M4 insert into each of its two holes from the front, until it’s level.'),
            Step(
                'Hang the screws in the shovel',
                'Push a knob onto the head of each M4×16, all the way.\n'
                'Put a metal washer on each screw.\n'
                'Set each one in its hole in the back wall, from the blade’s side.',
                warning='Don’t use longer screws: they hit the ends of their holes in the adapter.'),
            Step(
                'Turn each screw through its ring',
                'A narrow ring in each hole keeps the screw from falling out.\n'
                'Turn each screw by its knob, about three turns, until its tip is through the ring. The tip shouldn’t stick out at the shovel’s back.'),
            Step(
                'Bolt it to the adapter',
                'Press the shovel flat against the front of the adapter, the side with the inserts.\n'
                'Reach in from above, behind the blade, and turn both knobs finger-tight.\n'
                'If a knob slips on its screw, put a 3 mm hex key through its hole.\n'
                'The screws stay in the shovel when you undo them.'),
            Step(
                'Slide the shovel onto the car',
                'If a bumper is on the car, take it off with its adapter. The blade’s hollow side faces forward.\n'
                'The socket is the part that stays on the front gearbox. Hold the shovel above it and slide the adapter down over the socket, until it stops.\n'
                'Turn the hand screw in from above, finger-tight. It locks the shovel on the car.\n'
                'Reach in from above, behind the blade. If the knob is hard to turn there, use a 2.5 mm hex key in its screw.\n'
                'To take the shovel off, stand the car on its wheels and undo the hand screw. Lift the shovel 27 mm and pull it forward.',
                warning='Push snow slowly. A fast hit can break the adapter.'),
        ]),
    'plow': Chapter(
        plate='28, 29 and 30',
        inserts='2 × M3 insert, 2 × M4 insert',
        screws='2 × M4×16, 7 × M3×20, 2 × M3×12',
        nuts='7 × M3 lock nut, 2 × metal M4 washer',
        optional=(
            '<p>Optional. Plates 28, 29 and 30 make a snow plow that goes on the front quick connect instead of the bumper. Its blade follows the road on a soft strip and faces straight or 25° to either side.</p>'
            '<ul>'
            '<li>Only one front accessory is on the car at a time. Each keeps its own adapter and screws.</li></ul>'),
        steps=[
            Step(
                'Print the parts',
                'Print plates 28 and 29 in PETG and plate 30 in TPU 95A, all without supports or brim.\n'
                'Plate 29: the two blade halves stand on end, 172 mm tall. Clean the build plate first.\n'
                'Plate 30: rub a thin layer of glue stick on the build plate first, and feed the TPU from the external spool holder, not from the AMS.'),
            Step(
                'Melt two inserts into the swivel',
                'Turn the swivel over, ears up.\n'
                'Press an M3 insert into each of the two pockets between the ears, until it’s level with the plastic.\n'
                'Turn the swivel over, plain side up. The small hole over each insert should be clear.'),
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
                'Hold the swivel with its plain side up and its tab toward the blade.\n'
                'Set its two ears between the two lugs of the push frame.\n'
                'Put an M3×20 through each lug and ear from outside, each with a lock nut on the inner side of its ear.\n'
                'Tighten until the play is gone, then back off a quarter turn.',
                warning='The push frame should swing freely on the swivel.'),
            Step(
                'Fit the height screw',
                'Find the small block on the push frame, under the swivel’s tab.\n'
                'From the blade’s side, slide an M3 lock nut into its slot, nylon ring down.\n'
                'Put an M3×20 down through the tab’s slot and the block into the nut.\n'
                'Turn it in until its head stands about 3 mm above the tab.'),
            Step(
                'Melt two inserts into an adapter',
                'Take one of the three adapters of the quick connect. It stays on this accessory.\n'
                'Press an M4 insert into each of its two holes from the front, until it’s level.'),
            Step(
                'Turn each screw through its ring',
                'Put a metal washer on each M4×16.\n'
                'A narrow ring in each hole keeps the screw from falling out.\n'
                'From the front, turn each screw about three turns into its hole in the mount, until its tip is through the ring. The tip shouldn’t stick out at the mount’s back.',
                warning='Don’t use longer screws: they hit the ends of their holes in the adapter.'),
            Step(
                'Bolt the mount to the adapter',
                'Press the mount flat against the front of the adapter, the side with the inserts, shelf low and pointing forward. Keep it pressed on while you start both screws.\n'
                'Tighten each one with a 3 mm hex key until its washer sits flat and the mount no longer moves. Don’t force them.'),
            Step(
                'Slide the mount onto the car',
                'If a bumper is on the car, take it off with its adapter. The mount’s shelf points forward.\n'
                'The socket is the part that stays on the front gearbox. Hold the mount above it and slide the adapter down over the socket, until it stops.\n'
                'Turn the hand screw in from above, finger-tight. It locks the mount on the car.\n'
                'To take the mount off, stand the car on its wheels and undo the hand screw. Lift the mount 27 mm and pull it forward.'),
            Step(
                'Hang the blade under the mount',
                'Stand the blade in front of the car, with the swivel under the mount’s shelf.\n'
                'Swing it until both inserts show through the middle two of the shelf’s four holes. The blade then faces straight ahead.\n'
                'Put an M3×12 down through each and tighten with a 2.5 mm hex key, until the swivel lies flat against the shelf.',
                warning='No longer than 12 mm, or the screws push against the push frame.'),
            Step(
                'Set the way it faces',
                'Take both M3×12 out, swing the blade, and put them back in two holes next to each other.\n'
                'Middle two: straight ahead. Two on the car’s left: the snow goes right. Two on the car’s right: the snow goes left.'),
            Step(
                'Set its height',
                'On level ground, turn the height screw with a 2.5 mm hex key until its head just touches the tab. The edge then rests on the ground.\n'
                'On rough ground, turn it further in. Each turn lifts the edge about 3.5 mm. Stop at 4 turns.\n'
                'To go lower again, turn it back out. Never go more than 5 turns out from where the head just touched, or the screw leaves the nut’s nylon ring.\n'
                'Plow at walking pace, in a few centimeters of fresh snow. Wet or packed snow spins the wheels.',
                warning='Stop before a curb. Nothing lifts the blade over it.'),
        ]),
    'spoiler': Chapter(
        plate='31',
        inserts='None',
        screws='2 × M4×16',
        nuts='2 × metal M4 washer',
        optional=(
            '<p>Optional. Plate 31 goes straight onto the rear gearbox, as shown here, or onto the rear quick connect from the next chapter.</p>'
            '<ul>'
            '<li>Fit it after everything else at the rear. The wing covers the rear shock mount’s two screws.</li>'
            '<li>The notches under the wing let a 2.5 mm hex key reach the rear shocks’ upper screws, at the usual shock height.</li></ul>'),
        steps=[
            Step(
                'Print it',
                'Print plate 31 in PETG as it lies, upside down on the wing’s top.\n'
                'It needs no supports and no brim.'),
            Step(
                'Screw it to the rear gearbox',
                'Hold the post flat on the rear face of the rear gearbox, wing up.\n'
                'Put a metal washer on each M4×16.\n'
                'Screw them into the two inserts from behind, with a 3 mm hex key.\n'
                'Tighten until each washer sits flat and the post no longer moves. Don’t force them.',
                warning='Don’t use longer screws: they hit the ends of their holes in the gearbox.'),
        ]),
    'tail': Chapter(
        plate='32 and 33',
        inserts='4 × M4 insert',
        screws='4 × M4×16, 1 × M3×20',
        nuts='2 × M3 lock nut, 4 × metal M4 washer',
        extra='for the lamps the light kit’s four red LEDs and two cable ties up to 2.5 mm wide',
        optional=(
            '<p>Optional. This chapter also fits the rear quick connect itself. The bumper and the spoiler slide onto it together, and either one also works alone.</p>'
            '<ul>'
            '<li>Plate 32: the bumper. Plate 33: the socket, the adapter and the knob.</li>'
            '<li>In a hard hit the adapter breaks before the gearbox does. Keep a spare.</li>'
            '<li>The soft bumper cushions knocks, not hard hits.</li></ul>'),
        steps=[
            Step(
                'Print the parts',
                'Plate 32, the bumper: rub a thin layer of glue stick on the build plate and print it in TPU 95A, without supports. Feed the TPU from the external spool holder, not from the AMS.\n'
                'Plate 33, the socket, the adapter and the knob: print them in PETG.'),
            Step(
                'Put the inserts and a nut in the adapter',
                'Press four M4 inserts in from the rear, two in the wall and two in the arms, until they’re level.\n'
                'Drop an M3 lock nut into the six-sided hole in the top, nylon ring up.\n'
                'Push it down past the narrow edge with a 2.5 mm hex key.'),
            Step(
                'Make the hand screw',
                'Push the M3×20 into the knob from below.\n'
                'Hold a lock nut in the pocket on top and tighten the screw into it with a 2.5 mm hex key.',
                warning='Use a screw with thread all the way up to its head.'),
            Step(
                'Screw the socket to the rear gearbox',
                'If the spoiler is on the gearbox, take it off first. Keep its screws and washers.\n'
                'Hold the socket on the rear face of the gearbox, the wide end of its middle hole down.\n'
                'Put a metal washer on each M4×16 and turn both into the gearbox’s inserts with a 3 mm hex key.\n'
                'Tighten until each washer sits flat. The socket stays on the car.',
                warning='No longer than 16 mm.'),
            Step(
                'Screw the spoiler to the adapter',
                'Hold the spoiler’s post flat on the adapter between the arms, wing up.\n'
                'Use the spoiler’s own two M4×16 and washers. Tighten with a 3 mm hex key until each washer sits flat.\n'
                'Do this before the bumper goes on: it covers these screws.'),
            Step(
                'Push the LEDs in (optional)',
                'Push a red LED into each lamp from the bumper’s open side, lens first, until its collar stops.\n'
                'If one is loose, put a drop of hot glue behind its collar.'),
            Step(
                'Lay the wires in the hooks (optional)',
                'Press the wires into the hooks in the ribs and lead all of them to the car’s left.\n'
                'They come out between the left screw hole and the lamp next to it.'),
            Step(
                'Screw the bumper to the adapter',
                'Hold the bumper on the adapter’s two arms, the step down.\n'
                'Put a metal washer on each M4×16 and turn both in from behind with a 3 mm hex key, until the plastic just gives.'),
            Step(
                'Slide the bumper onto the car',
                'The socket is the part that stays on the rear gearbox. Bumper, spoiler and adapter are one piece now.\n'
                'Lift the car’s tail. Hold the bumper above the socket and slide the adapter down over it, all the way.'),
            Step(
                'Lock it from below',
                'Reach under the tail and turn the knob in by hand, until the adapter no longer moves.\n'
                'If it’s stuck, put a 2.5 mm hex key through the hole across the knob.\n'
                'To take it off, turn the knob out, lift the adapter 27 mm and pull it back.'),
            Step(
                'Lead the wires to the front (optional)',
                'Unplug the battery.\n'
                'Press the wires into the channel on top of the adapter’s left arm.\n'
                'Lead them under the rear shock mount and along the left side of the brace, to the light kit’s joint on the front cable clip. The chapter “Quick Connect: Off-Road Front Bumper” shows how to fit the clip and connect the kit.\n'
                'Tie them to the brace with two cable ties. If the phone stand’s rail is on the brace, skip the tie at the motor end.\n'
                'Leave 3 cm of slack at the adapter, so it can be lifted.\n'
                'Before you take the bumper off, pull the wires out of the channel and the LEDs out of the lamps.',
                warning='The left lamps need wires 50 cm long, the right ones 61 cm. If yours are shorter, add an extension with a plug at the adapter.'),
        ]),
    'phone': Chapter(
        plate='34',
        inserts='1 × M3 insert',
        screws='4 × M3×25, 2 × M3×12, 1 × M3×16, 4 × M3×16 from the brace',
        nuts='7 × M3 lock nut',
        optional=(
            '<p>Optional, for filming.</p>'
            '<ul>'
            '<li>Plate 34: the rail, the base, the knob, the holder and the jaw.</li></ul>'),
        steps=[
            Step(
                'Melt in one M3 insert',
                'It goes into the single hole near the rail’s open end, from above.\n'
                'Press it in until it’s level with the rail’s floor.'),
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
                'Push an M3×16 into the knob from its sloped end, until the head sits in the round seat.\n'
                'Turn a lock nut onto it, into the six-sided pocket underneath, and tighten it with a 2.5 mm hex key.\n'
                'Turn the hand screw through the foot into the insert, until the base sits firm.',
                warning='To take the stand off later, turn the hand screw out and slide the base out to the car’s right.'),
            Step(
                'Screw the jaw on loosely',
                'Press two lock nuts firmly into the pockets on the holder’s phone side, nylon rings facing you.\n'
                'From the other side, put two M3×12 through the jaw’s long slots into the nuts. Leave them loose.'),
            Step(
                'Hang the holder between the ears',
                'On each side, put one of the kept M3×16 through the round hole and one through the curved slot, each with a lock nut on the inside.\n'
                'Put no washers under the heads, so the hand screw has room.\n'
                'Tighten the round-hole screws just a little, so the holder still tilts. Leave the slot screws loose.'),
            Step(
                'Clamp the phone and set its tilt',
                'Stick 1 mm foam where the phone rests.\n'
                'Lay the phone in sideways, back against the holder and cameras forward.\n'
                'Push the jaw down and tighten its two screws.\n'
                'Set the tilt, then tighten the screws in the curved slots.\n'
                'It fits phones 66 to 86 mm wide and up to 13 mm thick.',
                warning='Strap the phone to the brace as well. Take the stand off for normal driving.'),
        ]),
    'wall': Chapter(
        plate='35',
        inserts='None',
        screws='2 × wood screw 4.5 × 50 mm, countersunk',
        nuts='2 wall plugs',
        optional=(
            '<p>Optional, to hang the car nose up for display. It holds the car by the front quick connect’s socket.</p>'
            '<ul>'
            '<li>Nothing is unscrewed to hang the car up or take it down. Only the front accessory comes off first, with its adapter.</li></ul>'),
        steps=[
            Step(
                'Screw the bracket to the wall',
                'Choose a place with 25 cm of free wall to each side of the bracket’s middle and 45 cm below it.\n'
                'Drill two level holes, 100 mm apart, for plugs that suit the wall.\n'
                'Put in both wood screws with a screwdriver at least 100 mm long.',
                warning='The plugs have to hold in the wall itself, not only in the plaster. Don’t hang the car above a bed or a seat.'),
            Step(
                'Hang the car up',
                'Take the battery out of the car.\n'
                'Hold the car nose up, its underside to the wall, about 1 cm higher than it will hang. Push the socket onto the bracket up to the stop, and let the car down.\n'
                'To take it off, lift it about 1 cm and pull it away.',
                warning='Don’t pull the tail away from the wall: from about 30° the car can come off. Keep it out of reach of children and pets.\nLook the bracket over for cracks now and then.'),
        ]),
}
