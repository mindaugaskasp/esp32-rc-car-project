# Finds printed lines of a sliced plate with no plastic within 0.3 mm in the two layers below, and flags a stretch that is bent, ends in the air or is a long bridge.
# python3 -I inair.py PLATE.gcode ...
import sys,re,math
G=.15
def run(f):
    x=y=0.;layer=0;z=0;feat='';L={};P={}
    cur=None
    for l in open(f):
        c=l[0] if l else ''
        if c==';':
            if l.startswith('; CHANGE_LAYER'): layer+=1;cur=None
            elif l.startswith('; Z_HEIGHT'): Z=float(l.split(':')[1]);P.setdefault(layer,(Z,[]))
            elif l.startswith('; FEATURE:'): feat=l[10:].strip()
            continue
        if l[:3] not in('G1 ','G2 ','G3 '): continue
        d={}
        for q in l.split(';')[0].split()[1:]:
            if q[0] in 'XYEIJ':
                try:d[q[0]]=float(q[1:])
                except: pass
        nx,ny=d.get('X',x),d.get('Y',y)
        if d.get('E',0)>0 and (nx!=x or ny!=y) and feat not in('Custom','Flush','Prime tower'):
            pts=[]
            if 'I' in d or 'J' in d:
                cx,cy=x+d.get('I',0),y+d.get('J',0); r=math.hypot(x-cx,y-cy); a0=math.atan2(y-cy,x-cx);a1=math.atan2(ny-cy,nx-cx)
                if l[1]=='2':
                    if a1>=a0-1e-9:a1-=2*math.pi
                elif a1<=a0+1e-9:a1+=2*math.pi
                n=max(2,int(abs(a1-a0)*r/.15)); pts=[(cx+r*math.cos(a0+(a1-a0)*i/n),cy+r*math.sin(a0+(a1-a0)*i/n)) for i in range(n+1)]
            else:
                n=max(1,int(math.hypot(nx-x,ny-y)/.15)); pts=[(x+(nx-x)*i/n,y+(ny-y)*i/n) for i in range(n+1)]
            if cur is None: cur=[feat,[]]; P.setdefault(layer,(0,[]))[1].append(cur)
            cur[1]+=pts
        elif nx!=x or ny!=y: cur=None
        x,y=nx,ny
    out=[];below=None;runs=[];hist=[]
    for k in sorted(P):
        z,paths=P[k]; cells=set()
        for ft,pt in paths:
            for a,b in pt: cells.add((int(a/G),int(b/G)))
        if hist:
            below=set().union(*[c for q,c in hist if q<z-1e-6]) or None
        if below:
            R=2
            def sup(p):
                i,j=int(p[0]/G),int(p[1]/G)
                return any((i+u,j+v) in below for u in range(-R,R+1) for v in range(-R,R+1))
            done=set()
            def laid(p,pt,done):
                i,j=int(p[0]/G),int(p[1]/G)
                return any((i+u,j+v) in done for u in range(-3,4) for v in range(-3,4))
            for ft,pt in paths:
                s=[sup(p) for p in pt]; i=0;n=len(pt)
                closed=math.dist(pt[0],pt[-1])<.6
                while i<n:
                    if s[i]: i+=1;continue
                    j=i
                    while j<n and not s[j]: j+=1
                    q=pt[i:j]; ln=sum(math.dist(q[t],q[t+1]) for t in range(len(q)-1))
                    if ln>1.2:
                        ch=math.dist(q[0],q[-1]); free=(i==0 and not laid(pt[0],pt,done)) or (j==n and not laid(pt[-1],pt,done)); free=free and not closed
                        kind='RING/BENT' if ch<.85*ln and ln>2.5 else 'FREE END' if free and ln>2 else 'LONG' if ln>12 else 'ok'
                        runs.append((kind,k,z,ft,ln,sum(p[0] for p in q)/len(q),sum(p[1] for p in q)/len(q)))
                    i=j
                for a,b in pt: done.add((int(a/G),int(b/G)))
        hist.append((z,cells)); hist=[h for h in hist if h[0]>z-.31]; below=None
    res={}
    for r in runs:
        if r[0]=='ok': continue
        res.setdefault((r[0],r[1],r[2],int(r[5]/6),int(r[6]/6)),[]).append(r)
    txt=['== %s  (%d short straight bridges are fine)'%(f,sum(r[0]=='ok' for r in runs))]
    for key in sorted(res,key=lambda q:(q[1],q[0])):
        v=res[key]; txt.append('  %-9s z %.1f at x %.0f y %.0f: %d lines, longest %.1f mm, total %.0f mm, %s'%(key[0],key[2],v[0][5],v[0][6],len(v),max(r[4] for r in v),sum(r[4] for r in v),'/'.join(sorted({r[3] for r in v}))))
    return '\n'.join(txt[:2000]+['  ... %d in all'%(len(txt)-1)])
from concurrent.futures import ProcessPoolExecutor
if __name__=='__main__':
    with ProcessPoolExecutor(5) as p:
        for r in p.map(run,sys.argv[1:]): print(r)
