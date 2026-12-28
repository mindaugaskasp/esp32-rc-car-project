# the steering as printed: leaning screws right through, one-piece links with their balls printed in place, no shims and no hub rings. Runs after closeups.py and replaces its steering scene
from math import sin,cos,radians,degrees,sqrt,asin
V=lambda a,b,k=1.:[p+q*k for p,q in zip(a,b)]; cr=lambda a,b:[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]; nm=lambda v:[q/sqrt(sum(p*p for p in v)) for q in v]; dt=lambda a,b:sum(p*q for p,q in zip(a,b))
PIN=23.5; NP=lambda s:[s*sin(radians(10)),0,cos(radians(10))]; NH=lambda s:[s*sin(radians(12)),0,cos(radians(12))]; NEG=lambda v:[-q for q in v]
BA=lambda s:[s*SB[0],SB[1],19.]; BB=lambda s:[s*HX,KY-PIN,KZ+6.3]
def ZR(n):      # turns a part's own +z to point along n
    n=nm(n); x=nm(cr([0,1,0],n)) if abs(n[1])<.99 else [1,0,0]; y=cr(n,x); return [[x[i],y[i],n[i]] for i in range(3)]
SPC='#74c0fc'; TIE='#343a40'; cone3=lambda p,n: P('sx_spacers',SPC,p,r=ZR(n))
BALL='#ffe066'; RUN=sqrt(58.3**2-5.5**2)
def fr3(A,B,z): u=nm(V(B,A,-1)); w=nm(V(z,u,-dt(z,u))); x=cr(u,w); return [[x[i],u[i],w[i]] for i in range(3)]
def LK(m,a,za,b,A,B,w):      # a one-piece link: its own points a and b go to A and B, and its own direction za lies near w
    Fp,Fw=fr3(a,b,za),fr3(A,B,w); R=[[sum(Fw[i][k]*Fp[j][k] for k in range(3)) for j in range(3)] for i in range(3)]
    assert abs(sqrt(sum((p-q)**2 for p,q in zip(A,B)))-sqrt(sum((p-q)**2 for p,q in zip(a,b))))<.35,(m,A,B)
    return [P(m,O,V(A,[dt(R[i],a) for i in range(3)],-1),r=R)]
def ball2(p,n): return [P('st_half_ball',BALL,p,r=ZR(n)),P('st_half_ball',BALL,p,r=ZR(NEG(n)))]     # a loose ball: two halves, wide sides together
ball_in=lambda K,p: [P('st_ball_in',BALL,p,r=K[0]['r'])]     # a ball printed inside its link's eye: it sits as its link does
tall3=lambda p,n: P('st_spacer_tall','#1c7ed6',p,r=ZR(n))     # the tall spacer goes on the side of a printed ball that lay on the bed
WA,WB=[0,-29.15,2.5],[0,29.15,2.5]; SLA,SLB=[0,-RUN/2,2.5],[0,RUN/2,8]
LR,LL=[LK('st_wheel_link',WA,[0,0,1],WB,BA(s),BB(s),V(NP(s),NH(s))) for s in(1,-1)]; LS=LK('st_servo_link',SLA,[0,0,-1],SLB,list(SA),list(ST),[0,0,1])
BP3=ball_in(LR,BA(1))+ball_in(LL,BA(-1)); BH3=ball_in(LR,BB(1))+ball_in(LL,BB(-1)); BS,BT=ball_in(LS,list(SA)),ball2(list(ST),[1,0,0])
print('servo link: its upright eye points along',[round(LS[0]['r'][i][0],2) for i in range(3)],' wheel link top',[round(LR[0]['r'][i][2],2) for i in range(3)])
CS=[cone3((SS[0],SS[1],35),[0,0,1]),cone3((64.2,ST[1],ST[2]),[-1,0,0])]
pu,pd=(lambda s:cone3(V(BA(s),NP(s),4.5),NEG(NP(s)))),(lambda s:tall3(V(BA(s),NP(s),-4.5),NP(s))); hu,hd=(lambda s:cone3(V(BB(s),NH(s),4.5),NEG(NH(s)))),(lambda s:tall3(V(BB(s),NH(s),-4.5),NH(s)))
SP3=[f(s) for s in(1,-1) for f in(pu,pd)]; SH3=[f(s) for s in(1,-1) for f in(hd,hu)]
def hubs(s):
    H=[P('st_hub_right' if s>0 else 'st_hub_left',O,(s*HX,KY,KZ))]; Q=AX if s>0 else [[0,0,-1],[-1,0,0],[0,1,0]]
    for m,c,x in(('sx_small',AL,2.5),('sx_big',AL,-1.5)): H.append(P(m,c,(s*(HX+x),KY,KZ),r=Q))
    return H+[P('sx_axle','#8a8f97',(s*HX,KY,KZ),r=None if s>0 else [[-1,0,0],[0,-1,0],[0,0,1]])]
# hardware
rd=lambda v:tuple(round(q,4) for q in v)
hw('po_ins','i_m3',[(x,112.5,35) for x in(40,-40)],DN,out=30,lab='M3 insert',first=1)
for k in('sl_scr1','sl_scr2'): H.pop(k,None)
for s,e in((1,''),(-1,'L')):
    L=lambda t: t if s>0 else None
    hw('st_arm'+e,'s_m3x25',[rd(V(BA(s),NP(s),-4.5))],rd(NP(s)),out=46,lab=L('M3×25 from below')); hw('st_armn'+e,'n_m3',[rd(V(BA(s),NP(s),14.4))],rd(NP(s)),frm=rd(NP(s)),out=14,lab=L('lock nut in its pocket'))
    hw('st_hub'+e,'s_m3x25',[rd(V(BB(s),NH(s),4.5))],rd(NEG(NH(s))),out=50,lab=L('M3×25 from above')); hw('st_hubn'+e,'n_m3',[rd(V(BB(s),NH(s),-13.7))],rd(NEG(NH(s))),frm=rd(NEG(NH(s))),out=14,lab=L('lock nut in its pocket'))
hw('st_king','s_m3x16',[(HX,KY,KZ+28.8),(-HX,KY,KZ+28.8)],DN,out=26,lab='M3×16',first=1); hw('st_king2','s_m3x16',[(HX,KY,KZ-28.8),(-HX,KY,KZ-28.8)],UP,out=26,lab='M3×16',first=1)
ARMJ=['st_arm','st_armn','st_armL','st_armnL']; HUBJ=['st_hub','st_hubn','st_hubL','st_hubnL']; SRVJ=['st_srv','st_srvn','st_horn','st_hornn']; KING=['st_king','st_king2']
J=[]
def pu_(L,i,ex=None,l=None): J.extend(at(L,[i],ex,l))
# 0 overview
pu_(own,0); pu_(arms[:1],0,l='suspension arm'); pu_(arms[1:],0); pu_(posts[:1],0,(0,0,34),'post'); pu_(posts[1:2],0,(0,0,34),'post'); pu_(posts[2:],0,(0,0,62),'bar')
pu_(LR+BP3[:1]+BH3[:1]+SP3[:2]+SH3[:2],0,(14,0,34),'wheel link'); pu_(LL+BP3[1:]+BH3[1:]+SP3[2:]+SH3[2:],0,(-14,0,34),'wheel link'); pu_(LS+BS+BT+CS,0,(0,0,46),'servo link'); pu_(hubs(1),0,(46,0,0),'hub'); pu_(hubs(-1),0,(-46,0,0),'hub')
# 1 on the bench: the printed balls are freed, and the servo link's upright eye gets its two halves
YA=[[1,0,0],[0,0,-1],[0,1,0]]; YB=[[1,0,0],[0,0,1],[0,-1,0]]; SX=18
J+=[dict(p,steps=[1]) for p in [dict(P('st_wheel_link',O,(-SX,0,-2.5)),lab='wheel link'),dict(P('st_ball_in',BALL,(-SX,-29.15,0)),lab='ball, printed in'),P('st_ball_in',BALL,(-SX,29.15,0)),
 dict(P('st_servo_link',O,(SX,0,-2.5)),lab='servo link'),P('st_ball_in',BALL,(SX,-RUN/2,0)),
 dict(P('st_half_ball',BALL,(SX,RUN/2,5.5),r=YA,ex=(-22,0,0)),lab='two halves on edge, wide sides together'),P('st_half_ball',BALL,(SX,RUN/2,5.5),r=YB,ex=(-22,0,0))]]
# 2 posts and bar, 3 bearings
nt=[p for p in own if p['m']!='sx_top']; pu_(nt,2); pu_(posts[:1],2,(0,0,16),'right post, two arms'); pu_(posts[1:2],2,(0,0,16),'left post'); pu_(posts[2:],2,(0,0,52),'bar')
J+=[dict(P('st_hub_right',O),steps=[3],lab='right hub')]+[dict(P(m,c,(x,0,0),r=r,ex=(e,0,0)),steps=[3],lab=l) for m,c,x,r,e,l in(('sx_small',AL,2.5,AX,-26,'small bearing'),('sx_big',AL,-1.5,AX,-40,'big bearing'),('sx_axle','#8a8f97',0,None,-60,'wheel axle'))]
# 4 hubs on the suspension arms
pu_(own+posts,4); pu_(arms[:1],4,l='upper arm'); pu_(arms[1:2],4); pu_(arms[2:3],4,l='lower arm'); pu_(arms[3:],4); pu_(hubs(1),4,(44,0,0),'hub with its bearings'); pu_(hubs(-1),4,(-44,0,0))
# 5 links under the posts
pu_(own,5); pu_(posts[:1],5,l='right post, front arm'); pu_(posts[1:],5); pu_(arms+hubs(1)+hubs(-1),5)
for s,K in((1,LR),(-1,LL)):
    n=NP(s); i=0 if s>0 else 2; pu_(K+BP3[i//2:i//2+1]+BH3[i//2:i//2+1],5,V([0,0,0],n,-24),'wheel link with its balls' if s>0 else None); pu_([SP3[i]],5,V([0,0,0],n,-9),'spacer' if s>0 else None); pu_([SP3[i+1]],5,V([0,0,0],n,-38),'tall spacer' if s>0 else None)
# 6 links on the hubs
pu_(own+posts+arms+SP3+BP3,6); pu_(hubs(1),6,l='hub’s arm, collar on top'); pu_(hubs(-1),6)
for s,K in((1,LR),(-1,LL)):
    n=NH(s); i=0 if s>0 else 2; J.extend(at(K+BH3[i//2:i//2+1],[6],None,'wheel link' if s>0 else None,[BA(s),[0,-s,0],24])); pu_([SH3[i]],6,V([0,0,0],n,8),'tall spacer' if s>0 else None); pu_([SH3[i+1]],6,V([0,0,0],n,42),'spacer' if s>0 else None)
# 7 servo link
pu_([p for p in own if p['m']!='sx_servo_arm']+arms+hubs(1)+hubs(-1)+LR+LL+SP3+SH3+BP3+BH3,7); pu_(posts[:1],7,l='right post, outer arm'); pu_(posts[1:],7); pu_([p for p in own if p['m']=='sx_servo_arm'],7,(9,0,0),'servo’s arm'); pu_(LS+BS+BT,7,(0,0,17),'servo link, plain side up'); pu_(CS[:1],7,(0,0,8),'spacer'); pu_(CS[1:],7,(5,0,8),'spacer')
ALLB=BP3+BH3+BS+BT
mm_=lambda A,B:[[sum(A[i][k]*B[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
pu_(own+posts+arms+hubs(1)+hubs(-1)+LR+LL+LS+CS+SP3+SH3+ALLB+wheels(),8)
_s['parts']=J; _s['plate']='11, 12, 13 and 18'
B0=dict(c=[0,12,0],r=30)
_s['steps']=[st('','',[],(-58,36),fit=dict(c=[0,120,26],r=146)),dict(st('','',[],(-50,36),fit=dict(c=[0,0,4],r=56)),at=CB),
 st('','',['po_ins','st_bar'],(-60,30),fit=dict(c=[0,108,52],r=78)),dict(st('','',[],(-140,24),fit=dict(c=[-22,0,0],r=50)),at=HB),st('','',KING,(-40,20),fit=dict(c=[92,146,20],r=66)),
 st('','',ARMJ,(-28,8),fit=dict(c=[64,124,16],r=52)),st('','',HUBJ,(-56,22),fit=dict(c=[86,130,20],r=56)),st('','',SRVJ,(-38,28),fit=dict(c=[56,60,38],r=68)),st('','',[],(-52,30),fit=dict(c=[0,120,22],r=128))]
_done=[]
for i,k in((2,['st_bar','po_ins']),(4,KING),(5,ARMJ),(6,HUBJ),(7,SRVJ),(8,[])): _s['steps'][i]['old']=[x for x in _done]; _done+=k
ARMS=arms; STEER=posts+hubs(1)+hubs(-1)+LR+LL+LS+CS+SP3+SH3+ALLB
# ---- how it moves: every group's place for each steering angle, worked out from the real pivots and link lengths
def Rz(a): c,s=cos(a),sin(a); return [[c,-s,0],[s,c,0],[0,0,1]]     # counterclockwise from above
def rig(R,C,D): return [R,[D[i]-dt(R[i],C) for i in range(3)]]       # turned by R, with point C going to D
def root(f,a,b):
    fa=f(a)
    for _ in range(50):
        m=(a+b)/2; fm=f(m); a,b,fa=(m,b,fm) if (fm>0)==(fa>0) else (a,m,fa)
    return (a+b)/2
dist=lambda a,b:sqrt(sum((p-q)**2 for p,q in zip(a,b))); basis=lambda u,z:(lambda w:[w and [cr(u,w)[i],u[i],w[i]][j] for i in range(3) for j in range(3)])(nm(V(z,u,-dt(z,u))))
def frame3(A,B,z): u=nm(V(B,A,-1)); w=nm(V(z,u,-dt(z,u))); x=cr(u,w); return [[x[i],u[i],w[i]] for i in range(3)]
tr=lambda M:[[M[j][i] for j in range(3)] for i in range(3)]
L0={s:dist(BA(s),BB(s)) for s in(1,-1)}; LS0=dist(SA,ST); MOVE={k:[] for k in('postR','postL','bar','linkR','linkL','linkS','hubR','hubL','horn','boneR','boneL')}; WT=[]
spin=lambda v,C,a:V(C,[dt(Rz(a)[i],V(v,C,-1)) for i in range(3)]); STEPS_=list(range(-20,21,2))
for a_ in STEPS_:
    t=radians(a_)      # the posts, counterclockwise from above. The hubs' arms point back, so the wheels then turn clockwise: to the right
    w_=[]
    for s,k in((1,'R'),(-1,'L')):
        C=[s*40,98,0]; Rt=Rz(t); MOVE['post'+k].append(rig(Rt,C,C)); A=spin(BA(s),C,t); K=[s*HX,KY,KZ]; w=root(lambda q:dist(A,spin(BB(s),K,q))-L0[s],-t-.35,-t+.35); w_.append(degrees(w)); MOVE['hub'+k].append(rig(Rz(w),K,K)); B=spin(BB(s),K,w)
        F0,F1=frame3(BA(s),BB(s),[0,0,1]),frame3(A,B,[0,0,1]); MOVE['link'+k].append(rig(mm_(F1,tr(F0)),BA(s),A)); D0=[s*22,KY,25]; E0,E1=[s*(HX-5),KY,KZ],spin([s*(HX-5),KY,KZ],K,w); MOVE['bone'+k].append(rig(mm_(frame3(D0,E1,[0,0,1]),tr(frame3(D0,E0,[0,0,1]))),D0,D0))
    C=[40,98,0]; b0=[40,112.5,35]; b1=spin(b0,C,t); MOVE['bar'].append([[[1,0,0],[0,1,0],[0,0,1]],V(b1,b0,-1)])
    A=spin(list(SA),C,t); hp=[SA[0]*0+ST[0],32.4,10]; tip=lambda h:[ST[0],32.4+24*sin(h),10+24*cos(h)]; h0=-_h; h=root(lambda q:dist(A,tip(q))-LS0,h0-1.0,h0+1.0); d=h0-h; Rx=[[1,0,0],[0,cos(d),-sin(d)],[0,sin(d),cos(d)]]; MOVE['horn'].append(rig(Rx,hp,hp)); B=tip(h); F0,F1=frame3(SA,ST,[1,0,0]),frame3(A,B,[1,0,0]); MOVE['linkS'].append(rig(mm_(F1,tr(F0)),list(SA),A)); WT.append((a_,round(degrees(h-h0),1),[round(q,1) for q in w_]))
assert all(abs(dist(m[0][0],m[0][0]))<1 for m in MOVE['horn']); print('posts, servo arm, wheels:',WT[0],WT[5],WT[10],WT[-1])
def grp(L,g): 
    for p in L: p['mv']=g
def tagmoves(L):      # which group each placed piece belongs to, by where it sits
    ref=[(posts[:1],'postR'),(posts[1:2],'postL'),(posts[2:],'bar'),(LR,'linkR'),(LL,'linkL'),(LS,'linkS'),(hubs(1)+wheels()[:1]+SH3[:2],'hubR'),(hubs(-1)+wheels()[1:]+SH3[2:],'hubL'),(SP3[:2]+CS[:1]+BP3[:1]+BS,'postR'),(SP3[2:]+BP3[1:],'postL'),(BH3[:1],'hubR'),(BH3[1:],'hubL'),(BT,'horn'),([p for p in own if p['m']=='sx_servo_arm']+CS[1:],'horn')]
    key=lambda p:(p['m'],tuple(round(q,1) for q in p['t'])); T={key(p):g for A,g in ref for p in A}
    for p in L: p.update({'mv':T[key(p)]} if key(p) in T else {})
tagmoves([p for p in J if p['steps']==[8]]); tagmoves(STEER)
for k in ARMJ+['po_insX']:
    if k in H: H[k]['mv']='postL' if k.endswith('L') else 'postR'
for k in HUBJ: H[k]['mv']='hubL' if k.endswith('L') else 'hubR'
for k in('st_srv','st_srvn'): H[k]['mv']='postR'
for k in('st_horn','st_hornn'): H[k]['mv']='horn'
for p in CAR:
    if p['m']=='sx_servo_arm': p['mv']='horn'
    if p['m']=='spur': p['sp']=[list(p['t']),[0,1,0],28/64.]
    if p['m']=='pinion': p['sp']=[list(p['t']),[0,1,0],-1.]
# ---- the drive train, shown when the car moves: motor and gears, the long shaft, four drive shafts and the wheels
YR=KY-279.6; ST_='#aeb6bf'; I3=[[1,0,0],[0,1,0],[0,0,1]]; MIR=[[-1,0,0],[0,-1,0],[0,0,1]]
def dp(m,c,t,r,axis,k,mv=None,g=0): return dict(P(m,c,t,r=r,g=g),sp=[[round(q,3) for q in t],[round(q,5) for q in axis],k],mv=mv)
FD,BV=64/28.,2.8
exec(open('shaftline.py').read())
def on_shaft(m,c,y,r=None): return dp(m,c,(0,y,SHAFT_Z),r,(0,1,0),1/FD)
DRIVE=[on_shaft('dr_shaft','#4dabf7',ROD_FROM),on_shaft('coupler','#dfe3e8',REAR_COUPLER),on_shaft('coupler','#dfe3e8',FRONT_COUPLER),on_shaft('dr_input',ST_,INPUT_REAR),on_shaft('dr_input',ST_,INPUT_FRONT,MIR)]
for yy,F in((KY,1),(YR,0)):
    DRIVE.append(dp('dr_diff','#ffa94d',(0,yy,25),None,(-1,0,0),1/FD/BV))
    for s,k in((1,'R'),(-1,'L')):
        D0,E=[s*22,yy,25],[s*(HX-5),yy,KZ]; u=nm(V(E,D0,-1)); DRIVE.append(dp('dr_bone',ST_,D0,FR(u,[0,0,1]),[-q*s for q in u],1/FD/BV,'bone'+k if F else None))
        for m,c,g in(('dr_tire','#2b2d31',2),('dr_rim','#e9ecef',0)): DRIVE.append(dp(m,c,(s*HX,yy,KZ),None if s>0 else MIR,(-1,0,0),1/FD/BV,'hub'+k if F else None,g))
exec(open('rear3.py').read())
