# ---- the suspension moving: for each wheel travel, every group's place, worked out from the arms' hinges and lengths and the shocks' screw holes
from math import atan2
from shock3 import FREE,SEAT,COLLAR,SPRING
# wheel travel in mm, up is positive. The arms then span about -25 to 0 degrees.
# Below -15 the shocks' stand-in would be longer than drawn; above +20 the wheel links tilt past 20 degrees on their balls and their eyes meet the cone spacers (susp_link.py)
TRAVEL=list(range(-15,21,5))
Ry=lambda g:[[cos(g),0,-sin(g)],[0,1,0],[sin(g),0,cos(g)]]      # turns x toward z by g
ap=lambda M,p:V([dt(M[0][i],p) for i in range(3)],M[1])       # a rig applied to a point
ang=lambda A,B:atan2(B[2]-A[2],B[0]-A[0])
def then(M,N): return [mm_(M[0],N[0]),ap(M,N[1])]              # N first, then M
def axle(s,y,Lu,Ll,q,ylow,ytop,tr_):       # one corner at wheel travel tr_: its hub, both arms and the shock
    Hu,Hl=[s*21,y,45],[s*21,y,-5]; Bu=lambda a:[s*(21+Lu*cos(a)),y,45+Lu*sin(a)]; Bl=lambda a:[s*(21+Ll*cos(a)),y,-5+Ll*sin(a)]
    au0,al0=asin((KZ+24.75-45)/Lu),asin((KZ-24.75+5)/Ll); pin=dist(Bu(au0),Bl(al0)); K=[s*HX,y,KZ]
    upper=lambda al:root(lambda x:dist(Bu(x),Bl(al))-pin,au0+al-al0-.3,au0+al-al0+.3)
    hub=lambda al:rig(Ry(ang(Bl(al),Bu(upper(al)))-ang(Bl(al0),Bu(au0))),Bl(al0),Bl(al))
    al=root(lambda a:ap(hub(a),K)[2]-KZ-tr_,al0-.7,al0+.7); au=upper(al); assert abs(dist(Bu(au),Bl(al))-pin)<1e-6 and abs(ap(hub(al),K)[2]-KZ-tr_)<1e-6
    U=[s*SHOCK_TOP[0],ytop,SHOCK_TOP[2]]; low=lambda a:[s*(21+q*cos(a)),ylow,-5+q*sin(a)]
    def fr(a): u=nm(V(U,low(a),-1)); x=nm(cr([0,1,0],u)); w=cr(u,x); return [[x[i],w[i],u[i]] for i in range(3)],u
    F0,u0=fr(al0); F,u=fr(al); l0,l=dist(U,low(al0)),dist(U,low(al)); k0,k=(l0-SEAT-COLLAR)/SPRING,(l-SEAT-COLLAR)/SPRING; turn=mm_(F,tr(F0))
    sq=mm_([[F[i][0],F[i][1],F[i][2]*k/k0] for i in range(3)],tr(F0)); s0,s1=V(low(al0),u0,SEAT),V(low(al),u,SEAT)
    rest=[P('sh_rod','#aeb6bf',low(al0),r=F0),P('sh_body','#c92a2a',U,r=F0),P('sh_spring','#2b2d31',s0,r=[[F0[i][0],F0[i][1],F0[i][2]*k0] for i in range(3)])]
    return dict(hub=hub(al),up=rig(Ry(ang(Hu,Bu(au))-ang(Hu,Bu(au0))),Hu,Hu),low=rig(Ry(ang(Hl,Bl(al))-ang(Hl,Bl(al0))),Hl,Hl),rod=rig(turn,low(al0),low(al)),body=rig(turn,U,U),spring=[sq,V(s1,[dt(sq[i],s0) for i in range(3)],-1)],len=l,rest=rest,deg=(degrees(al),degrees(au)))
FRONT=lambda s,t_:axle(s,KY,83.,85.,45.5,KY+21.5,SHOCK_TOP[1],t_); BACK=lambda s,t_:axle(s,YR,RU,RL,45.,YR-21.5,MID-SHOCK_TOP[1],t_)
STEER1=MOVE; MOVE={k:[v] for k,v in STEER1.items() if k[:3] not in('hub','lin','bon') or k=='linkS'}; SHOCKLEN={'f':[],'r':[]}
for k_ in('hubR','hubL','linkR','linkL','boneR','boneL'): MOVE[k_]=[]
for f_,e in((1,'f'),(0,'r')):
    for k in 'RL':
        for g in('up','low','rod','body','spring')+(() if f_ else('hub','bone')): MOVE[e+g+k]=[]
for t_ in TRAVEL:
    for s,k in((1,'R'),(-1,'L')):
        a=FRONT(s,t_); b=BACK(s,t_)
        for g in('up','low','rod','body','spring'): MOVE['f'+g+k].append([a[g]]); MOVE['r'+g+k].append([b[g]])
        MOVE['rhub'+k].append([b['hub']]); D0,E0=[s*22,YR,25],[s*(HX-5),YR,KZ]; MOVE['rbone'+k].append([rig(mm_(frame3(D0,ap(b['hub'],E0),[0,0,1]),tr(frame3(D0,E0,[0,0,1]))),D0,D0)])
        if s>0: SHOCKLEN['f'].append(a['len']); SHOCKLEN['r'].append(b['len'])
        # with the steering: the wheel link keeps its length, so the hub turns on its pins until the link fits again
        C,K=[s*40,98,0],[s*HX,KY,KZ]; D0,E0=[s*22,KY,25],[s*(HX-5),KY,KZ]; rows={g:[] for g in('hub','link','bone')}
        for a_ in STEPS_:
            t=radians(a_); A=spin(BA(s),C,t); w=root(lambda q:dist(A,ap(a['hub'],spin(BB(s),K,q)))-L0[s],-t-.6,-t+.6); B=ap(a['hub'],spin(BB(s),K,w)); assert abs(dist(A,B)-L0[s])<1e-6,(t_,a_)
            rows['hub'].append(then(a['hub'],rig(Rz(w),K,K))); rows['link'].append(rig(mm_(frame3(A,B,[0,0,1]),tr(frame3(BA(s),BB(s),[0,0,1]))),BA(s),A))
            rows['bone'].append(rig(mm_(frame3(D0,ap(a['hub'],spin(E0,K,w)),[0,0,1]),tr(frame3(D0,E0,[0,0,1]))),D0,D0))
            if a_==0 and s>0: print('travel %+3d: arms %.1f and %.1f deg, shocks %.1f front %.1f rear, the link turns the wheel %.2f deg'%(t_,*a['deg'],a['len'],b['len'],degrees(w)))
        for g in rows: MOVE[g+k].append(rows[g])
assert max(SHOCKLEN['f']+SHOCKLEN['r'])<=FREE+.01 and min(SHOCKLEN['f']+SHOCKLEN['r'])-SEAT-COLLAR>14.3+2,'the drawn shock must cover the travel'
Z0=TRAVEL.index(0); SUS=dict(lo=TRAVEL[0],hi=TRAVEL[-1],f=[round(v-SHOCKLEN['f'][Z0],2) for v in SHOCKLEN['f']],r=[round(v-SHOCKLEN['r'][Z0],2) for v in SHOCKLEN['r']])
assert all(abs(v-(1 if i==j else 0))<1e-9 for g in MOVE.values() for row in g[Z0:Z0+1] for m in row[len(row)//2:len(row)//2+1] for i in range(3) for j in range(3) for v in[m[0][i][j]]),'nothing moves at rest'
# which group each piece belongs to. sg: it moves only with the suspension
side_=lambda p:'R' if p['t'][0]>0 else 'L'
for p in ARMS: p.update(mv={'arm_up':'fup','arm_low':'flow','arm_ball':'hub'}[p['m']]+side_(p),sg=1)
for p in REAR:
    g={'rx_arm_up':'rup','rx_arm_low':'rlow','rx_arm_low_left':'rlow','rx_hub':'rhub'}.get(p['m'])
    if g: p.update(mv=g+side_(p),sg=1)
for p in DRIVE:
    if abs(p['t'][1]-YR)<1e-6 and p['m'] in('dr_bone','dr_tire','dr_rim'): p['mv']=('rbone' if p['m']=='dr_bone' else 'rhub')+side_(p)
assert sum(1 for p in DRIVE if (p['mv'] or '')[:2] in('rh','rb'))==6,'both rear wheels, rims and drive shafts must follow the suspension'
for e,f_ in(('f',FRONT),('r',BACK)):
    for s,k in((1,'R'),(-1,'L')): REAR+=[dict(p,mv=e+g+k,sg=1) for p,g in zip(f_(s,0)['rest'],('rod','body','spring'))]
H['st_king']['mvs']=H['st_king2']['mvs']=['hubR','hubL']
