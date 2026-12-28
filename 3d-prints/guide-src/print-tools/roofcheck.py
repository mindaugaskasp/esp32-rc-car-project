# Lists, layer by layer, the printed lines inside a window of a sliced plate and where each has nothing under it.
# python3 -I roofcheck.py PLATE.gcode X Y HALF_WIDTH Z_FROM Z_TO     (window centre and half width in mm on the plate, heights in mm)
import sys,math
f,X0,Y0,W,Z0,Z1=sys.argv[1],*[float(a) for a in sys.argv[2:7]]; G=.15; REACH=2      # a point is held up if plastic of the layer below lies within REACH cells of G mm
x=y=0.; z=0.; feat=''; layers={}; cur=None
for l in open(f):
    if l.startswith(';'):
        if l.startswith('; CHANGE_LAYER'): cur=None
        elif l.startswith('; Z_HEIGHT'): z=float(l.split(':')[1]); layers.setdefault(z,[])
        elif l.startswith('; FEATURE:'): feat=l[10:].strip()      # a wall goes on under a new name where it overhangs, so the name does not end a line
        continue
    if l[:3] not in('G1 ','G2 ','G3 '): continue
    d={}
    for q in l.split(';')[0].split()[1:]:
        if q[0] in 'XYEIJ':
            try: d[q[0]]=float(q[1:])
            except ValueError: pass
    nx,ny=d.get('X',x),d.get('Y',y)
    if d.get('E',0)>0 and (nx!=x or ny!=y) and feat not in('Custom','Flush','Prime tower'):
        if 'I' in d or 'J' in d:
            cx,cy=x+d.get('I',0),y+d.get('J',0); r=math.hypot(x-cx,y-cy); a0=math.atan2(y-cy,x-cx); a1=math.atan2(ny-cy,nx-cx)
            if l[1]=='2':
                if a1>=a0-1e-9: a1-=2*math.pi
            elif a1<=a0+1e-9: a1+=2*math.pi
            n=max(2,int(abs(a1-a0)*r/.1)); pts=[(cx+r*math.cos(a0+(a1-a0)*i/n),cy+r*math.sin(a0+(a1-a0)*i/n)) for i in range(n+1)]
        else:
            n=max(1,int(math.hypot(nx-x,ny-y)/.1)); pts=[(x+(nx-x)*i/n,y+(ny-y)*i/n) for i in range(n+1)]
        if cur is None: cur=[[],[]]; layers.setdefault(z,[]).append(cur)
        cur[0]+=[feat]*len(pts); cur[1]+=pts
    elif nx!=x or ny!=y: cur=None
    x,y=nx,ny
cell=lambda p:(int(p[0]/G),int(p[1]/G)); zs=sorted(layers); inside=lambda p:abs(p[0]-X0)<=W and abs(p[1]-Y0)<=W
for k,zz in enumerate(zs):
    if not Z0-1e-6<=zz<=Z1+1e-6: continue
    below={cell(p) for ft,pt in layers[zs[k-1]] for p in pt} if k else set()
    held=lambda p:any((cell(p)[0]+u,cell(p)[1]+v) in below for u in range(-REACH,REACH+1) for v in range(-REACH,REACH+1))
    print('z %.1f'%zz)
    for ft,pt in layers[zz]:
        if not any(inside(p) for p in pt): continue
        s=[held(p) for p in pt]; i=0; n=len(pt); gaps=[]
        while i<n:
            if s[i]: i+=1; continue
            j=i
            while j<n and not s[j]: j+=1
            q=pt[i:j]; ln=sum(math.dist(q[t],q[t+1]) for t in range(len(q)-1))
            if inside(q[len(q)//2]) and ln>.3: gaps.append('%s, %.1f mm in the air at x %.1f y %.1f, %s, %s'%(ft[i+len(q)//2],ln,q[len(q)//2][0]-X0,q[len(q)//2][1]-Y0,'straight' if math.dist(q[0],q[-1])>.95*ln else 'bent (ends %.1f mm apart)'%math.dist(q[0],q[-1]),'held at both ends' if i>0 and j<n else 'STARTS OR ENDS IN THE AIR'))
            i=j
        w=[p for p in pt if inside(p)]
        if gaps: print('  line of %.0f mm, here x %.1f to %.1f, y %.1f to %.1f: '%(sum(math.dist(pt[t],pt[t+1]) for t in range(n-1)),min(p[0] for p in w)-X0,max(p[0] for p in w)-X0,min(p[1] for p in w)-Y0,max(p[1] for p in w)-Y0)+'; '.join(gaps))
    print('  lines in the window: %d'%sum(1 for ft,pt in layers[zz] if any(inside(p) for p in pt)))
