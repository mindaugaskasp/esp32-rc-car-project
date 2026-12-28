# Takes one plate and the objects on it out of the print file, renumbers the later plates and moves their objects to each plate's new place in Bambu Studio's grid.
# python3 -I removeplate.py SRC DST PLATE_NUMBER
import zipfile,re,json,math,sys
SRC,DST,GONE=sys.argv[1],sys.argv[2],int(sys.argv[3]); z=zipfile.ZipFile(SRC); files=set(z.namelist()); P=307.2   # P: the distance between two plates in the grid
mo=z.read('3D/3dmodel.model').decode(); ms=z.read('Metadata/model_settings.config').decode(); rl=z.read('3D/_rels/3dmodel.model.rels').decode(); ci=z.read('Metadata/cut_information.xml').decode()
SEQUENCE='Metadata/filament_sequence.json'; fs=json.loads(z.read(SEQUENCE)) if SEQUENCE in files else None
names={m[1]:re.search(r'key="name" value="([^"]*)"',m[2])[1] for m in re.finditer(r'<object id="(\d+)">(.*?)</object>',ms,re.S)}
plates=re.findall(r'  <plate>\n.*?  </plate>\n',ms,re.S); old_n=len(plates); new_n=old_n-1; assert 1<=GONE<=old_n,(GONE,old_n)
cols=lambda n:math.ceil(math.sqrt(n)); oc,nc=cols(old_n),cols(new_n)
newid=lambda p:p-1 if p>GONE else p
on={}                                   # (object, instance) -> old plate
for p in plates:
    pid=int(re.search(r'plater_id" value="(\d+)"',p)[1])
    for o,i in re.findall(r'object_id" value="(\d+)"/>\s*<metadata key="instance_id" value="(\d+)"',p): on[(o,int(i))]=pid
DROP=sorted({o for (o,i),p in on.items() if p==GONE}); assert all(p==GONE for (o,i),p in on.items() if o in DROP),'an object of this plate also stands on another plate'
def shift(o,i):
    a=on[(o,i)]-1; b=newid(on[(o,i)])-1; return ((b%nc)-(a%oc))*P, -((b//nc)-(a//oc))*P
comp={m[0]:re.findall(r'p:path="([^"]+)"',m[1]) for m in re.findall(r'<object id="(\d+)"[^>]*>(.*?)</object>',mo,re.S)}
gone=[f for o in DROP for f in comp[o]]; kept=[f for o in comp if o not in DROP for f in comp[o]]; assert not set(gone)&set(kept),'a mesh file is shared with an object that stays'
for o in DROP:
    mo,n=re.subn(r'  <object id="%s" [^>]*>.*?</object>\n'%o,'',mo,count=1,flags=re.S); assert n==1,o
    mo,n=re.subn(r'  <item objectid="%s" [^>]*/>\n'%o,'',mo); assert n>=1,o
    ms,n=re.subn(r'  <object id="%s">.*?</object>\n'%o,'',ms,count=1,flags=re.S); assert n==1,o
    ms,n=re.subn(r'   <assemble_item object_id="%s" [^>]*/>\n'%o,'',ms); assert n>=1,o
def moved(text,o,i):
    t=text.split(); dx,dy=shift(o,i); t[9],t[10]='%g'%round(float(t[9])+dx,4),'%g'%round(float(t[10])+dy,4); return ' '.join(t)
seen={}
def item(m):
    o=m.group(1); i=seen.get(o,0); seen[o]=i+1; return m.group(0).replace(m.group(2),moved(m.group(2),o,i))
mo=re.sub(r'  <item objectid="(\d+)"[^>]*transform="([^"]+)"[^>]*/>\n',item,mo)
ms=re.sub(r'<assemble_item object_id="(\d+)" instance_id="(\d+)" transform="([^"]+)"',lambda m:m.group(0).replace(m.group(3),moved(m.group(3),m.group(1),int(m.group(2)))),ms)
PICTURE=r'(Metadata/(?:plate|plate_no_light|top|pick)_)(\d+)((?:_small)?\.png)'
def plate(m):
    p=m.group(0); pid=int(re.search(r'plater_id" value="(\d+)"',p)[1])
    if pid==GONE: return ''
    p=p.replace('plater_id" value="%d"'%pid,'plater_id" value="%d"'%newid(pid))
    return re.sub(PICTURE,lambda q:'%s%d%s'%(q[1],newid(int(q[2])),q[3]),p)
ms=re.sub(r'  <plate>\n.*?  </plate>\n',plate,ms,flags=re.S)
for f in gone:
    rl,n=re.subn(r' <Relationship Target="%s"[^>]*/>\n'%re.escape(f),'',rl); assert n==1,f
left=len(names)-len(DROP); ci=re.sub(r' <object id="\d+">.*?</object>\n','',ci,flags=re.S); ci=ci.replace('</objects>',''.join(' <object id="%d">\n  <cut_id id="0" check_sum="1" connectors_cnt="0"/>\n </object>\n'%k for k in range(1,left+1))+'</objects>')
number=lambda key:int(key.split('_')[1])
ch={'3D/3dmodel.model':mo,'Metadata/model_settings.config':ms,'3D/_rels/3dmodel.model.rels':rl,'Metadata/cut_information.xml':ci}
if fs is not None: ch[SEQUENCE]=json.dumps({'plate_%d'%newid(number(k)):v for k,v in fs.items() if number(k)!=GONE and number(k)<=old_n},separators=(',',':'))
def renamed(fn):
    m=re.fullmatch(PICTURE,fn)
    if not m: return fn
    return None if int(m[2])==GONE else '%s%d%s'%(m[1],newid(int(m[2])),m[3])
skip=set(f.lstrip('/') for f in gone)
with zipfile.ZipFile(DST,'w',zipfile.ZIP_DEFLATED) as out:
    for i in z.infolist():
        fn=None if i.filename in skip else renamed(i.filename)
        if fn is not None: out.writestr(fn,ch[i.filename].encode() if i.filename in ch else z.read(i.filename),zipfile.ZIP_DEFLATED)
print('plates',old_n,'->',new_n,'| grid columns',oc,'->',nc,'| objects gone',[names[o] for o in DROP],'| objects left',left,'| mesh files dropped',len(gone))
