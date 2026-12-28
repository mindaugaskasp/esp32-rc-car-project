import math
from spec import *
O='#ff671f'; TEAL='#3d6b73'; CREAM='#e8e2d4'; G='#9aa3ad'; FRAME='#6f87a0'; ANTENNA='#2a2c30'
JACK=(0,41.2,40.4); ANT=(JACK[0],JACK[1],JACK[2]+5.5)      # the antenna's nut takes up 5.5 of the jack's 11 mm thread, which leaves it 3.1 above the lid
RM=[[1,0,0],[0,0,1],[0,-1,0]]   # motor: its own z points to the front of the car, its y points down
PINION='#ffd43b'                  # the motor's small gear is a part of its own, drawn in the motor's axes
def P(m,c,t=(0,0,0),r=None,g=0,ex=(0,0,0),id=None,steps=None): return dict(m=m,c=c,t=[round(float(x),3) for x in t],r=r,g=g,ex=list(ex),id=id,steps=steps)
add=lambda *v: tuple(sum(q) for q in zip(*v))
BR=(0,0,0); BX=(0,BOXY,TOP); HO=(0,ESCY,TOP); MO=add(CH,(MX,0,0))
CAR=[P('brace',O,BR,id='brace'),
 P('base',TEAL,BX,ex=(0,0,35),id='box'),P('board','#1d232b',add(BX,(0,0,31.9)),ex=(0,0,60)),P('lid',CREAM,BX,ex=(0,0,95),id='lid'),P('jack','#c79a3a',add(BX,JACK),ex=(0,0,95)),P('nut',CREAM,add(BX,(0,41.2,42.8)),ex=(0,0,112),id='lid'),P('antenna',ANTENNA,add(BX,ANT),ex=(0,0,150)),
 P('holder',O,HO,ex=(0,0,40),id='esc'),P('esc','#33373d',add(HO,(0,0,10.3)),ex=(0,0,80)),
 P('rail',O,CH,ex=(-45,0,0),id='rail'),P('battery','#9aa0a6',add(CH,(-41.5,0,11.6)),ex=(-45,0,45)),P('cap',O,add(CH,(0,0,37.6)),ex=(-45,0,90),id='frame'),P('cover',O,CH,ex=(-85,0,0),id='cover'),
 P('guard',O,CH,ex=(70,0,0),id='guard'),P('mount',O,MO,ex=(35,0,-25),id='motor'),P('motor','#2b2f36',add(MO,(0,-75,25.5)),r=RM,ex=(35,45,-10)),P('pinion',PINION,add(MO,(0,-75,25.5)),r=RM,ex=(35,45,-10)),P('spur','#6f7f8f',add(CH,(0,-91,25)),r=RM,ex=(0,-45,0)),
 P('acc_rail',O,(0,0,TOP),ex=(0,-60,8),id='phone'),P('phone_base',O,(0,0,TOP),ex=(0,-60,20),id='phone'),P('knob',O,(LOCK[0],LOCK[1],TOP+KNOB_Z),ex=(0,-60,26),id='phone'),P('phone_holder',O,(0,PY,TOP+PZ),ex=(0,-60,50),id='phone'),P('phone_jaw',O,(0,PY+12,TOP+PZ+27.5+PW),ex=(0,-60,80),id='phone'),P('phone','#33373d',(0,PY+4,TOP+PZ+27.5),ex=(0,-110,50)),
 P('spoiler',O,(0,-38,0),ex=(0,-70,0),id='spoiler'),
 dict(P('frame',FRAME,CH,g=1,ex=(0,0,-55)),own=1)]      # own: the car's own frame, drawn as a tinted pane wherever the rest of the car is drawn whole
S=[]
def scene(**k): S.append(k)
def st(t,d,hw=(),cam=(35,30),fit=None,warn=None): return dict(t=t,d=d,hw=list(hw),cam=list(cam),fit=fit,warn=warn)
scene(id='brace',marks=[['Motor end', [0, -4, 6]], ['Steering end', [0, 268, 6]]],name='Top brace',plate='2',
 parts=[P('brace',O)],
 ins='4 × M4 insert',scr='8 × M3×16',nut='None',
 steps=[
 st('Melt in four M4 inserts','Use the four holes in the long bar, not the eight at its ends. Press each insert in from the top, straight and slowly, until it is level with the surface or just below. The holes go right through, so check afterwards that no melted plastic blocks them.',['br_ins_box','br_ins_esc'],(-60,42)),
 st('Bolt the brace to the car','Eight M3×16 screws go in from the top, four at each end, into the car’s gearboxes. The brace’s flat side faces down, and its round pockets for the screw heads face up. The end with only one insert near it goes over the steering. The other end, with the two wings on its side if yours has them, goes over the motor. The car’s old screws are fine if they are 14 to 16 mm long. If a screw doesn’t drop through the brace, open its hole with a 3.2 mm drill bit, turned by hand.',['br_bolt_m','br_bolt_s'],(-60,42),warn='Don’t use longer than 16 mm here. The holes in the gearboxes are only 8 mm deep.')])
scene(id='box',marks=[['USB end, towards the motor', [0, -56, 3]], ['Steering end', [0, 71, 3]]],name='ESP32 box',plate='7',
 parts=[P('base',TEAL),P('brace',G,(0,-BOXY,-TOP),g=1,steps=[1]),P('board','#1d232b',(0,0,31.9),steps=[2],ex=(0,0,40))],
 ins='2 × M3 insert',scr='2 × M4×12',nut='None',
 steps=[
 st('Melt in two M3 inserts','One goes into the boss at each short end of the box. Press it in from the top until level or just below. Keep the iron upright and away from the thin rim. The board must not be in the box yet.',['bx_ins'],(-50,38)),
 st('Screw the box to the brace','One M4×12 screw goes into the round pocket at each end, into the M4 inserts in the brace. The two pockets sit at opposite corners. The end with the longer space inside, for the antenna, points to the steering. A cap head stands about 0.6 mm above its pocket, which does no harm. Stop when snug.',['bx_scr'],(-50,38),fit=dict(c=[0,7,8],r=82)),
 st('Lay the board in the box','No screws. First do steps 1 to 3 of the box lid, further down. Push the jumper wires onto the board’s pins. Push a small cable tie, about 2.5 mm wide, through the tunnel at the steering end. Lead the wires’ free ends out through the exit there, one plug at a time. The USB ports point to the motor end. Lower the board between the posts, it must sit without force. Click the antenna lead onto the radio module last. Close the tie over the wires until snug.',[],(-50,48),fit=dict(c=[0,7,12],r=82))])
scene(id='lid',name='Box lid and antenna nut',plate='1',
 parts=[P('lid',CREAM),P('jack','#c79a3a',JACK,steps=[0],ex=(0,0,-34)),P('jack','#c79a3a',JACK,steps=[1,2,3]),P('nut',CREAM,(0,41.2,42.8),steps=[1],ex=(0,0,18)),P('nut',CREAM,(0,41.2,42.8),steps=[2,3]),P('foam','#e0b64c',steps=[2],ex=(0,0,-14)),P('foam','#e0b64c',steps=[3]),P('antenna',ANTENNA,ANT,steps=[3],ex=(0,0,60)),P('base',G,g=1,steps=[3])],
 ins='None',scr='2 × M3×12',nut='1 printed antenna nut',
 steps=[
 st('Push the antenna jack up through the lid','From the inside, until its six-sided base sits fully in the matching pocket. No insert or screw is needed.',[],(-50,-32)),
 st('Turn the printed nut onto the jack','From the outside. One side of the nut has its hole widened a little: that side faces the lid. The brass thread cuts its own way into the plastic, so start it straight. Stop at finger-tight. If it is too tight or too loose, plate 12 has it in three sizes: one dot is tighter, two dots the same as this one, three dots looser.',[],(-50,35)),
 st('Stick in four pads of soft foam','Soft foam, 3 mm thick: two pads go on the stops above the USB ports, two on the stops above the pin rows. They hold the board down if the car rolls over.',[],(-70,-58)),
 st('Screw the lid on','One M3×12 screw goes down the channel at each end, into the M3 inserts in the box. The end with the antenna goes to the steering. Turn both in a little at a time and stop when snug. The box must already be screwed to the brace. Then screw the antenna onto the jack, finger-tight.',['ld_scr'],(-50,35),warn='If the lid doesn’t sit flat by its own weight, look for a trapped wire. Don’t pull it down with the screws.')])
scene(id='esc',marks=[['Motor end', [0, -44, 10]]],name='ESC holder',plate='3',
 parts=[P('holder',O),P('brace',G,(0,-ESCY,-TOP),g=1,steps=[0]),P('esc','#33373d',(0,0,10.3),steps=[1],ex=(0,0,34)),P('ties','#f4f4ee',steps=[1,2]),P('esc','#33373d',(0,0,10.3),steps=[2])],
 ins='None (they are in the brace)',scr='2 × M4×12',nut='None',
 steps=[
 st('Screw the holder to the brace','First lay a cable tie in each of the two grooves underneath. Two M4×12 screws go in from inside the holder, through the two deep pockets in its floor, into the M4 inserts in the brace. The holder fits either way round, so turn it to suit the length of your ESC’s wires. The picture shows one way, with the big wire cradle above the motor. The other way round, the cradle has nothing under it, so keep only light wires in it.',['es_scr'],(-50,48),fit=dict(c=[5,0,8],r=62)),
 st('Tie the ESC down','No screws. Stick 1 mm foam on the floor and foam at the sides until the ESC sits snug. The ESC also fits either way round: point its motor wires whichever way they reach the motor without pulling, and check that the battery wires reach the battery. Lay the two ties in the notches on top of the walls, so they lean in a little over the ends of the ESC. Keep them clear of the fan and of every wire.',[],(-50,42),warn='Some older holders are open for the switch only at the small switch guard. With one of those, turn the whole holder round instead of the ESC.'),
 st('Connect and tie down the wires','No screws. Join the ESC’s three motor wires to the motor’s three. If the motor later turns the wrong way, swap any two of them. Cover every bare metal part. Lay the joints in the big cradle if it is on the motor’s side, and tie them there. Tie the other wires to the shelf at their end of the holder. The guard also has two slots for a tie round the motor’s wires. No wire may hang near the gears, the shafts or the tires.',[],(-50,42))])
scene(id='rail',marks=[['Motor end', [-41, -88, 8]], ['Steering end', [-41, 89, 8]]],name='Battery rail',plate='4',
 parts=[P('rail',O),P('frame',FRAME,g=1,steps=[3])],
 ins='6 × M3 insert',scr='4 × M3×12 (at the frame’s edge), 4 × M3×16 (further in), 1 × M3×20 (rear post)',nut='1 × M3 lock nut',
 steps=[
 st('Melt four M3 inserts into the underside','Turn the rail over. The four 4 mm holes in a row, further in from the edge, each take an insert. Press them in until level or just below.',['ra_ins_low'],(172,-38),warn='The four smaller holes near the outer edge stay empty. Screws cut straight into them. The two widest round pockets only make room for bolt heads on the car. The one near the narrow post is for step 3.'),
 st('Melt two M3 inserts into the top of the wall','They go into the two holes on top of the tall outer wall. Press them in from above until level or just below.',['ra_ins_top'],(-140,38)),
 st('Clamp the rear post','Slide one lock nut into the slot at the back of the rear post, with its nylon ring up. Then put the M3×20 screw in from below and tighten until snug. Its head sinks into the pocket, so nothing sticks out of the underside.',['ra_nut','ra_post'],(-112,-20),fit=dict(c=[-41.5,-70,8],r=52),warn='Don’t leave this screw out. Without it the post can split in a crash.'),
 st('Screw the rail to the car','First thread the strap through the rail’s two slots, because it runs underneath. The rail goes on the left side of the car, seen from behind, with the narrow post at the motor. All eight screws come up from under the car. Four M3×12 go through the holes at the frame’s edge and cut into the plastic. Four M3×16 go through the holes further in, into the inserts. Their heads stay below the frame, which is fine.',['ra_edge','ra_floor'],(172,-22),warn='Don’t swap the two lengths. A 16 mm screw at the edge is too long for its hole.')])
scene(id='cover',marks=[['Motor end', [-78, -68, 0]], ['Steering end', [-78, 69, 0]]],name='Edge cover',plate='5',
 parts=[P('cover',O),P('rail',G,g=1)],
 ins='None',scr='4 × M3×12',nut='None',
 steps=[
 st('Screw the cover to the battery rail','Four M3×12 screws go in from the outside, straight into the plastic of the rail. The long sloped edge goes up and the round pockets face outwards. The deeper part of the cover hangs down over the frame’s edge. Stop as soon as each screw is snug, because the thread is only plastic.',['ra_cover'],(-155,22))])
scene(id='frame',marks=[['Motor end', [-41, -54, 6]], ['Steering end', [-41, 60, 6]]],name='Battery frame',plate='4',
 parts=[P('cap',O),P('rail',G,(0,0,-37.6),g=1)],
 ins='None (they are in the rail)',scr='2 × M3×12',nut='None',
 steps=[
 st('Stick the foam on','',[],(-140,40)),
 st('Lock the battery in','',['fr_scr'],(-140,40)),
 st('Close the strap and tie the leads','',[],(-140,40))])
S[-1]['steps'][2]['old']=['fr_scr']
scene(id='motor',marks=[['Gear side', [0, -84, 36]]],name='Motor mount',plate='6',
 parts=[P('mount',O),P('motor','#2b2f36',(0,-75,25.5),r=RM,steps=[1],ex=(0,62,0)),P('motor','#2b2f36',(0,-75,25.5),r=RM,steps=[2,3]),P('pinion',PINION,(0,-75,25.5),r=RM,steps=[3]),P('frame',FRAME,(-MX,0,0),g=1,steps=[3])],
 ins='None',scr='2 × M3×8 (mount to motor), 3 × M3×20 and 1 × M3×18 (car to mount)',nut='4 × M3 lock nut',extra='8 large M3 washers, 2 cable ties',
 steps=[
 st('Put in the four lock nuts','Nylon ring up on all four. Press each one in until its hole lines up with the screw hole. Small ribs hold it there, so it should go in with a firm push. If a nut is too stiff, push it in with pliers. Two slide in from the back, below the round plate. One slides in from the inner side. The last one drops in from above, into the square hole under the motor, so it must go in before the motor.',['mo_nut_rear','mo_nut_side','mo_nut_low'],(-128,34)),
 st('Screw the motor to the mount','Take the small gear off the motor. Lay the motor in the cradle, with its shaft through the big hole in the round plate and its wires at the top. A 36 mm motor needs a strip of rubber or heat-proof tape under it, about 0.8 mm thick. Now hold the motor with two M3×8 screws. Each one goes in from the gear side, through a hole in the round plate, and 4 mm into the threaded hole in the motor’s own face. Use the two holes on either side of the shaft. Their heads sit in the round pockets, so use no washers. A cap head stands about 1 mm out and still clears the small gear. Two screws are enough. If your motor has more threaded holes that line up, you can use those as well.',['mo_face'],(-118,20),warn='Don’t use longer screws here, not even the ones from the car’s old motor plate. The plate is only 4 mm thick, and a longer screw can cut into the motor’s coils.'),
 st('Tie the motor down','These hold the motor’s other end. Two cable ties, up to 4.8 mm wide and at least 200 mm long, lie side by side in the groove around the motor and the mount. Push both to the steering end of the groove, so the motor adjuster can’t rub on them. Pull them tight, with their heads at the top on the outer side, and trim the ends. Then push the small gear on loosely. Check the ties after the first run, because the motor gets hot. Replace one that has gone soft or loose.',['mo_clamp'],(-38,28)),
 st('Screw the mount to the car','These four screws hold the mount to the car and don’t touch the motor. The mount goes on the right side of the car, seen from behind. Slide it in from that side and let the two keys underneath drop into the frame’s two long slots. The screws come up from under the car, through the same slots, into the four lock nuts. Each has two large washers under its head. Three are M3×20. The one under the motor, towards the steering and nearer the outside of the car, is the M3×18. No M3×18? Use an M3×20 there with four steel washers, not printed ones. Its tip then ends only 0.2 mm below the motor, so make sure it doesn’t press on it. Now slide the small gear along the shaft until its teeth cover the big gear’s teeth, and fasten it. Leave the four screws slightly loose until the gap is set.',['mo_slot20','mo_slot18','mo_wash'],(-60,-28),fit=dict(c=[0,-60,-8],r=62),warn='Don’t leave a washer out at the screw under the motor, and don’t put a 20 mm screw there with only two washers. Its tip would press on the motor.')])
# ---- setting the gap between the gears, played as a procedure. Times are seconds into the step.
# The mount starts GAP_OPEN out from its set place and the adjuster pushes it in along x, the way its keys run in the frame's slots. An M3 thread moves 0.5 mm a turn
GAP_OPEN,M3_PITCH,KEY_IN=1.5,.5,2; SPUR_R,PINION_R=19.8,8.96     # the gears' outer radii, from their meshes
T_PAPER,T_TURN,T_SET,T_TIGHT,T_PULL,T_END=2.5,5,10,13,17.5,20
SLIDE=[[0,[GAP_OPEN,0,0]],[T_TURN,[GAP_OPEN,0,0]],[T_SET,[0,0,0]]]
TO_NEG_X=[[0,0,-1],[0,1,0],[1,0,0]]; KEY_FROM_RIGHT=[[0,1,0],[-1,0,0],[0,0,1]]; KEY_FROM_BELOW=[[0,0,1],[-1,0,0],[0,-1,0]]; STEEL='#ced4da'; PAPER='#1c7ed6'
def played(p,**tracks): return dict(p,tk=tracks)
def under_each(points,t0,t1,hold=.3):      # stay at each point in turn, as offsets from the first
    w=(t1-t0)/len(points); off=lambda q:[round(a-b,3) for a,b in zip(q,points[0])]
    return [k for i,q in enumerate(points) for k in([t0+i*w,off(q)],[t0+(i+1)*w-hold,off(q)])]
ADJ=H['gu_adj']['pos'][0]; MOUNT_SCREWS=[(H[k]['typ'],add(q,(MX,0,0))) for k in('mo_slot20','mo_slot18') for q in H[k]['pos']]
HEADS=[add(q,(0,0,KEY_IN-3)) for _,q in MOUNT_SCREWS]; PAPER_X=(SPUR_R+MX+GAP_OPEN-PINION_R)/2; RUN=[[T_SET+.3,[0,0,0]],[T_SET+.9,[0,0,8]],[T_SET+1.5,[0,0,0]],[T_SET+2.1,[0,0,8]],[T_SET+2.7,[0,0,0]]]
GAP_PARTS=[played(P('mount',O,(MX,0,0)),d=SLIDE),played(P('motor','#2b2f36',(MX,-75,25.5),r=RM),d=SLIDE),played(P('pinion',PINION,(MX,-75,25.5),r=RM),d=SLIDE),P('spur','#6f7f8f',(0,-91,25),r=RM),
 played(P('s_m3x25','hw',ADJ,r=TO_NEG_X),d=SLIDE,hot=[[T_TURN,T_SET]]),
 played(P('x_key25',STEEL,add(ADJ,(3-KEY_IN,0,0)),r=KEY_FROM_RIGHT),d=SLIDE,a=[[T_TURN,0],[T_SET,-360*GAP_OPEN/M3_PITCH]],ax=[list(ADJ),[1,0,0]],on=[[T_TURN-.8,T_SET+.5]]),
 played(P('paper',PAPER,(PAPER_X,-88,25.3)),d=[[T_PAPER,[0,0,45]],[T_PAPER+1.6,[0,0,0]]]+RUN+[[T_PULL,[0,0,0]],[T_PULL+1.7,[0,0,80]]],on=[[T_PAPER,T_END-.7]]),
 played(P('x_key25',STEEL,HEADS[0],r=KEY_FROM_BELOW),d=under_each(HEADS,T_TIGHT,T_PULL),a=[[T_TIGHT,0],[T_PULL,360*4]],ax=[list(HEADS[0]),[0,0,1]],on=[[T_TIGHT,T_PULL]])]
GAP_PARTS+=[played(P(typ,'hw',q),d=SLIDE,hot=[[T_TIGHT,T_PULL]]) for typ,q in MOUNT_SCREWS]+[played(P('w_m3','hw',add(q,(MX,0,0))),d=SLIDE) for q in H['mo_wash']['pos']]
GAP_STEP=st('Set the gap between the gears','',[],(-64,18),fit=dict(c=[42,-74,8],r=60))
GAP_STEP.update(old=['gu_nut','gu_adjnut','gu_edge','gu_floor'],marks=[['Big gear',[-12,-91,40]],['Small gear, on the motor',[MX,-88,24]],['Adjuster',[60,-58.5,7]]],
 play=dict(len=T_END,read=dict(k=[[t,v[0]] for t,v in SLIDE],label='Motor out by',unit=' mm'),caps=[[0,'Mount’s screws loose, motor pushed out against the adjuster'],[T_PAPER,'Hold a strip of thin paper between the gears'],[T_TURN,'Turn the adjuster in'],[T_SET,'Stop when the paper just runs between the gears'],[T_TIGHT,'Tighten the four screws under the car'],[T_PULL,'Pull the paper out']]))
scene(id='guard',marks=[['Motor end', [66, -75, 8]], ['Steering end', [74, 73, 8]]],name='Servo-side guard',plate='5',
 parts=[P('guard',O,steps=[0,1,2]),P('guard',O,g=1,steps=[3]),P('frame',FRAME,g=1,steps=[2])]+[dict(p,steps=[3]) for p in GAP_PARTS],
 ins='None',scr='6 × M3×25 (5 up through the frame, 1 as motor adjuster)',nut='6 × M3 lock nut',
 steps=[
 st('Put in five lock nuts','Press one into each six-sided pocket on top, with its nylon ring up.',['gu_nut'],(155,42)),
 st('Fit the motor adjuster','Drop one lock nut into the narrow slot near the rear, with its nylon ring towards the middle of the car. Then turn an M3×25 screw in from the outside, through the hole in the guard’s side. You need a long 2.5 mm hex key for it, best one with a ball end. Stop as soon as its tip just shows through the nut. It gets its real setting in the last step.',['gu_adjnut','gu_adj'],(-55,34),fit=dict(c=[70,-56,10],r=44)),
 st('Screw the guard to the car','The guard goes on the right side of the car, seen from behind. Slide it in flat from that side, with its front end under the steering link, until its outer wall hangs over the frame’s edge. Five M3×25 screws come up from below into the lock nuts: three through the holes at the frame’s edge, two through the holes further in. Three of the frame’s holes on this side stay empty: the edge hole beside the servo arm, and the two further in towards the steering. The low lip near the steering hooks under the frame’s edge.',['gu_edge','gu_floor'],(-40,-30))])
next(s for s in S if s['id']=='guard')['steps'].append(GAP_STEP)
scene(id='phone',marks=[['Motor end, rear of the car', [0, -16, 6]],['Films this way, to the front', [0, 75, 70]]],name='Phone stand',plate='9 and 17',
 parts=[P('acc_rail',O),P('brace',G,(0,0,-TOP),g=1),
  P('phone_base',O,steps=[2],ex=(64,0,0)),P('phone_base',O,steps=[3,4,5,6]),
  P('knob',O,(LOCK[0],LOCK[1],KNOB_Z),steps=[3],ex=(0,0,26)),P('knob',O,(LOCK[0],LOCK[1],KNOB_Z),steps=[4,5,6]),
  P('phone_holder',O,HINGE,steps=[4,5,6]),P('phone_jaw',O,(0,PY+12,PZ+27.5+PW),steps=[4],ex=(0,30,0)),P('phone_jaw',O,(0,PY+12,PZ+27.5+PW),steps=[5]),P('phone_jaw',O,(0,PY+12,PZ+27.5+PW),steps=[6],ex=(0,0,22)),
  P('phone','#33373d',(0,PY+4,PZ+27.5),steps=[6],ex=(0,-50,0))],
 ins='1 × M3 insert',scr='4 × M3×25, 2 × M3×12, 1 × M3×16, 4 × M3×16 from the brace',nut='7 × M3 lock nut',
 steps=[
 st('Melt in one M3 insert','',['ph_ins'],(-40,40),fit=dict(c=[6,3,8],r=46)),
 st('Screw the rail to the brace','',['ph_base'],(-40,40),fit=dict(c=[6,3,8],r=50)),
 st('Slide the base into the rail','',[],(-40,34),fit=dict(c=[20,4,22],r=70)),
 st('Lock the base with the hand screw','',['ph_knut','ph_lock'],(-40,30),fit=dict(c=[20,3,26],r=52)),
 st('Screw the jaw on loosely','',['ph_jnut','ph_jaw'],(150,22),fit=dict(c=[0,14,88],r=60)),
 st('Hang the holder between the ears','',['ph_hin1','ph_hin2','ph_hnut1','ph_hnut2'],(-50,20),fit=dict(c=[0,8,38],r=46)),
 st('Clamp the phone and set its tilt','',[],(130,20),fit=dict(c=[0,10,72],r=104))])
_ph=S[-1]['steps']; _ph[2]['marks']=[['Motor end, rear of the car', [0, -16, 6]],['From the car’s right side', [70, 3, 14]]]
def RZ(dx,dy): return [[dy,dx,0],[-dx,dy,0],[0,0,1]]     # a part whose +y should point along (dx, dy)
def BE(dx,dy): return [[dx,-dy,0],[dy,dx,0],[0,0,1]]     # a ball end whose tube should point along (dx, dy)
_L=math.hypot(SC[0]-SB[0],SC[1]-SB[1]); _u=((SC[0]-SB[0])/_L,(SC[1]-SB[1])/_L); AL='#c9ced6'
def FR(d,z,k='x'):     # turns a part so its +x (or +y) points along d, and its +z stays near z
    n=math.sqrt(sum(q*q for q in d)); d=[q/n for q in d]; s=sum(a*b for a,b in zip(d,z)); w=[b-s*a for a,b in zip(d,z)]; n=math.sqrt(sum(q*q for q in w)); w=[q/n for q in w]
    c=lambda a,b:[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]
    x,y=(d,c(w,d)) if k=='x' else (c(d,w),d)
    return [[x[i],y[i],w[i]] for i in range(3)]
_h=math.radians(3.1); SA=(SS[0],SS[1],39.5); ST=(59.7,32.4-24*math.sin(_h),10+24*math.cos(_h)); _sd=[b-a for a,b in zip(SA,ST)]
def LK(A,B,up,pin,pa=None):     # a link with its two ball ends, from ball to ball. Its screws are 6.4 apart, so it stands a little askew
    n=lambda v:[q/math.sqrt(sum(p*p for p in v)) for q in v]; x=lambda a,b:[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]
    u=n([b-a for a,b in zip(A,B)]); k=sum(a*b for a,b in zip(u,up)); z=n([a-k*b for a,b in zip(up,u)]); x0=x(u,z); sn=6.4/58.3; cs=math.sqrt(1-sn*sn)
    yl=[cs*a+sn*b for a,b in zip(u,x0)]; xl=[cs*b-sn*a for a,b in zip(u,x0)]
    return [P('st_link_right',O,[(a+b)/2-5*q for a,b,q in zip(A,B,z)],r=[[xl[i],yl[i],z[i]] for i in range(3)],steps=[3,4]),P('sx_ends',AL,A,r=FR(yl,pa or z),steps=[3,4]),P('sx_ends',AL,B,r=FR([-q for q in yl],pin),steps=[3,4])]
def steer(steps):
    o=[P('sx_base',G,(0,0,0),steps=steps),P('sx_gearbox',G,(0,0,0),g=1,steps=steps),P('gearbox_top',G,(0,153,25),g=1,steps=steps),P('sx_servo','#8f2f2f',(0,0,0),steps=steps),P('sx_servo_arm','#b9bec5',(64.2,32.4,10),r=[[0,0,1],[math.cos(_h),-math.sin(_h),0],[math.sin(_h),math.cos(_h),0]],steps=steps)]
    return o
_st=steer([1,3,4])+[P('st_post_right',O,(40,98,29),steps=[1],ex=(0,0,26)),P('st_post_left',O,(-40,98,29),steps=[1],ex=(0,0,26)),P('st_bar',O,(0,112.5,35),steps=[1],ex=(0,0,46)),P('st_post_right',O,(40,98,29),steps=[3,4]),P('st_post_left',O,(-40,98,29),steps=[3,4]),P('st_bar',O,(0,112.5,35),steps=[3,4]),P('sx_top',G,(0,0,0),steps=[3,4])]
for s in(1,-1):
    m=((SB[0]+SC[0])/2*s,(SB[1]+SC[1])/2,18.5); d=(_u[0]*s,_u[1])
    _st+=LK((SB[0]*s,SB[1],19),(SC[0]*s,SC[1],KZ+6.3),(0,s,0),(0,0,1),(0,0,1))
_st+=LK(SA,ST,(1,0,0),(1,0,0),(0,0,1))+[P('sx_spacers',CREAM,(SS[0],SS[1],35),steps=[3,4])]
IN=[[1,0,0],[0,1,0],[0,0,1]]
_st+=[P('st_hub_right',O,(HX,152.8,KZ),steps=[3,4]),P('st_hub_left',O,(-HX,152.8,KZ),steps=[3,4])]
# the right hub alone, in its own axes. Bearings are drawn along +z, so they turn to point along +x
AX=[[0,0,1],[1,0,0],[0,1,0]]
_st+=[P('st_hub_right',O,(0,0,0),steps=[2]),P('sx_small',AL,(2.5,0,0),r=AX,steps=[2],ex=(-26,0,0)),P('st_ring_right',O,(0,0,0),r=AX,steps=[2],ex=(-36,0,0)),P('sx_big',AL,(-4,0,0),r=AX,steps=[2],ex=(-46,0,0)),P('sx_axle','#8a8f97',(0,0,0),steps=[2],ex=(-66,0,0))]
_lk=[]
for x in(-34,0,34):
    _lk+=[P('st_link_right',O,(x,0,0),steps=[0]),P('st_shims',CREAM,(x+3.2,-12.97,5),r=[[1,0,0],[0,0,-1],[0,1,0]],steps=[0],ex=(0,-5,0)),P('st_shims',CREAM,(x-3.2,12.97,5),r=[[1,0,0],[0,0,1],[0,-1,0]],steps=[0],ex=(0,5,0)),P('sx_ends',AL,(x-3.2,28.97,5),r=BE(0,-1),steps=[0],ex=(0,14,0)),P('sx_ends',AL,(x+3.2,-28.97,5),r=BE(0,1) if x<34 else [[0,0,-1],[1,0,0],[0,-1,0]],steps=[0],ex=(0,-14,0))]
scene(id='steering',marks=[],name='Improved steering',plate='13, 14 and 15',parts=_lk+_st,
 ins='None',scr='9 × M3×16 (6 in the links, 2 into the hubs, 1 at the servo), 3 × M3×20 (posts), 2 × M3×12 (bar)',nut='4 × M3 lock nut',extra='6 aluminum M3 ball ends, 6 printed shims, 2 printed spacers, 2 printed hub rings, and the bearings from your old posts and hubs',
 steps=[
 st('Build the three links','Each link has a wide bore at both ends. Push an M3×16 cap screw into it, tip first, until the tip comes out of the small hole at the other end. Put one shim over the tip. Add a tiny drop of threadlocker inside the ball end’s thread, and keep it off the plastic. Hold the ball end and tighten the screw with a 2.5 mm hex key through the wide bore, until the ball end sits hard against the link. Do the other end the same way. On the link for the servo, turn one ball end a quarter turn from the other.',['sl_scr1','sl_scr2'],(-60,40),fit=dict(c=[0,0,5],r=66),warn='The ball ends must not wobble or turn on the finished link. Use cap screws, because other heads can’t be reached or gripped.'),
 st('Fit the posts and the bar','Unplug the battery. Take the plate off the steering base, then the old links, bar and posts. Push the bearings into the new posts. If one is loose, wrap a thin strip of tape around it. The right post is the one with two arms. Put both on their pins with the cones down and the arms to the front. Turn both arms outward, like a V, until their front holes are about 91 mm apart. Lay the bar on top with its wide ends to the front. One M3×12 screw goes through each end into the post and cuts its own thread. Stop while the bar still swings freely, then put the plate back.',['st_bar'],(-60,36),fit=dict(c=[0,105,32],r=74),warn='If the bar seems about 6 mm too long, the arms point straight ahead. Turn them outward.'),
 st('Put the bearings into the hubs','Take the wheels and old hubs off, and keep the bearings, the wheel axles, and the balls and screws at the suspension arms. The hubs are mirror images: the arm with the raised collar points to the rear, collar up. Press the small bearing (5 × 10 × 4 mm) all the way into the deep seat, pushing only on its outer ring. Drop in the thin ring, then press in the big bearing (10 × 15 × 4 mm) until it is level with the hub. Both seats are as wide as in the old hubs. If a bearing is loose, wrap a thin strip of tape around it. Push the axle in from the inside, then screw each hub to its suspension arms like the old one.',[],(-140,24),fit=dict(c=[-22,0,0],r=52),warn='The axle’s cup must fill the big bearing. If the cup is too short, leave the ring out and press the bearing in deeper.'),
 st('Join the links','Wheel links: an M3×20 screw goes up through the ball end and the cone of the post’s front arm, into a lock nut on top. At each wheel, lay the ball end on the collar of the hub’s arm and drive an M3×16 screw in from above. It cuts its own thread. Servo link: first take the arm off the servo and put it back one tooth further to the rear. Put a spacer on the right post’s outer arm, then the ball end, and an M3×20 screw from above into a lock nut below. At the servo, an M3×16 screw goes through the other ball end, the last spacer and the servo’s arm, into a lock nut behind the arm. The old plastic balls aren’t used anywhere.',['st_arm','st_armn','st_hub','st_srv','st_srvn','st_horn','st_hornn'],(-52,30),fit=dict(c=[4,100,24],r=118),warn='Turn the wheels fully both ways and lift each wheel all the way up and down by hand. Nothing may touch or bind before you use the servo.'),
 st('Set the wheels straight','Lift the front wheels and let the remote hold the servo in the middle. If a wheel isn’t straight, undo one end of its link and add or take out a shim. Each one moves the wheel by about 1.2°. Then open Servo Alignment on the remote. Set the middle first, then the left and right travel in small steps. Stop before anything touches or the servo hums. The inside wheel can reach about 25° to 28°. Stop earlier if its rim gets close to the lower suspension arm.',[],(-52,30),fit=dict(c=[4,100,24],r=118))])
CAR+=[dict(p,t=[round(a+b,3) for a,b in zip(p['t'],CH)],steps=None,ex=[0,75,0],id='steering' if p['m']=='sx_top' else None) for p in _st if 3 in (p['steps'] or ()) and p['m'] not in('sx_gearbox','gearbox_top')]+[P('gearbox_top',O,add(CH,(0,153,25)),ex=(0,75,45),id='gear'),P('bumper','#3a3d42',add(CH,(0,183,15)),ex=(0,130,0),id='bumper')]
scene(id='gear',marks=[],name='Front gearbox top',plate='16',ins='None',scr='4 × M4×20',nut='No nuts. Reuse the four slanted screws from the old top.',
 parts=[P('sx_gearbox',G,(0,0,0),steps=[0,1]),P('gearbox_top',O,(0,153,25),steps=[0],ex=(0,0,34)),P('gearbox_top',O,(0,153,25),steps=[1])],
 steps=[
 st('Swap the top half','Undo the brace at the steering end, the shock mount, the two long screws of the upper arms, and the four slanted screws. Lift the old top straight up. The gears and bearings stay in the bottom half. Lay the new top on, with its half-round snout to the rear. Put the four slanted screws back and tighten them crosswise.',[],(-145,30),fit=dict(c=[0,152,28],r=52),warn='Turn the wheels by hand. They must turn as freely as before.'),
 st('Screw the upper arms on','Hold each arm in its slots. One M4×20 screw goes in from the front and one from the rear, and they cut their own thread in the middle. Stop as soon as the head touches. Then put the shock mount and the brace back with their old screws.',['ge_front','ge_rear'],(-145,30),fit=dict(c=[0,152,34],r=66),warn='Each arm must drop by its own weight. If it doesn’t, turn its screws back a little.')])
scene(id='bumper',marks=[],name='Front bumper',plate='17',ins='None',scr='the two M4 screws from the old bumper',nut='2 metal M4 washers, 9 mm across',
 parts=[P('sx_gearbox',G,(0,0,0)),P('gearbox_top',G,(0,153,25)),P('bumper','#3a3d42',(0,183,15),ex=(0,46,0),steps=[0]),P('bumper','#3a3d42',(0,183,15),steps=[1,2])]+[dict(P('x_key','#ced4da',(x,192.5,15),ex=(0,60,0),steps=[2]),lab='3 mm hex key' if x>0 else None) for x in(20,)],
 steps=[
 st('Print it in TPU','',[],(150,40),fit=dict(c=[0,214,8],r=176)),
 st('Hang the screws in the bumper','',['bu_wash','bu_scr'],(150,40),fit=dict(c=[0,200,18],r=52)),
 st('Bolt it to the gearbox','',[],(150,40),fit=dict(c=[0,222,14],r=176))])
OPT={'bumper':'''<p><b>You can skip this part</b> and keep the old bumper. This one folds up in a crash and springs back.</p>
<ul>
<li><b>Softer hits:</b> in a simulated wall hit at 10 km/h, TPU passed about 500 N on to the car. A bumper of the same shape in PETG or ABS passed over 5000 N.</li>
<li><b>Same two holes</b> in the front gearbox, and the same screws.</li>
</ul>''','gear':'''<p><b>You can skip this part.</b> It replaces only the top half of the front gearbox. The bottom half and the gears stay.</p>
<ul>
<li><b>Upper arms swing freely:</b> in the old top they rub almost from the start, by the car’s own files.</li>
<li><b>Short hinge screws:</b> four M4×20 replace the two long ones with their nuts. A long old one also fits, without its nut.</li>
<li><b>It doesn’t turn the wheels further.</b> For that, see the improved steering.</li>
</ul>''','steering':'''<p><b>You can skip this part.</b> The rest of the car works with its own steering. Print it if the front wheels wobble, don’t return to straight, or don’t turn far enough.</p>
<ul>
<li><b>Turns further:</b> about 25° to 28° at the inside wheel, where the old links hit the gearbox at 15° to 20°.</li>
<li><b>Less play:</b> metal ball ends replace the printed balls, and the new hubs hold the wheel bearings further apart.</li>
<li><b>Print plates 13, 14 and 15, always all three.</b> Plate 13 has two posts, the bar and spacers (two are used, four are spares). Plate 14 has two hubs and two thin rings. Plate 15 has three links and shims (six are used, four are spares). The links don’t fit level with the car’s own left hub.</li>
<li><b>Keep from the old steering:</b> its base with the pins, the plate over the posts, the servo with its arm, the bearings from the posts and hubs, the wheel axles, and the balls and screws at the suspension arms.</li>
<li><b>No longer used:</b> the old posts, bar, links and front hubs. Keep them if you may want to change back.</li>
</ul>''','phone':'<p><b>You can skip this part.</b> It only holds a phone for filming, and comes off again with four screws.</p>'}
exec(open('closeups.py').read())
# the spoiler's post lies on the rear gearbox's rear face, the mirror of the face the front bumper is screwed to
scene(id='spoiler',marks=[],name='Rear spoiler',plate='16',ins='None',scr='2 × M4×16',nut='2 × metal M4 washer',
 parts=[P('sx_gearbox',G,(0,MID,0),r=MIRZ),P('rx_gearbox_top',G,(0,MID,0),r=MIRZ),P('rx_shock_mount',ARM,(0,MID-MOUNT_Y,70),r=[[-1,0,0],[0,0,1],[0,1,0]]),
  P('spoiler',O,(0,-157,50),ex=(0,-60,0),steps=[0]),P('spoiler',O,(0,-157,50),steps=[1]),dict(P('x_key','#ced4da',(20,MID-192.5,15),r=MIRZ,ex=(0,-60,0),steps=[1]),lab='3 mm hex key')],
 steps=[
 st('Print it','',[],(-30,25),fit=dict(c=[0,-215,50],r=150)),
 st('Screw it to the rear gearbox','',['sp_wash','sp_scr'],(-30,20),fit=dict(c=[0,-185,45],r=110))])
# the V snow shovel takes the bumper's place, so the bumper is not drawn in its steps. A knob's z runs along its screw, pocket first
KNOB_ON=[[1,0,0],[0,0,1],[0,-1,0]]; TPU='#3a3d42'
scene(id='shovel',marks=[],hide=['bumper'],name='V snow shovel',plate='19',ins='None',scr='2 × M4×16',nut='2 × metal M4 washer',
 parts=[P('sx_gearbox',G,(0,0,0)),P('gearbox_top',G,(0,153,25)),P('shovel_v',TPU,(0,183,15),ex=(0,70,0),steps=[0]),P('shovel_v',TPU,(0,183,15),steps=[1,2])]
  +[dict(P('screw_knob',TPU,(x,191.3,15),r=KNOB_ON,ex=(0,0,44),steps=[1]),lab='knob' if x>0 else None) for x in(-20,20)]+[P('screw_knob',TPU,(x,191.3,15),r=KNOB_ON,steps=[2]) for x in(-20,20)],
 steps=[
 st('Print it in TPU','',[],(150,32),fit=dict(c=[0,262,6],r=215)),
 st('Hang the screws in the shovel','',['sv_wash','sv_scr'],(125,56),fit=dict(c=[0,208,24],r=74)),
 st('Bolt it on in place of the bumper','',[],(150,32),fit=dict(c=[0,240,6],r=200))])
# the snow plow also takes the bumper's place. Its blade turns about an upright line through the middle of its edge
PL_PIVOT=(0,331.6,0); PL_HINGE=(0,233.6,-35.8); PL_BLADES=[(-172.5,331.6,-65.8),(0,331.6,-65.8)]; PL_CAST=-25
STRIP_IN=[[1,0,0],[0,-0.573576,-0.819152],[0,0.819152,-0.573576]]; EARS_UP=[[1,0,0],[0,-1,0],[0,0,-1]]
def plough_blade(steps,ex=(0,0,0),strip_ex=None): return [P('plough_blade',O,b,ex=ex,steps=steps) for b in PL_BLADES]+[P('plough_edge',TPU,b,r=STRIP_IN,ex=(strip_ex*s,0,0) if strip_ex else ex,steps=steps) for b,s in zip(PL_BLADES,(-1,1))]
def plough_hung(steps,ex=(0,0,0)): return [P('plough_swivel',O,PL_HINGE,ex=ex,steps=steps),P('plough_frame',O,PL_HINGE,ex=ex,steps=steps)]+plough_blade(steps,ex)
def plough_cast(p):     # a part of the hung blade, turned about the pivot. It starts the step straight and swings there
    a=math.radians(PL_CAST); c,s=math.cos(a),math.sin(a); Q=[[c,-s,0],[s,c,0],[0,0,1]]; R=p['r'] or [[1,0,0],[0,1,0],[0,0,1]]; d=[u-v for u,v in zip(p['t'],PL_PIVOT)]
    return dict(p,r=[[round(sum(Q[i][k]*R[k][j] for k in range(3)),6) for j in range(3)] for i in range(3)],t=[round(PL_PIVOT[i]+sum(Q[i][k]*d[k] for k in range(3)),3) for i in range(3)],sw=[list(PL_PIVOT),[0,0,1],-PL_CAST])
scene(id='plow',marks=[],hide=['bumper'],name='Snow plow',plate='20, 21 and 22',ins='2 × M3 insert',scr='2 × M4×16, 7 × M3×20, 2 × M3×12',nut='7 × M3 lock nut, 2 × metal M4 washer',
 parts=[P('sx_gearbox',G,(0,0,0),steps=[0,6,7,8]),P('gearbox_top',G,(0,153,25),steps=[0,6,7,8]),
  P('plough_mount',O,(0,183,15),steps=[0,7,8]),P('plough_mount',O,(0,183,15),ex=(0,60,0),steps=[6]),
  P('plough_swivel',O,(0,233.6,-20),r=EARS_UP,steps=[1]),P('plough_swivel',O,PL_HINGE,ex=(0,0,30),steps=[4]),P('plough_frame',O,PL_HINGE,steps=[3,4])]
  +plough_hung([0])+plough_blade([2],strip_ex=150)+plough_blade([3],ex=(0,45,0))+plough_blade([4])+plough_hung([5])+plough_hung([7],ex=(0,70,0))+[plough_cast(p) for p in plough_hung([8])],
 steps=[
 st('Print the parts','',[],(150,30),fit=dict(c=[0,285,-20],r=215)),
 st('Melt two inserts into the swivel','',['pl_ins'],(150,42),fit=dict(c=[0,238,-22],r=58)),
 st('Slide in the edge strips','',[],(-55,26),fit=dict(c=[0,325,-30],r=330)),
 st('Screw the blade to the push frame','',['pl_ton','pl_tonn'],(-55,40),fit=dict(c=[0,300,-30],r=190)),
 st('Hinge the frame to the swivel','',['pl_hin1','pl_hin2','pl_hnut1','pl_hnut2'],(-55,44),fit=dict(c=[0,246,-28],r=104)),
 st('Fit the height screw','',['pl_hnut','pl_hscr'],(-62,40),fit=dict(c=[0,250,-24],r=64)),
 st('Bolt the mount to the car','',['pl_wash','pl_scr'],(150,34),fit=dict(c=[0,215,-6],r=120)),
 st('Hang the blade under the mount','',['pl_ang'],(150,44),fit=dict(c=[0,270,-25],r=215)),
 st('Set its facing and its height','',['pl_ang_r','pl_hscr_r'],(180,62),fit=dict(c=[0,270,-25],r=215))])
# hardware stays drawn only where the piece it sits in is drawn at rest in the same place
_bl=['pl_ton','pl_tonn']; _hi=['pl_hin1','pl_hin2','pl_hnut1','pl_hnut2']
for _q,_old in zip(S[-1]['steps'],([],[],[],[],_bl,_bl+_hi,[],['pl_wash','pl_scr'],['pl_wash','pl_scr'])): _q['old']=_old
S.sort(key=lambda s:['brace','rail','cover','motor','guard','box','lid','esc','frame','steering','gear','bumper','shovel','plow','spoiler','phone'].index(s['id']))
BUY=[('i_m3','M3 heat insert, 5.7 mm long','Ruthex RX-M3x5.7'),('i_m4','M4 heat insert, 8.1 mm long','Ruthex RX-M4x8.1'),
 ('s_m4x12','M4×12 screw',''),('s_m4x20','M4×20 screw',''),('s_m4x16','M4×16 screw',''),('s_m3x8','M3×8 screw',''),('s_m3x12','M3×12 screw',''),('s_m3x16','M3×16 screw',''),('s_m3x18','M3×18 screw',''),('s_m3x20','M3×20 screw',''),('s_m3x25','M3×25 screw',''),
 ('n_m3','M3 lock nut with nylon ring','DIN 985'),('w_m3','M3 large washer, 9 mm across','DIN 9021, or the printed ones from plate 10'),('w_m4','M4 washer, metal, 9 mm across','')]
OWN={}   # which part's section shows each piece of hardware
for s in S:
    for q in s['steps']:
        for k in q['hw']: OWN.setdefault(k,[]).append(s['id'])
