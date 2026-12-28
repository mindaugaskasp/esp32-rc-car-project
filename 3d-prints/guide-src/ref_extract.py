# Pulls named parts out of the car's own print file as STL, in each part's own axes.
# python3 ref_extract.py ../100kmh+3D+Printed+RC+Car+V3.3mf OUT_FOLDER
import zipfile,re,sys,os,struct,numpy as np
F=sys.argv[1]; OUT=os.path.join(sys.argv[2],''); os.makedirs(OUT,exist_ok=True)
z=zipfile.ZipFile(F); top=z.read('3D/3dmodel.model').decode()
comp={m.group(1):re.findall(r'<component p:path="([^"]+)" objectid="(\d+)"(?: transform="([^"]+)")?',m.group(2)) for m in re.finditer(r'<object id="(\d+)"[^>]*>(.*?)</object>',top,re.S)}
def mesh(path,oid):
    s=z.read(path.lstrip('/')).decode(); m=re.search(r'<object id="%s"[^>]*>(.*?)</object>'%oid,s,re.S).group(1)
    V=np.array(re.findall(r'<vertex x="([^"]+)" y="([^"]+)" z="([^"]+)"',m),float); T=np.array(re.findall(r'<triangle v1="(\d+)" v2="(\d+)" v3="(\d+)"',m),int); return V,T
def get(oid):
    P=[]
    for path,o,tr in comp[str(oid)]:
        V,T=mesh(path,o)
        if tr: a=np.array(tr.split(),float).reshape(4,3); V=V@a[:3]+a[3]
        P.append(V[T])
    return np.concatenate(P)
def save(n,T): open(OUT+n+'.stl','wb').write(b'\0'*80+struct.pack('<I',len(T))+b''.join(struct.pack('<12fH',0,0,0,*t.reshape(-1),0) for t in T.astype('<f4')))
if __name__=='__main__':
    for n,i in(('gearbox',11),('gearbox_top',4),('shock_mount',54),('rear_low',46),('rear_low_left',44),('rear_up',50),('rear_hub',52),('axle_support',48),('front_low',31),('front_up',34),('frame_front',22),('frame_rear',24)):
        T=get(i); save(n,T); lo,hi=T.reshape(-1,3).min(0),T.reshape(-1,3).max(0); print(n,len(T),'tri  size',np.round(hi-lo,1),' from',np.round(lo,1))
