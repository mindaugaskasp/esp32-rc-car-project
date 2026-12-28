# One list of all hardware, in each part's own axes. Drawings, text and checks all use it.
import json
X,Y,Z=(1,0,0),(0,1,0),(0,0,1); neg=lambda v: tuple(-a for a in v)
UP,DN=Z,neg(Z)
# positions worked out from the part files
IN_X=25.4/2*1.003+.3; END=62.74/2*1.003+.3; Y0=-END-1.5-.6; Y1=62.74/2+17.2
SX=IN_X+1.6-4.3-2.3; T0=Y0-1.6-3.4-3.8-4.3; T1=Y1+1.6+3.4+3.8+4.3
BOSS=29.4-4.2+.35; LUG=29.4-4.2+.4+6
BOXY=234.5-(T1+4.3+2.3); TOP=12.6; ESCY=58.5
CH=(0,119,-50)   # the car's axes (top of the frame) seen from the brace
MX=27.65         # motor's shaft from the car's middle
H={}
def hw(k,typ,pos,d,out=None,frm=None,lab=None,**x): H[k]=dict(typ=typ,pos=[tuple(round(c,3) for c in p) for p in pos],dir=d,out=out,frm=frm,lab=lab,**x)
# brace
hw('br_ins_box','i_m4',[(-SX,BOXY+T0,TOP),(SX,BOXY+T1,TOP)],DN,lab='M4 insert')
hw('br_ins_esc','i_m4',[(-8,ESCY-18,TOP),(8,ESCY+18,TOP)],DN,lab='M4 insert')
hw('br_bolt_m','s_m3x16',[(x,y,9.6) for x in(-10,10) for y in(5,15)],DN,lab='4 × M3×16')
hw('br_bolt_s','s_m3x16',[(x,y,9.6) for x in(-10,10) for y in(249,259)],DN,lab='4 × M3×16')
# box
hw('bx_ins','i_m3',[(0,Y1+6.4,BOSS),(0,Y0-6.4,BOSS)],DN,lab='M3 insert')
hw('bx_scr','s_m4x12',[(-SX,T0,4),(SX,T1,4)],DN,lab='M4×12')
# lid
hw('ld_scr','s_m3x12',[(0,Y1+6.4,LUG),(0,Y0-6.4,LUG)],DN,lab='M3×12')
# ESC holder
hw('es_scr','s_m4x12',[(-8,-18,5),(8,18,5)],DN,lab='M4×12')
# rail
hw('ra_ins_low','i_m3',[(-55,y,0) for y in(-67,-17,23,73)],UP,lab='M3 insert')
hw('ra_ins_top','i_m3',[(-70.5,y,37.6) for y in(48,-42)],DN,lab='M3 insert')
hw('ra_nut','n_m3',[(-41.5,-74.6,19)],UP,frm=neg(Y),out=22,lab='lock nut')
hw('ra_post','s_m3x20',[(-41.5,-74.6,3.3)],UP,lab='M3×20')
hw('ra_edge','s_m3x12',[(-72,y,-7) for y in(-44,6,20,65)],UP,lab='M3×12')
hw('ra_floor','s_m3x16',[(-55,y,-10) for y in(-67,-17,23,73)],UP,lab='M3×16')
hw('ra_cover','s_m3x12',[(-78.1,y,5.4) for y in(-53,-12,28,56)],X,lab='M3×12')
# battery frame
hw('fr_scr','s_m3x12',[(-70.5,48,6.2),(-70.5,-42,6.2)],DN,lab='M3×12')
# motor mount
hw('mo_nut_rear','n_m3',[(-14.2,-78.5,4),(5,-78.5,4)],UP,frm=neg(Y),out=14,lab='lock nut')
hw('mo_nut_side','n_m3',[(-14.2,-43.5,4)],UP,frm=neg(X),out=18,lab='lock nut')
hw('mo_nut_low','n_m3',[(5,-43.5,3)],UP,frm=UP,out=20,lab='lock nut')
hw('mo_face','s_m3x8',[(-12.5,-79,25.5),(12.5,-79,25.5)],Y,lab='M3×8, into the motor')
hw('mo_slot20','s_m3x20',[(-14.2,-78.5,-11.6),(5,-78.5,-11.6),(-14.2,-43.5,-11.6)],UP,lab='M3×20')
hw('mo_slot18','s_m3x18',[(5,-43.5,-11.6)],UP,lab='M3×18, under the motor')
hw('mo_wash','w_m3',[(x,y,z) for x,y in((-14.2,-78.5),(5,-78.5),(-14.2,-43.5),(5,-43.5)) for z in(-10.8,-11.6)],UP,out=8,lab=None,name='8 large washers')
hw('mo_clamp','clamp',[(0,0,0)],UP,out=0,lab='2 cable ties',at=(6,-52,45))
# guard
hw('gu_nut','n_m3',[(72,-44,10.9),(72,6,10.9),(72,65,10.9),(55,-67,10.9),(55,-17,10.9)],UP,frm=UP,out=26,lab='lock nut')
hw('gu_adjnut','n_m3',[(61,-58.5,7)],neg(X),frm=UP,out=26,lab='lock nut')
hw('gu_adj','s_m3x25',[(68.65,-58.5,7)],neg(X),lab='M3×25, adjuster')
hw('gu_edge','s_m3x25',[(72,-44,-7),(72,6,-7),(72,65,-7)],UP,lab='M3×25')
hw('gu_floor','s_m3x25',[(55,-67,-10),(55,-17,-10)],UP,lab='M3×25')
# phone holder: the rail's own axes (the brace's motor end, on top of the brace), the holder upright
PZ=28; PY=6; HINGE=(0,PY,PZ); PW=78                     # pivot above the brace, and the phone's width as drawn
LOCK=(29,1.65); FOOT_TOP=11.6; KNOB_Z=12                # the hand screw, the top of the base's foot, the knob's underside
hw('ph_ins','i_m3',[(LOCK[0],LOCK[1],8.6)],DN,lab='M3 insert')
hw('ph_base','s_m3x25',[(x,y,5.4) for x in(-10,10) for y in(5,15)],DN,lab='4 × M3×25')
hw('ph_knut','n_m3',[(LOCK[0],LOCK[1],FOOT_TOP)],UP,frm=UP,out=14,lab='lock nut')
hw('ph_lock','s_m3x16',[(LOCK[0],LOCK[1],KNOB_Z+6.6)],DN,out=44,lab='M3×16')
hw('ph_jnut','n_m3',[(x,PY+4+5.7,PZ+65) for x in(-15,15)],neg(Y),frm=neg(Y),out=24,lab='lock nut')
hw('ph_jaw','s_m3x12',[(x,PY+12+5.5,PZ+65) for x in(-15,15)],neg(Y),lab='M3×12')
hw('ph_hin1','s_m3x16',[(19.1,PY,PZ),(19.1,PY,PZ+14)],neg(X),lab='M3×16')
hw('ph_hin2','s_m3x16',[(-19.1,PY,PZ),(-19.1,PY,PZ+14)],X,lab='M3×16')
hw('ph_hnut1','n_m3',[(7.4,PY,PZ),(7.4,PY,PZ+14)],neg(X),frm=neg(X),out=5,lab='lock nut')
hw('ph_hnut2','n_m3',[(-7.4,PY,PZ),(-7.4,PY,PZ+14)],X,frm=X,out=5,lab=None,name='lock nuts')
# steering. The links in their own axes, side by side, then the rest in the car's axes
import math
SB=(40+28*math.sin(math.radians(11.5)),98+28*math.cos(math.radians(11.5))); HX=102.4; KZ=-.8; SC=(HX,129.3); SS=(40+21*math.cos(math.radians(25)),98-21*math.sin(math.radians(25)))
hw('sl_scr1','s_m3x16',[(x+3.2,-3.97,5) for x in(-34,0,34)],neg(Y),out=30,lab='M3×16')
hw('sl_scr2','s_m3x16',[(x-3.2,3.97,5) for x in(-34,0,34)],Y,out=30,lab='M3×16')
hw('st_bar','s_m3x12',[(x,112.5,40.6) for x in(-40,40)],DN,out=62,lab='M3×12')
hw('st_arm','s_m3x25',[(s*SB[0],SB[1],14.5) for s in(-1,1)],UP,lab='M3×25')
hw('st_armn','n_m3',[(s*SB[0],SB[1],35) for s in(-1,1)],UP,frm=UP,out=14,lab='lock nut')
hw('st_hub','s_m3x16',[(s*SC[0],SC[1],KZ+10.8) for s in(-1,1)],DN,lab='M3×16, into the hub')
hw('st_srv','s_m3x20',[(SS[0],SS[1],42.5)],DN,lab='M3×20')
hw('st_srvn','n_m3',[(SS[0],SS[1],29)],DN,frm=DN,out=12,lab='lock nut')
hw('st_horn','s_m3x16',[(56.7,32.4-24*math.sin(math.radians(3.1)),10+24*math.cos(math.radians(3.1)))],(1,0,0),lab='M3×16')
hw('st_hornn','n_m3',[(67.2,32.4-24*math.sin(math.radians(3.1)),10+24*math.cos(math.radians(3.1)))],(1,0,0),frm=(1,0,0),out=14,lab='lock nut')
hw('ge_front','s_m4x20',[(x,153+20.3,45) for x in(-21,21)],neg(Y),out=34,lab='M4×20')
hw('ge_rear','s_m4x20',[(x,153-20.3,45) for x in(-21,21)],Y,out=34,lab='M4×20')
# what a picture shows once, though the car has it on both sides or on every link
hw('sl_scr1','s_m3x16',[(3.2,-3.97,5)],neg(Y),out=30,lab='M3×16',n=3); hw('sl_scr2','s_m3x16',[(-3.2,3.97,5)],Y,out=30,lab='M3×16',n=3)
hw('st_arm','s_m3x25',[(SB[0],SB[1],14.5)],UP,out=44,lab='M3×25 from below',n=2); hw('st_armn','n_m3',[(SB[0],SB[1],35)],UP,frm=UP,out=14,lab='lock nut on top',n=2)
hw('st_hub','s_m3x16',[(SC[0],SC[1],KZ+10.8)],DN,out=38,lab='M3×16 from above',n=2)
hw('st_srv','s_m3x20',[(SS[0],SS[1],42.5)],DN,out=42,lab='M3×20'); hw('st_horn','s_m3x16',[(56.7,32.4-24*math.sin(math.radians(3.1)),10+24*math.cos(math.radians(3.1)))],(1,0,0),out=30,lab='M3×16')
# the steering's screws on both sides, with a label only on the right
hw('st_arm','s_m3x25',[(s*SB[0],SB[1],14.5) for s in(1,-1)],UP,out=46,lab='M3×25 from below',first=1); hw('st_armn','n_m3',[(s*SB[0],SB[1],35) for s in(1,-1)],UP,frm=UP,out=14,lab='lock nut on top',first=1)
hw('st_hub','s_m3x16',[(s*SC[0],SC[1],KZ+10.8) for s in(1,-1)],DN,out=44,lab='M3×16 from above',first=1)
hw('st_king','s_m3x16',[(HX,152.8,KZ+28.8),(-HX,152.8,KZ+28.8)],DN,out=26,lab='old screw',first=1,n=0); hw('st_king2','s_m3x16',[(HX,152.8,KZ-28.8),(-HX,152.8,KZ-28.8)],UP,out=26,lab='old screw',first=1,n=0)
# bumper: washer and screw drop into the open cell, then go in from the front
hw('bu_wash','w_m4',[(x,190.2,15) for x in(-20,20)],Y,frm=UP,out=30,lab='M4 washer')
hw('bu_scr','s_m4x16',[(x,191,15) for x in(-20,20)],neg(Y),frm=UP,out=44,lab='M4×16')
# V snow shovel: the same two holes as the bumper. Each screw carries a printed knob
hw('sv_wash','w_m4',[(x,190.2,15) for x in(-20,20)],Y,frm=UP,out=44,lab='M4 washer')
hw('sv_scr','s_m4x16',[(x,191,15) for x in(-20,20)],neg(Y),frm=UP,out=44,lab='M4×16')
# snow plow, in the bumper's place. The swivel and the push frame share one origin, the hinge: (0, 233.6, -35.8) with the blade straight
hw('pl_ins','i_m3',[(x,252.756,-26.5) for x in(-25.973,25.973)],DN,lab='M3 insert')
hw('pl_ton','s_m3x20',[(x,304.6,-32.6) for x in(-105,-15,15,105)],DN,out=34,lab='M3×20')
hw('pl_tonn','n_m3',[(x,304.6,-46) for x in(-105,-15,15,105)],DN,frm=DN,out=14,lab='lock nut')
hw('pl_hin1','s_m3x20',[(39.3,233.6,-35.8)],neg(X),out=34,lab='M3×20'); hw('pl_hin2','s_m3x20',[(-39.3,233.6,-35.8)],X,out=34,lab='M3×20')
hw('pl_hnut1','n_m3',[(25.9,233.6,-35.8)],neg(X),frm=neg(X),out=7,lab='lock nut'); hw('pl_hnut2','n_m3',[(-25.9,233.6,-35.8)],X,frm=X,out=7,lab=None,name='lock nuts')
hw('pl_wash','w_m4',[(x,190.2,15) for x in(-20,20)],Y,frm=Y,out=30,lab='M4 washer')
hw('pl_scr','s_m4x16',[(x,191,15) for x in(-20,20)],neg(Y),out=44,lab='M4×16')
hw('pl_ang','s_m3x12',[(x,214.444,-16.3) for x in(-25.973,25.973)],DN,out=30,lab='M3×12')
# the same two screws again, in the two holes on the car's left
hw('pl_ang_r','s_m3x12',[(-25.973,214.444,-16.3),(-73.051,236.398,-16.3)],DN,out=30,lab='M3×12',n=0)
# the height screw hangs in the swivel's tab by its head, and its lock nut slides into the push frame's slot from the blade's side. Drawn with the head touching the tab
hw('pl_hnut','n_m3',[(0,247.6,-34.65)],DN,frm=Y,out=16,lab='lock nut')
hw('pl_hscr','s_m3x20',[(0,247.6,-21.3)],DN,out=34,lab='M3×20')
# the same screw again, with the blade turned to the car's right
hw('pl_hscr_r','s_m3x20',[(-35.5,255.47,-21.3)],DN,out=0,lab='height screw',n=0)
hw('sp_wash','w_m4',[(x,-164.2,15) for x in(-20,20)],neg(Y),out=30,lab='M4 washer')
hw('sp_scr','s_m4x16',[(x,-165,15) for x in(-20,20)],Y,out=44,lab='M4×16')
LEN={'s_m3x8':8,'s_m3x12':12,'s_m3x16':16,'s_m3x18':18,'s_m3x20':20,'s_m3x25':25,'s_m3x25cap':25,'s_m4x12':12,'s_m4x20':20,'s_m4x16':16,'w_m4':.8,'i_m3':5.7,'i_m4':8.1,'n_m3':4,'w_m3':.8,'clamp':0}
if __name__=='__main__':
    import collections; c=collections.Counter()
    for k,h in H.items(): c[h['typ']]+=len(h['pos'])
    print(dict(c)); print(dict(SX=SX,T0=T0,T1=T1,BOXY=BOXY,Y0=Y0,Y1=Y1,BOSS=BOSS,LUG=LUG))
