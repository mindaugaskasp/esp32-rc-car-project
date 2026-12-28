# Turns every STL in stl/ into mesh.json: faces, corner normals and crease lines, packed for the page. build.py runs it when needed.
import numpy as np, struct, json, base64, sys, os
D=os.path.dirname(os.path.abspath(__file__))+'/'
def load(f,folder='stl'):
    b=open(D+'%s/%s.stl'%(folder,f),'rb').read(); n=struct.unpack('<I',b[80:84])[0]
    return np.frombuffer(b[84:],dtype=np.dtype([('n','<3f4'),('v','<9f4'),('a','<u2')]),count=n)['v'].reshape(-1,3,3).astype(float)
def sharp_edges(T):      # the mesh's creases and open rims, as pairs of points
    e1=T[:,1]-T[:,0]; e2=T[:,2]-T[:,0]; N=np.cross(e1,e2); A=np.linalg.norm(N,axis=1); T=T[A>1e-9]; U=N[A>1e-9]/A[A>1e-9][:,None]
    q=np.round(T.reshape(-1,3)*1000).astype(np.int64); _,ix=np.unique(q,axis=0,return_inverse=True); ix=ix.reshape(-1); F=ix.reshape(-1,3)
    E={}
    for i,(a,b,c) in enumerate(F):
        for p,r in((a,b),(b,c),(c,a)): E.setdefault((min(p,r),max(p,r)),[]).append(i)
    P=np.zeros((ix.max()+1,3)); P[ix]=T.reshape(-1,3)
    L=[k for k,fs in E.items() if len(fs)!=2 or U[fs[0]]@U[fs[1]]<np.cos(np.radians(28))]
    return np.array([P[list(k)] for k in L]).reshape(-1,3)
def prep(f):
    T=load(f); e1=T[:,1]-T[:,0]; e2=T[:,2]-T[:,0]; N=np.cross(e1,e2); A=np.linalg.norm(N,axis=1); T=T[A>1e-9]; N=N[A>1e-9]; A=A[A>1e-9]; U=N/A[:,None]
    q=np.round(T.reshape(-1,3)*1000).astype(np.int64); _,ix=np.unique(q,axis=0,return_inverse=True); ix=ix.reshape(-1)
    # corner normals: average of faces around the vertex within 35 degrees
    order=np.argsort(ix,kind='stable'); starts=np.searchsorted(ix[order],np.arange(ix.max()+2))
    C=np.zeros((len(ix),3)); cos=np.cos(np.radians(32))
    for v in range(ix.max()+1):
        c=order[starts[v]:starts[v+1]]; fs=c//3; u=U[fs]; w=N[fs]; m=(u@u.T)>cos; s=m@w; l=np.linalg.norm(s,axis=1); l[l==0]=1; C[c]=s/l[:,None]
    # a thinned mesh has stray creases, so its edges may come from the shape as it was before thinning, kept under stl_edges
    L=sharp_edges(load(f,'stl_edges') if os.path.exists(D+'stl_edges/%s.stl'%f) else T)
    lo=T.reshape(-1,3).min(0); hi=T.reshape(-1,3).max(0); sc=(hi-lo).max()/65000
    Q=lambda X: np.round((np.clip(X,lo,hi)-lo)/sc).astype('<u2').tobytes()
    e=lambda b: base64.b64encode(b).decode()
    return dict(lo=[round(float(x),4) for x in lo],hi=[round(float(x),4) for x in hi],s=float(sc),n=len(T)*3,p=e(Q(T.reshape(-1,3))),m=e(np.round(C*127).astype('i1').tobytes()),k=len(L),l=e(Q(L)))
if __name__=='__main__':
    from multiprocessing import Pool
    names=[x[:-4] for x in sorted(os.listdir(D+'stl')) if x.endswith('.stl')]
    with Pool(5) as p: R=p.map(prep,names)
    M=dict(zip(names,R)); json.dump(M,open(D+'mesh.json','w')); 
    for k,v in M.items(): print(k,v['lo'],v['hi'],v['n']//3,'tri',v['k']//2,'edges',(len(v['p'])+len(v['m'])+len(v['l']))//1024,'KB')
