# Adds one new plate at the end of the print file, with objects that copy the print settings of an object already in it.
# python3 -I addplate.py SRC DST "Plate name" "Object whose settings to copy" NAME:STL_ON_BED:X:Y ...   (X, Y: the object's centre on the plate)
import zipfile,re,struct,sys,math
import os
EDGE=float(os.environ.get('EDGE','20')); NESTED=os.environ.get('NESTED')=='1'  # NESTED=1: one object lies inside another's box, their gap was checked on the outlines
src,dst,PLATE,LIKE=sys.argv[1:5]; PARTS=[a.split(':') for a in sys.argv[5:]]; P=307.2
z=zipfile.ZipFile(src); mo=z.read('3D/3dmodel.model').decode(); ms=z.read('Metadata/model_settings.config').decode(); rl=z.read('3D/_rels/3dmodel.model.rels').decode(); ci=z.read('Metadata/cut_information.xml').decode()
N=ms.count('<plate>')+1; COLS=math.ceil(math.sqrt(N)); assert COLS==math.ceil(math.sqrt(N-1)),'the grid would gain a column: every object must move'; assert PLATE not in ms
S=re.search(r'  <object id="\d+">\n    <metadata key="name" value="%s"/>.*?</object>\n'%re.escape(LIKE),ms,re.S)[0]; sid=re.search(r'<object id="(\d+)"',S)[1]; pid=re.search(r'<part id="(\d+)"',S)[1]
srcf=re.search(r'<component p:path="(/3D/Objects/object_\d+\.model)" objectid="%s"'%pid,mo)[1][1:]; sp=z.read(srcf).decode(); puuid=re.search(r'<part id="%s" subtype="normal_part" uuid="(\w{6})(\w\w)'%pid,S)
last_plate=re.findall(r'  <plate>\n.*?  </plate>\n',ms,re.S)[-1]; pm=re.search(r'(    <metadata key="locked".*?)    <model_instance>',last_plate,re.S)[1]
top=max(int(i) for i in re.findall(r'identify_id" value="(\d+)"',ms)); oid=max(int(i) for i in re.findall(r'<object id="(\d+)"',mo)); fid=max(int(i) for i in re.findall(r'object_(\d+)\.model',rl)); rid=max(int(i) for i in re.findall(r'Id="rel-(\d+)"',rl)); uu=max(int(u,16) for u in re.findall(r'<item objectid="\d+" p:UUID="(\w{8})',mo)); src_id=max(int(i) for i in re.findall(r'source_object_id" value="(\d+)"',ms))
X0,Y0=((N-1)%COLS)*P,-((N-1)//COLS)*P
def stl(f):
    b=open(f,'rb').read(); n=struct.unpack('<I',b[80:84])[0]; return [[tuple(struct.unpack('<3f',b[96+50*i+12*k:108+50*i+12*k])) for k in range(3)] for i in range(n)]
def ins(s,mark,t,last=True): i=s.rindex(mark) if last else s.index(mark); i=s.rindex('\n',0,i)+1; return s[:i]+t+s[i:]
tags=iter(t for t in ('%02x'%v for v in range(0xa0,0xff)) if ('00'+t+'0000-81cb') not in mo+''.join(z.read(n).decode() for n in z.namelist() if n.startswith('3D/Objects/')) and ('000000'+t+'-61cb') not in mo and ('uuid="'+puuid[1]+t) not in ms)
files={}; insts=''; boxes=[]
for j,(name,f,cx,cy) in enumerate(PARTS):
    cx,cy=float(cx),float(cy); T=[[tuple(round(q,4) for q in p) for p in t] for t in stl(f)]; Q=[p for t in T for p in t]; lo=[min(p[k] for p in Q) for k in range(3)]; hi=[max(p[k] for p in Q) for k in range(3)]; assert abs(lo[2])<0.01,lo
    m=[(lo[k]+hi[k])/2 for k in range(3)]; hz=m[2]-lo[2]; ix={}; F=[]
    for t in T:
        q=[ix.setdefault(p,len(ix)) for p in t]
        if len(set(q))==3: F.append(q)
    V=[tuple(p[k]-m[k] for k in range(3)) for p in ix]; a,o,k=oid+1+2*j,oid+2+2*j,fid+1+j; TAG=next(tags)
    tr='1 0 0 0 1 0 0 0 1 %g %g %g'%(round(X0+cx,4),round(Y0+cy,4),round(hz,4)); boxes.append((cx-(hi[0]-lo[0])/2,cy-(hi[1]-lo[1])/2,cx+(hi[0]-lo[0])/2,cy+(hi[1]-lo[1])/2))
    files['3D/Objects/object_%d.model'%k]=sp[:sp.index('<object id="%s"'%pid)]+'<object id="%d" p:UUID="00%s0000-81cb-4c03-9d28-80fed5dfa1dc" type="model">\n   <mesh>\n<vertices>\n'%(a,TAG)+''.join('<vertex x="%.4f" y="%.4f" z="%.4f"/>\n'%v for v in V)+'</vertices>\n<triangles>\n'+''.join('<triangle v1="%d" v2="%d" v3="%d"/>\n'%tuple(t) for t in F)+'</triangles>\n</mesh>\n  </object>\n </resources>\n <build/>\n</model>\n'
    objs='  <object id="%d" p:UUID="000000%s-61cb-4c03-9d28-80fed5dfa1dc" type="model">\n   <components>\n    <component p:path="/3D/Objects/object_%d.model" objectid="%d" p:UUID="00%s0000-b206-40ff-9872-83e8017abed1" transform="1 0 0 0 1 0 0 0 1 0 0 0"/>\n   </components>\n  </object>\n'%(o,TAG,k,a,TAG)
    s=S.replace('id="%s"'%sid,'id="%d"'%o).replace('part id="%s"'%pid,'part id="%d"'%a).replace('value="%s"'%LIKE,'value="%s"'%name); s=re.sub(r'face_count="\d+"','face_count="%d"'%len(F),s); s=re.sub(r'(source_object_id" value=")\d+',r'\g<1>%d'%(src_id+1+j),s); s=re.sub(r'(source_offset_z" value=")[^"]+',r'\g<1>%g'%hz,s); s=s.replace('uuid="'+puuid[1]+puuid[2],'uuid="'+puuid[1]+TAG); assert 'uuid="'+puuid[1]+TAG in s and s.count('value="%s"'%name)==2
    item='  <item objectid="%d" p:UUID="%08x-b1ec-4553-aec9-835e5b724bb4" transform="%s" printable="1"/>\n'%(o,uu+0x20000*(j+1),tr)
    insts+='    <model_instance>\n      <metadata key="object_id" value="%d"/>\n      <metadata key="instance_id" value="0"/>\n      <metadata key="identify_id" value="%d"/>\n    </model_instance>\n'%(o,top+11*(j+1))
    asm='   <assemble_item object_id="%d" instance_id="0" transform="%s" offset="0 0 0" />\n   <assemble_item object_id="%d" volume_id="0" transform="1 0 0 0 1 0 0 0 1 0 0 0" />\n'%(o,tr,o)
    mo=ins(ins(mo,'</resources>',objs),'</build>',item); ms=ins(ms,'<plate>',s,False); ms=ins(ms,'</assemble>',asm); rl=ins(rl,'</Relationships>',' <Relationship Target="/3D/Objects/object_%d.model" Id="rel-%d" Type="http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel"/>\n'%(k,rid+1+j))
    print('added',name,len(F),'faces at',tr,'size',[round(hi[k]-lo[k],1) for k in range(3)])
for i,a in enumerate(boxes):
    assert min(a[:2])>EDGE and max(a[2:])<256-EDGE,a
    for b in boxes[i+1:]: assert NESTED or a[2]+6<b[0] or b[2]+6<a[0] or a[3]+6<b[1] or b[3]+6<a[1],(a,b)
pl='  <plate>\n    <metadata key="plater_id" value="%d"/>\n    <metadata key="plater_name" value="%s"/>\n'%(N,PLATE)+pm+insts+'  </plate>\n'
i=ms.rindex('</plate>')+len('</plate>\n'); ms=ms[:i]+pl+ms[i:]
left=len(re.findall(r'  <object id="\d+">',ms)); ci=re.sub(r' <object id="\d+">.*?</object>\n','',ci,flags=re.S); ci=ci.replace('</objects>',''.join(' <object id="%d">\n  <cut_id id="0" check_sum="1" connectors_cnt="0"/>\n </object>\n'%k for k in range(1,left+1))+'</objects>')
ch={'3D/3dmodel.model':mo,'Metadata/model_settings.config':ms,'3D/_rels/3dmodel.model.rels':rl,'Metadata/cut_information.xml':ci}
with zipfile.ZipFile(dst,'w',zipfile.ZIP_DEFLATED) as out:
    for i in z.infolist(): out.writestr(i,ch[i.filename] if i.filename in ch else z.read(i.filename))
    for f,d in files.items(): out.writestr(f,d)
print('plate',N,PLATE,'| objects',left,'| plates',ms.count('<plate>'))
