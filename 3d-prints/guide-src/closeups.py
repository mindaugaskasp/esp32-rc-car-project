# the steering section's steps, each with its own close-up. Run by parts.py, after the steering's own drawing
CB=add(CH,(0,215,80)); HB=add(CH,(0,215,90))     # where the loose links and the loose hub are shown
def L_(p,lab=None,ex=None,steps=None,c=None): return dict(p,lab=lab,ex=list(ex or (0,0,0)),steps=steps,c=c or p['c'])
def mv(R,v): return [sum(R[i][j]*v[j] for j in range(3)) for i in range(3)]
def mm(A,B): return [[sum(A[i][k]*B[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
SHA=[[1,0,0],[0,0,-1],[0,1,0]]; SHB=[[1,0,0],[0,0,1],[0,-1,0]]; SHC='#ffd43b'      # shims in yellow, so they can be seen
def shim(link,end,out=0): # a shim at one end of a placed link, moved out along it
    v=(3.2,-12.97-out,5) if end=='a' else (-3.2,12.97+out,5); return P('st_shims',SHC,add(link['t'],mv(link['r'],v)),r=mm(link['r'],SHA if end=='a' else SHB))
def along(link,d): return [d*link['r'][i][1] for i in range(3)]
_new=[]
UA=[[0,0,-1],[1,0,0],[0,-1,0]]; UB=[[0,0,-1],[-1,0,0],[0,1,0]]     # a ball end standing on edge, at either end of a link that lies flat
# 0: one link, taken apart
_new+=[L_(P('st_link_right',O,(0,0,0)),'link',steps=[0]),
 L_(P('st_shims',SHC,(3.2,-12.97,5),r=SHA),'shim',(0,-9,0),[0]),L_(P('st_shims',SHC,(-3.2,12.97,5),r=SHB),'shim',(0,9,0),[0]),
 L_(P('sx_ends',AL,(3.2,-28.97,5),r=UA),'metal ball end',(0,-17,0),[0]),L_(P('sx_ends',AL,(-3.2,28.97,5),r=UB),'metal ball end',(0,17,0),[0])]
# 1: all three finished
for x,lab in((-30,'wheel link'),(0,'wheel link'),(30,'servo link')):
    _new+=[L_(P('st_link_right',O,(x,0,0)),lab,steps=[1])]+[L_(P('st_shims',SHC,(x+3.2,-12.97,5),r=SHA),steps=[1]),L_(P('st_shims',SHC,(x-3.2,12.97,5),r=SHB),steps=[1]),
      L_(P('sx_ends',AL,(x-3.2,28.97,5),r=UB if x<30 else BE(0,-1)),'lies flat' if x==30 else None,steps=[1]),L_(P('sx_ends',AL,(x+3.2,-28.97,5),r=UA),'on edge' if x==30 else None,steps=[1])]
# 2 and 3: posts with the bar, and bearings, as before
_new+=[dict(p,steps=[2]) for p in _st if p['steps'] and 1 in p['steps'] and 3 not in p['steps']]+[dict(p,steps=[2]) for p in _st if p['steps']==[1,3,4]]+[dict(p,steps=[3],lab={'sx_small':'small bearing','st_ring_right':'thin ring','sx_big':'big bearing','sx_axle':'wheel axle','st_hub_right':'right hub'}.get(p['m'])) for p in _st if p['steps']==[2]]
# 4 to 7: the joints on the car's right side, close up
WL=LK((SB[0],SB[1],19),(SC[0],SC[1],KZ+6.3),(0,1,0),(0,0,1),(0,0,1)); SV=LK(SA,ST,(1,0,0),(1,0,0),(0,0,1)); BASE=[p for p in _st if p['steps']==[1,3,4]]
post=lambda **k: L_(P('st_post_right',O,(40,98,29)),**k); hub=lambda **k: L_(P('st_hub_right',O,(105.5,150,18.7)),**k); bar=P('st_bar',O,(0,112.5,35)); base=[p for p in BASE if p['m']=='sx_base']
_new+=[post(lab='right post, front arm',steps=[4]),L_(bar,steps=[4])]+[L_(p,steps=[4]) for p in base]+[L_(WL[0],None,(0,0,-20),[4]),L_(WL[1],'ball end goes under the arm',(0,0,-20),[4]),L_(WL[2],None,(0,0,-20),[4]),L_(shim(WL[0],'a'),None,(0,0,-20),[4]),L_(shim(WL[0],'b'),None,(0,0,-20),[4])]
_new+=[hub(lab='hub, its raised collar on top',steps=[5]),L_(WL[0],'wheel link',(0,0,18),[5]),L_(WL[1],None,(0,0,18),[5]),L_(WL[2],'ball end goes on the collar',(0,0,18),[5]),L_(shim(WL[0],'a'),None,(0,0,18),[5]),L_(shim(WL[0],'b'),'shim',(0,0,18),[5])]
_new+=[post(lab='right post, outer arm',steps=[6]),L_(bar,steps=[6])]+[L_(p,steps=[6]) for p in BASE if p['m'] in('sx_base','sx_servo')]+[L_(next(p for p in BASE if p['m']=='sx_servo_arm'),"servo's arm",(9,0,0),[6])]
_new+=[L_(q,l,(0,0,17),[6]) for q,l in((SV[0],'servo link'),(SV[1],None),(SV[2],None),(shim(SV[0],'a'),None),(shim(SV[0],'b'),None))]
_new+=[L_(P('sx_spacers','#74c0fc',(SS[0],SS[1],35)),'spacer, 1.5 mm',(0,0,8),[6]),L_(P('sx_spacers','#74c0fc',(64.2,ST[1],ST[2]),r=[[0,0,-1],[1,0,0],[0,-1,0]]),'spacer, 1.5 mm',(5,0,8),[6])]
_new+=[hub(lab='hub',steps=[7]),L_(P('sx_wheel','#aab2ba',(105.5,150,18.7),g=1),steps=[7]),L_(WL[2],None,steps=[7]),L_(WL[0],'wheel link',along(WL[0],-24),[7]),L_(WL[1],None,along(WL[0],-24),[7]),L_(shim(WL[0],'a'),None,along(WL[0],-24),[7]),
 L_(shim(WL[0],'b'),'shim',along(WL[0],-15),[7]),L_(shim(WL[0],'b',.5),'extra shim: makes the link longer',along(WL[0],-6),[7],'#ff922b')]
_s=next(s for s in S if s['id']=='steering'); _o=_s['steps']; _s['parts']=_new
_s['steps']=[
 st('Build a link','Make three of these; they are all the same. Push an M3×16 cap screw into the wide bore at one end, tip first, until its tip comes out of the small hole at the other end. Put one shim over the tip: that is the thin 0.5 mm ring from plate 15. Put a tiny drop of threadlocker inside the ball end’s thread, and keep it off the plastic. Hold the ball end and tighten the screw with a 2.5 mm hex key through the wide bore, until the ball end sits hard against the shim. Do the other end the same way.',['sl_scr1','sl_scr2'],(-62,34),fit=dict(c=[0,0,5],r=54),warn='The ball ends must not wobble or turn on the finished link. Use cap screws, because other heads can’t be reached or gripped.'),
 st('Tell the three links apart','The two wheel links have both ball ends lying flat. On the servo link, one ball end stands a quarter turn over, because the servo’s arm stands upright. Loosen that screw, turn the ball end, and tighten it again. The balls’ middles should be 58 mm apart on all three.',[],(-62,44),fit=dict(c=[0,0,5],r=56)),
 _o[1],_o[2],
 st('Join each wheel link to its post','The ball end goes under the post’s front arm, against the small cone. An M3×20 screw goes up from below, through the ball end and the arm, into a lock nut on top. The left side is the mirror image.',['st_arm','st_armn'],(-28,10),fit=dict(c=[62,122,18],r=50),warn='Tighten until the ball can’t slide on its screw. The link must still tilt and turn freely.'),
 st('Join each wheel link to its hub','The other ball end lies on the raised collar of the hub’s arm, behind the wheel. An M3×16 screw goes down through the ball end into the collar and cuts its own thread. There is no nut and no spacer here. The left side is the mirror image.',['st_hub'],(-52,24),fit=dict(c=[92,134,30],r=42),warn='Stop when the screw is snug. More force strips the plastic thread.'),
 st('Join the servo link','First take the arm off the servo and put it back one tooth further to the rear. The spacers are the 1.5 mm thick rings from plate 13. On the right post’s outer arm go a spacer, then the ball end that lies flat, then an M3×20 screw from above into a lock nut below. At the servo, an M3×16 screw goes through the upright ball end, a spacer and the servo’s arm, into a lock nut behind the arm. The old plastic balls aren’t used anywhere.',['st_srv','st_srvn','st_horn','st_hornn'],(-38,28),fit=dict(c=[56,60,38],r=68),warn='Turn the wheels fully both ways and lift each wheel all the way up and down by hand. Nothing may touch or bind before you use the servo.'),
 st('Set the wheels straight with the shims','Lift the front wheels and let the remote hold the servo in the middle. Look at each wheel from above. If its rear edge points inward, the link is too short: add a shim. If its rear edge points outward, the link is too long: take a shim out. Undo the screw at the hub’s end of the link, change the shim, and tighten it again. Each shim turns the wheel by about 1.2°.',[],(-52,30),fit=dict(c=[88,134,22],r=50),warn='Keep at least 6 mm of the screw inside the ball end, so never use more than two shims at one end.'),
 st('Set the servo’s travel','Open Servo Alignment on the remote. Set the middle first, then the left and right travel in small steps. Stop before anything touches or the servo hums. The inside wheel can reach about 25° to 28°. Stop earlier if its rim gets close to the lower suspension arm.',[],(-52,30),fit=dict(c=[4,100,24],r=118))]
_new+=[dict(p,steps=[8],ex=[0,0,0]) for p in _st if p['steps'] and 3 in p['steps']]
_s['steps'][0]['at']=_s['steps'][1]['at']=CB; _s['steps'][3]['at']=HB
# ---- the whole steering builds up: an overview, the hubs on their suspension arms, and every fitted part stays
KY=152.8; ARM='#8f98a3'
def rx(a,m=1): a=math.radians(a); return [[m*math.cos(a),0,-math.sin(a)],[0,m,0],[m*math.sin(a),0,math.cos(a)]]     # turned about the car's length; m=-1 also faces it the other way
def side(s):
    k=[]
    for m,z,zb,L in(('arm_up',45,KZ+24.75,83),('arm_low',-5,KZ-24.75,85)):
        a=math.degrees(math.asin((zb-z)/L)); k.append(P(m,ARM,(s*21,KY-(2.5*s if m=='arm_low' else 0),z),r=[[s*math.cos(math.radians(a)),0,-s*math.sin(math.radians(a))],[0,s,0],[math.sin(math.radians(a)),0,math.cos(math.radians(a))]]))
        k.append(P('arm_ball','#5b636d',(s*HX,KY,zb)))
    return k
def hubs(s,rim=False):
    H=[P('st_hub_right' if s>0 else 'st_hub_left',O,(s*HX,KY,KZ))]; Q=AX if s>0 else [[0,0,-1],[-1,0,0],[0,1,0]]
    for m,c,x in(('sx_small',AL,2.5),('st_ring_right',O,0),('sx_big',AL,-4)): H.append(P(m,c,(s*(HX+x),KY,KZ),r=Q))
    H.append(P('sx_axle','#8a8f97',(s*HX,KY,KZ),r=None if s>0 else [[-1,0,0],[0,-1,0],[0,0,1]])); return H
def wheels(): return [P('sx_wheel','#aab2ba',(HX,KY,KZ),g=1),P('sx_wheel','#aab2ba',(-HX,KY,KZ),g=1,r=[[-1,0,0],[0,-1,0],[0,0,1]])]
WR=LK((SB[0],SB[1],19),(HX,KY-23.5,KZ+6.3),(0,1,0),(0,0,1),(0,0,1)); WL_=LK((-SB[0],SB[1],19),(-HX,KY-23.5,KZ+6.3),(0,-1,0),(0,0,1),(0,0,1))
DNR=[[1,0,0],[0,-1,0],[0,0,-1]]; cone=lambda x,y,z,dn=0: P('sx_spacers','#74c0fc',(x,y,z),r=DNR if dn else None)
PU=lambda s: cone(s*SB[0],SB[1],23.5,1); PD=lambda s: cone(s*SB[0],SB[1],14.5); HD=lambda s: cone(s*HX,KY-23.5,KZ+1.8); HU=lambda s: cone(s*HX,KY-23.5,KZ+10.8,1)
SPP=[f(s) for s in(1,-1) for f in(PU,PD)]; SPH=[f(s) for s in(1,-1) for f in(HD,HU)]
wl=lambda W:[*W,shim(W[0],'a'),shim(W[0],'b')]; sv=[*SV,shim(SV[0],'a'),shim(SV[0],'b'),P('sx_spacers','#74c0fc',(SS[0],SS[1],35)),P('sx_spacers','#74c0fc',(64.2,ST[1],ST[2]),r=[[0,0,-1],[1,0,0],[0,-1,0]])]
posts=[P('st_post_right',O,(40,98,29)),P('st_post_left',O,(-40,98,29)),P('st_bar',O,(0,112.5,35))]; own=[p for p in BASE if p['m'] in('sx_base','sx_servo','sx_servo_arm')]+[P('sx_top',G,(0,0,0))]
arms=side(1)+side(-1); IDX={0:1,1:2,2:3,3:4,4:6,5:7,6:8,7:9,8:10}
def at(L,steps,ex=None,lab=None,sw=None): return [dict(p,steps=steps,ex=list(ex or (0,0,0)),lab=lab if i==0 else None,sw=sw) for i,p in enumerate(L)]
_new=[dict(p,steps=[IDX[i] for i in p['steps']]) for p in _new if p['steps'] and p['steps'][0] in(0,1,2,3,7)]
# overview, apart and then together
_new+=at(own,[0])+at(arms[:1],[0],lab='suspension arm')+at(arms[1:],[0])+at(posts[:1],[0],(0,0,34),'post')+at(posts[1:2],[0],(0,0,34),'post')+at(posts[2:],[0],(0,0,62),'bar')
_new+=at(wl(WR),[0],(14,0,34),'wheel link')+at(wl(WL_)+SPP[2:]+SPH[2:],[0],(-14,0,34),'wheel link')+at(SPP[:2]+SPH[:2],[0],(14,0,34))+at(sv,[0],(0,0,46),'servo link')+at(hubs(1),[0],(46,0,0),'hub')+at(hubs(-1),[0],(-46,0,0),'hub')
# the hubs go on the arms
_new+=at(own+posts,[5])+at(arms[:1],[5],lab='upper arm')+at(arms[1:2],[5])+at(arms[2:3],[5],lab='lower arm')+at(arms[3:],[5])+at(hubs(1),[5],(44,0,0),'hub with its bearings')+at(hubs(-1),[5],(-44,0,0))
# links under the posts
_new+=at(own,[6])+at(posts[:1],[6],lab='right post, front arm')+at(posts[1:],[6])+at(arms+hubs(1)+hubs(-1),[6])+at(wl(WR),[6],(0,0,-24),'wheel link')+at(wl(WL_),[6],(0,0,-24))
_new+=at([PU(1)],[6],(0,0,-9),'spacer')+at([PU(-1)],[6],(0,0,-9))+at([PD(1)],[6],(0,0,-38),'spacer')+at([PD(-1)],[6],(0,0,-38))
# links on the hubs: each swings down from its post
_new+=at(own+posts+arms,[7])+at(hubs(1),[7],lab='hub’s arm, collar on top')+at(hubs(-1),[7])+at(wl(WR),[7],None,'wheel link',[[SB[0],SB[1],19],[0,-1,0],24])+at(wl(WL_),[7],None,None,[[-SB[0],SB[1],19],[0,1,0],24])
_new+=at(SPP,[7])+at([HD(1)],[7],(0,0,8),'spacer')+at([HD(-1)],[7],(0,0,8))+at([HU(1)],[7],(0,0,46),'spacer')+at([HU(-1)],[7],(0,0,46))
# servo link
_new+=at(SPP+SPH,[8,10])
_new+=at([p for p in own if p['m']!='sx_servo_arm']+arms+hubs(1)+hubs(-1)+wl(WR)+wl(WL_),[8])+at(posts[:1],[8],lab='right post, outer arm')+at(posts[1:],[8])+at([p for p in own if p['m']=='sx_servo_arm'],[8],(9,0,0),'servo’s arm')
_new+=at(sv[:5],[8],(0,0,17),'servo link')+at(sv[5:6],[8],(0,0,8),'spacer, 1.5 mm')+at(sv[6:],[8],(5,0,8),'spacer, 1.5 mm')
# straightening: the rest stays, only the right link opens
_new=[p for p in _new if not(9 in p['steps'] and p['m'] in('st_hub_right','sx_wheel'))]; _new=[dict(p,t=[p['t'][0],p['t'][1],p['t'][2]]) for p in _new]
_new=[p for p in _new if 9 not in p['steps']]; d_=lambda v:along(WR[0],v)
_new+=at(own+posts+arms+hubs(-1)+wl(WL_)+sv+SPP[2:]+SPH,[9])+at(hubs(1),[9],lab='hub')+at(wheels(),[9])+at(WR[2:],[9])+at([WR[0],WR[1],shim(WR[0],'a')]+SPP[:2],[9],d_(-26),'wheel link')+at([shim(WR[0],'b')],[9],d_(-16),'shim')+at([dict(shim(WR[0],'b',.5),c='#ff922b')],[9],d_(-7),'extra shim')
_new+=at(own+posts+arms+hubs(1)+hubs(-1)+wl(WR)+wl(WL_)+sv+wheels(),[10])
_s['parts']=_new; q=_s['steps']
q.insert(0,st('','',[],(-58,36),fit=dict(c=[0,120,26],r=146))); q.insert(5,st('','',['st_king','st_king2'],(-40,20),fit=dict(c=[92,146,20],r=66)))
q[6].update(fit=dict(c=[66,124,18],r=50),old=['st_bar','st_king','st_king2']); q[7].update(hw=['st_hub'],cam=[-56,24],fit=dict(c=[86,130,30],r=52),old=['st_bar','st_king','st_king2','st_arm','st_armn'])
_all=['st_bar','st_king','st_king2','st_arm','st_armn','st_hub']; q[8].update(old=_all); q[9].update(old=_all,fit=dict(c=[84,136,22],r=54)); q[10].update(old=_all+['st_srv','st_srvn','st_horn','st_hornn'],fit=dict(c=[0,120,22],r=128)); q[5].update(old=['st_bar'])
ARMS=arms
_g=next(s for s in S if s['id']=='gear') if any(s['id']=='gear' for s in S) else None
if _g: _g['parts']+=at([a for a in arms if a['m']=='arm_up'],[1],lab='upper arm')
STEER=posts+hubs(1)+hubs(-1)+wl(WR)+wl(WL_)+sv

exec(open('steer3.py').read())
