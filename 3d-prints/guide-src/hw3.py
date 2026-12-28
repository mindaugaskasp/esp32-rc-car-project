# more shapes for the guide: the links' cable tie, and the moving drive train
# python3 hw3.py   (writes into stl/)
import numpy as np, math, struct, os
os.chdir(os.path.dirname(os.path.abspath(__file__))); D='stl/'
def save(n,T):
    T=np.array(T,float); a=np.linalg.norm(np.cross(T[:,1]-T[:,0],T[:,2]-T[:,0]),axis=1); T=T[a>1e-7]; open(D+n+'.stl','wb').write(b'\0'*80+struct.pack('<I',len(T))+b''.join(struct.pack('<12fH',0,0,0,*t.reshape(-1),0) for t in T))
def quad(a,b,c,d): return [[a,b,c],[a,c,d]]
def prism(P,z0,z1,f=lambda p:p):      # a convex-ish outline as fan from its middle, between two heights
    n=len(P); c=[sum(p[0] for p in P)/n,sum(p[1] for p in P)/n]; T=[]
    for i in range(n):
        a,b=P[i],P[(i+1)%n]; T+=quad([*a,z0],[*b,z0],[*b,z1],[*a,z1])+[[[*c,z1],[*a,z1],[*b,z1]],[[*c,z0],[*b,z0],[*a,z0]]]
    return [[f(p) for p in t] for t in T]
def ringwall(I,O,z0,z1,f=lambda p:p):  # a closed band between an inner and an outer outline
    n=len(I); T=[]
    for i in range(n):
        j=(i+1)%n; T+=quad([*O[i],z0],[*O[j],z0],[*O[j],z1],[*O[i],z1])+quad([*I[j],z0],[*I[i],z0],[*I[i],z1],[*I[j],z1])+quad([*I[i],z1],[*O[i],z1],[*O[j],z1],[*I[j],z1])+quad([*O[i],z0],[*I[i],z0],[*I[j],z0],[*O[j],z0])
    return [[f(p) for p in t] for t in T]
circ=lambda r,n=36,a0=0:[(r*math.cos(a0+2*math.pi*k/n),r*math.sin(a0+2*math.pi*k/n)) for k in range(n)]
# cable tie round a closed link: the link's length is y, so the outline lies in x and z
half=[(5.05,2.9),(3.5,6.05),(-3.5,6.05),(-5.05,2.9),(-5.05,-2.9),(-3.5,-6.05),(3.5,-6.05),(5.05,-2.9)]; out=[(x+1.1*(1 if x>0 else -1),z+1.1*(1 if z>0 else -1)) for x,z in half]
toy=lambda p:[p[0],-p[2],p[1]]
save('st_tie',ringwall(half,out,-1.3,1.3,toy)+prism([(-2.2,6.6),(2.2,6.6),(2.2,10.2),(-2.2,10.2)],-2.2,2.2,toy))
# along x: shafts. A drive shaft with a ball and pin at each end
tox=lambda p:[p[2],p[0],p[1]]
def shaft(L,r,ends):
    T=prism(circ(r,20),0,L,tox)
    if ends:
        for x in(0,L): T+=[[[p[0]+x,p[1],p[2]] for p in t] for t in prism(circ(3.4,20),-3,3,tox)]+[[[p[0]+x,p[1],p[2]] for p in t] for t in prism([(-1,-6),(1,-6),(1,6),(-1,6)],-1,1,tox)]
    return T
HX,KZ=102.4,-.8; bone=math.hypot(HX-5-22,25-KZ); save('dr_bone',shaft(bone,1.9,True))
toy2=lambda p:[p[0],p[2],-p[1]]
exec(open('shaftline.py').read())
save('dr_shaft',prism(circ(SHAFT_R,20),0,ROD_LEN,toy2)); save('coupler',ringwall(circ(SHAFT_R,24),circ(COUPLER_R,24),0,COUPLER_LEN,toy2)); save('dr_input',prism(circ(SHAFT_R,20),0,INPUT_LEN,toy2))
def gear(z,m,w,bore):
    ro,rf=z*m/2+m,z*m/2-1.25*m; O=[]
    for k in range(z):
        for a,r in((-.30,rf),(-.13,ro),(.13,ro),(.30,rf)): O.append((r*math.cos(2*math.pi*(k+a)/z),r*math.sin(2*math.pi*(k+a)/z)))
    I=[(bore*math.cos(math.atan2(y,x)),bore*math.sin(math.atan2(y,x))) for x,y in O]; return ringwall(I,O,0,w)
save('dr_pinion',gear(28,.6,10,1.6))
# a wheel whose turning can be seen: tire with blocks, rim with five spokes. x is outward, as in sx_wheel
W=[]; Q=lambda r,x:(r,x)
prof=[(36,-11),(52,-17.5),(60,-15.5),(62,-9.5),(62,39.5),(60,45.5),(52,47.5),(36,42)]
def lathe(P,n=60):
    T=[]
    for i in range(len(P)):
        a,b=P[i],P[(i+1)%len(P)]
        for k in range(n):
            u,v=2*math.pi*k/n,2*math.pi*(k+1)/n; f=lambda p,t:[p[1],p[0]*math.cos(t),p[0]*math.sin(t)]; T+=quad(f(a,u),f(b,u),f(b,v),f(a,v))
    return T
W+=lathe(prof)
for k in range(20):
    for x0,x1,off in((-10,4,0),(8,22,.5),(26,40,0)):
        t0=2*math.pi*(k+off)/20; d=.085; f=lambda r,t,x:[x,r*math.cos(t),r*math.sin(t)]; a=[f(61.5,t0-d,x0),f(61.5,t0+d,x0),f(61.5,t0+d,x1),f(61.5,t0-d,x1)]; b=[f(65,t0-d*.85,x0+1),f(65,t0+d*.85,x0+1),f(65,t0+d*.85,x1-1),f(65,t0-d*.85,x1-1)]
        W+=quad(*b)+sum((quad(a[i],a[(i+1)%4],b[(i+1)%4],b[i]) for i in range(4)),[])
save('dr_tire',W)
R=lathe([(33.5,-5),(36.4,-5),(36.4,40),(33.5,40)],48)+lathe([(3,14),(9,14),(9,22),(3,22)],24)
for k in range(5):
    t=2*math.pi*k/5; c,s=math.cos(t),math.sin(t)
    for q in prism([(8,-4),(34.5,-5.5),(34.5,5.5),(8,4)],15,21): R.append([[p[2],p[0]*c-p[1]*s,p[0]*s+p[1]*c] for p in q])
save('dr_rim',R)

# a differential with its big bevel gear, across the car
DF=lathe([(0,-22),(4.5,-22),(4.5,-15),(11,-13),(11,-8),(13,-8),(20,-12),(20,-8.5),(13,-3),(13,2),(11,2),(11,13),(4.5,15),(4.5,22),(0,22)],40)
for k in range(30):
    t=2*math.pi*k/30; c,s_=math.cos(t),math.sin(t)
    for q in prism([(13,-.7),(20,-1),(20,1),(13,.7)],-13.6,-11): DF.append([[p[2]+.35*(p[0]-13)*0,p[0]*c-p[1]*s_,p[0]*s_+p[1]*c] for p in q])
save('dr_diff',DF)

# the coil-over shock is drawn by shock3.py, in three pieces
