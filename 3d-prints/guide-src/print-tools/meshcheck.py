# Checks an STL as it lies on the bed: closed, size, faces leaning outward low down, overhangs by steepness, footprint and centre of mass.
# python3 -I meshcheck.py PART_ON_BED.stl ...   (needs numpy)
import struct,sys,numpy as np
from collections import Counter
def load(f):
    b=open(f,'rb').read(); n=struct.unpack('<I',b[80:84])[0]
    return np.frombuffer(b[84:],dtype=np.dtype([('n','<3f4'),('v','<9f4'),('a','<u2')]),count=n)['v'].reshape(-1,3,3).astype(float)
for f in sys.argv[1:]:
    T=load(f); v=T.reshape(-1,3); lo,hi=v.min(0),v.max(0); print('==',f.split('/')[-1],'size',np.round(hi-lo,2),'z from',round(lo[2],3))
    q=np.round(T*1e4).astype(np.int64).reshape(-1,3); u,ix=np.unique(q,axis=0,return_inverse=True); ix=ix.reshape(-1,3); E=Counter()
    for t in ix:
        for a,b in((t[0],t[1]),(t[1],t[2]),(t[2],t[0])): E[(min(a,b),max(a,b))]+=1
    print('   open or odd edges',sum(1 for c in E.values() if c!=2))
    c=np.cross(T[:,1]-T[:,0],T[:,2]-T[:,0]); ar=np.linalg.norm(c,axis=1)/2; n=c/(2*ar[:,None]+1e-30); z=T[:,:,2]-lo[2]
    vol=(T[:,0]*np.cross(T[:,1],T[:,2])).sum()/6; cen=((T[:,0]+T[:,1]+T[:,2])/4*((T[:,0]*np.cross(T[:,1],T[:,2])).sum(1)/6)[:,None]).sum(0)/vol
    bed=(z.max(1)<0.01); A=ar[bed].sum(); bc=(T[bed].mean(1)*ar[bed,None]).sum(0)/A if A>0 else None
    print('   volume %.0f mm3, centre of mass'%vol,np.round(cen-[0,0,lo[2]],1),'| on the bed %.0f mm2, its centre'%A,np.round(bc[:2],1) if A>0 else '')
    if A>0:
        P=T[bed].reshape(-1,3)[:,:2]; print('   footprint box',np.round(P.min(0),1),np.round(P.max(0),1))
    low=(z.min(1)<1.2)&(n[:,2]<-0.05)&(n[:,2]>-0.999)&~bed; print('   leaning outward below 1.2 mm: %.1f mm2'%ar[low].sum(), np.round(np.degrees(np.arccos(-n[low,2])).min(),0) if low.any() else '')
    dn=(n[:,2]<-0.05)&~bed
    for lab,sel in(('up to 45 deg from vertical',dn&(n[:,2]>-0.7072)),('45 to 60',dn&(n[:,2]<=-0.7072)&(n[:,2]>-0.867)),('60 to 89',dn&(n[:,2]<=-0.867)&(n[:,2]>-0.9995)),('flat ceilings',dn&(n[:,2]<=-0.9995))):
        if sel.any(): print('   %-27s %7.1f mm2  at z %s'%(lab,ar[sel].sum(),np.round(np.unique(np.round(z[sel].min(1),1)),1)[:10]))
