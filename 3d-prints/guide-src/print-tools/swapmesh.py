# Replaces only one named object's mesh with a newly exported one of the same height; its place, settings and every other object stay.
# python3 -I swapmesh.py SRC DST STL_ON_BED "Object name"
import zipfile,re,struct,sys
z=zipfile.ZipFile(sys.argv[1]); ms=z.read('Metadata/model_settings.config').decode(); mo=z.read('3D/3dmodel.model').decode()
blk=re.search(r'  <object id="(\d+)">\n    <metadata key="name" value="%s"/>.*?</object>\n'%re.escape(sys.argv[4]),ms,re.S); oid=blk[1]; pid=re.search(r'<part id="(\d+)"',blk[0])[1]
path=re.search(r'<object id="%s"[^>]*>\s*<components>\s*<component p:path="/(3D/Objects/object_\d+\.model)" objectid="%s"'%(oid,pid),mo)[1]
old=z.read(path).decode(); assert old.count('<object ')==1
b=open(sys.argv[3],'rb').read(); n=struct.unpack('<I',b[80:84])[0]
T=[[tuple(round(q,4) for q in struct.unpack('<3f',b[96+50*i+12*k:108+50*i+12*k])) for k in range(3)] for i in range(n)]
Q=[p for t in T for p in t]; lo=[min(p[k] for p in Q) for k in range(3)]; hi=[max(p[k] for p in Q) for k in range(3)]; assert abs(lo[2])<0.01,lo
m=[(lo[k]+hi[k])/2 for k in range(3)]; hz=m[2]-lo[2]; ix={}; F=[]
for t in T:
    q=[ix.setdefault(p,len(ix)) for p in t]
    if len(set(q))==3: F.append(q)
V=[tuple(p[k]-m[k] for k in range(3)) for p in ix]
tr=re.search(r'<item objectid="%s"[^>]*transform="([^"]+)"'%oid,mo)[1].split(); assert abs(float(tr[11])-hz)<1e-6,(tr,hz)   # same height, so the item's place stays as it is
new=old[:old.index('<vertices>')]+'<vertices>\n'+''.join('<vertex x="%.4f" y="%.4f" z="%.4f"/>\n'%v for v in V)+'</vertices>\n<triangles>\n'+''.join('<triangle v1="%d" v2="%d" v3="%d"/>\n'%tuple(t) for t in F)+'</triangles>\n'+old[old.index('</mesh>'):]
nb=re.sub(r'face_count="\d+"','face_count="%d"'%len(F),blk[0]); assert nb.count('face_count="%d"'%len(F))==2
ms=ms.replace(blk[0],nb)
with zipfile.ZipFile(sys.argv[2],'w',zipfile.ZIP_DEFLATED) as out:
    for i in z.infolist(): out.writestr(i,new if i.filename==path else ms if i.filename=='Metadata/model_settings.config' else z.read(i.filename))
print('rail object',oid,'part',pid,'file',path,'faces',len(F),'size',[round(hi[k]-lo[k],2) for k in range(3)],'placed at',tr[9:])
