# The car's own gearbox halves, shock mount and frame, turned into the car's axes and thinned for the page.
# python3 rear_meshes.py FOLDER   (FOLDER: what ref_extract.py wrote. Writes into stl/ and stl_edges/)
import numpy as np, struct, sys, os
R=os.path.join(os.path.abspath(sys.argv[1]),''); os.chdir(os.path.dirname(os.path.abspath(__file__)))
def load(p):
    b=open(p,'rb').read(); k=struct.unpack('<I',b[80:84])[0]
    return np.frombuffer(b[84:],dtype=np.dtype([('n','<3f4'),('v','<9f4'),('a','<u2')]),count=k)['v'].reshape(-1,3,3).astype(float)
def thin(T,g):
    V=T.reshape(-1,3); K=np.round(V/g).astype(np.int64); u,inv=np.unique(K,axis=0,return_inverse=True); inv=inv.ravel()
    C=np.zeros((len(u),3)); n=np.bincount(inv,minlength=len(u)).astype(float)
    for i in range(3): C[:,i]=np.bincount(inv,weights=V[:,i],minlength=len(u))/n
    F=inv.reshape(-1,3); F=F[(F[:,0]!=F[:,1])&(F[:,1]!=F[:,2])&(F[:,0]!=F[:,2])]; F=F[np.unique(np.sort(F,axis=1),axis=0,return_index=True)[1]]
    return C[F]
def save(n,T,folder='stl'):
    N=np.cross(T[:,1]-T[:,0],T[:,2]-T[:,0]); N/=np.maximum(np.linalg.norm(N,axis=1),1e-9)[:,None]
    rec=np.zeros(len(T),dtype=np.dtype([('n','<3f4'),('v','<9f4'),('a','<u2')])); rec['n']=N; rec['v']=T.reshape(-1,9)
    open(folder+'/'+n+'.stl','wb').write(b'\0'*80+struct.pack('<I',len(T))+rec.tobytes()); print(n,len(T),'triangles',T.reshape(-1,3).min(0).round(1),T.reshape(-1,3).max(0).round(1))
def place(T,M,t): return T@np.array(M,float).T+np.array(t,float)
G=.5      # points closer than this, in mm, become one
save('sx_gearbox',thin(place(load(R+'gearbox.stl'),[[1,0,0],[0,0,-1],[0,1,0]],(0,150.5,12.5)),G))
save('rx_gearbox_top',thin(place(load(R+'gearbox_top.stl'),[[-1,0,0],[0,0,-1],[0,-1,0]],(0,150.5,37.5)),G))
save('rx_shock_mount',thin(load(R+'shock_mount.stl'),G))
# the car's own frame: its front and rear halves whole, each in its place. They overlap in the middle, the rear half's tongue lying on the front half's
HALVES=[place(load(R+'frame_front.stl'),[[0,0,1],[-1,0,0],[0,-1,0]],(0,73,0)),place(load(R+'frame_rear.stl'),[[0,0,1],[1,0,0],[0,1,0]],(0,-44.5,-5))]
save('frame',np.concatenate([thin(h,G) for h in HALVES])); save('frame',np.concatenate(HALVES),'stl_edges')      # the page draws the thinned faces with the true shape's edges
# the screw that each lower arm swings on: head on the frame end's outer face, shank back through the arm
def rod(r,y0,y1,n=20):
    c=[(r*np.cos(2*np.pi*k/n),r*np.sin(2*np.pi*k/n)) for k in range(n)]; T=[]
    for k in range(n):
        (x0,z0),(x1,z1)=c[k],c[(k+1)%n]; T+=[[(x0,y0,z0),(x1,y1,z1),(x1,y0,z1)],[(x0,y0,z0),(x0,y1,z0),(x1,y1,z1)],[(0,y1,0),(x1,y1,z1),(x0,y1,z0)],[(0,y0,0),(x0,y0,z0),(x1,y0,z1)]]
    return np.array(T,float)
save('rx_pin',np.concatenate([rod(2.75,0,3),rod(1.5,-46,0)]))
