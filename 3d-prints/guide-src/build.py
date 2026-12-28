# Builds ../assembly-guide.html from the files in this folder and ../../parts.txt.
# python3 build.py   (plain python3, not -I: the files here load each other. Making mesh.json needs numpy)
import json,html,re,os,subprocess,sys
os.chdir(os.path.dirname(os.path.abspath(__file__)))
from parts import *
exec(open('texts.py').read())
COL={'s_m3x8':'#111827','s_m3x12':'#1f6feb','s_m3x16':'#0b8f4d','s_m3x18':'#c026d3','s_m3x20':'#6d28d9','s_m3x25':'#b91c1c','s_m3x25cap':'#7f1d1d','s_m3x25csk':'#e0245e','s_m4x12':'#0e7490','s_m4x20':'#be185d','s_m4x16':'#c2410c','w_m4':'#94a3b8','i_m3':'#c8962e','i_m4':'#a16207','n_m3':'#64748b','w_m3':'#94a3b8','clamp':'#7b8794'}
NAME={s['id']:s['name'] for s in S}
# mesh.json is made from the STL files, and made again when one of them or mesh.py is newer
newest=lambda folder:max(os.path.getmtime(os.path.join(folder,f)) for f in os.listdir(folder))
if not os.path.exists('mesh.json') or os.path.getmtime('mesh.json')<max(newest('stl'),newest('stl_edges'),os.path.getmtime('mesh.py')): subprocess.run([sys.executable,'mesh.py'],check=True,stdout=subprocess.DEVNULL)
mesh=json.load(open('mesh.json'))
for h in H.values():
    L=LEN[h['typ']]
    if h['frm'] is None: h['frm']=neg(h['dir'])
    if h['out'] is None: h['out']=L+(14 if h['typ'][0]=='i' else 12)
    h['frm']=[round(float(x),4) for x in h['frm']]; h['dir']=[round(float(x),4) for x in h['dir']]
E=lambda s: html.escape(s,quote=False)
def where(typ):
    o=[]
    for k,h in H.items():
        if h['typ']==typ and h.get('n')!=0:
            n=NAME[OWN[k][0]]
            for q in o:
                if q[0]==n: q[1]+=len(h['pos'])*h.get('n',1); break
            else: o.append([n,len(h['pos'])*h.get('n',1)])
    return o
def icon(t):
    s=6; L=LEN[t]*s; c=COL[t]; f=lambda d: '<path d="%s" fill="%s"/>'%(d,c)
    if t[0]=='s':
        r=(2 if 'm4' in t else 1.5)*s; m=26
        if t.endswith('csk'): b='M4 %g L4 %g L%g %g L%g %g L%g %g L%g %g Z'%(m-3*s,m+3*s,4+1.8*s,m+r,4+L,m+r,4+L,m-r,4+1.8*s,m-r); w=L+8; hh=''
        else:
            hr,hh={'cap':(2.75*s,3*s)}.get(t[-3:],(3.5*s,4*s) if 'm4' in t else (2.75*s,3*s))
            if 1: hd='M4 %g h%g v%g h-%g Z'%(m-hr,hh,2*hr,hh)
            else: hd='M%g %g Q4 %g 4 %g Q4 %g %g %g Z'%(4+hh,m-hr,m-hr*.75,m,m+hr*.75,4+hh,m+hr)
            b=hd+' M%g %g h%g v%g h-%g Z'%(4+hh,m-r,L,2*r,L); w=4+hh+L+4
        th=''.join('<path d="M%g %g v%g" stroke="#fff" stroke-opacity=".35"/>'%(x,m-r,2*r) for x in [ (4+(1.8*s if t.endswith('csk') else hh)+6+i*5) for i in range(int((L-14)/5))])
        return '<svg width="%d" height="52" viewBox="0 0 %d 52" aria-hidden="true">%s%s</svg>'%(w,w,f(b),th)
    if t[0]=='i':
        r=(3.15 if 'm4' in t else 2.3)*s; w=L+8
        return '<svg width="%d" height="52" viewBox="0 0 %d 52" aria-hidden="true"><rect x="4" y="%g" width="%g" height="%g" fill="%s"/><path d="M%g %g h%g M%g %g h%g" stroke="#0005" stroke-width="3" stroke-dasharray="2 2" transform="translate(0,0)"/><rect x="%g" y="%g" width="%g" height="%g" fill="%s"/></svg>'%(w,w,26-r,L*.62,2*r,c,4,26-r*.5,L*.62,4,26+r*.5,L*.62,4+L*.62,26-r*.86,L*.38,2*r*.86,c)
    if t=='n_m3':
        r=5.5/2*s/.866; import math
        p=' '.join('%g,%g'%(26+r*math.cos(math.pi/3*i),26+r*math.sin(math.pi/3*i)) for i in range(6))
        return '<svg width="52" height="52" viewBox="0 0 52 52" aria-hidden="true"><polygon points="%s" fill="%s"/><circle cx="26" cy="26" r="%g" fill="#dbeafe"/><circle cx="26" cy="26" r="%g" fill="#475569"/></svg>'%(p,c,2.3*s,1.5*s)
    return '<svg width="58" height="58" viewBox="0 0 58 58" aria-hidden="true"><circle cx="29" cy="29" r="%g" fill="none" stroke="%s" stroke-width="%g"/></svg>'%(3.05*s,c,2.9*s)
rows=''
for t,n,note in BUY:
    w=where(t); c=sum(q[1] for q in w)
    need=sum(q[1] for q in w if q[0] not in [NAME[k] for k in OPT]); note='. '.join(filter(None,[note,('Only for optional parts' if not need else '%d without the optional parts'%need) if need<c else '']))
    rows+='<tr><td class="n">%d</td><td>%s</td><td><b>%s</b>%s</td><td>%s</td></tr>'%(c,icon(t),E(n),'<br><span class="dim">%s</span>'%E(note) if note else '',', '.join('<a href="#%s" style="color:inherit">%s</a>&nbsp;(%d)'%([s['id'] for s in S if s['name']==q[0]][0],E(q[0]),q[1]) for q in w))
AT={'brace':[0,0,0],'box':list(BX),'lid':list(BX),'esc':list(HO),'motor':list(MO),'phone':[0,0,TOP],'frame':list(add(CH,(0,0,37.6)))}
OWN_={'frame','sx_base','sx_top','sx_servo','sx_servo_arm','spur'}; SEC={'board':'lid','jack':'lid','antenna':'lid','esc':'esc','battery':'frame','motor':'motor','pinion':'motor','phone':'phone'}
ids=[s['id'] for s in S]; last_id=None; car=[]
for p in CAR:
    sec=-2 if p['m'] in OWN_ else ids.index(p['id'] or SEC.get(p['m'],'steering')); car.append(dict(p,sec=sec))
car+=[dict(q_,t=[round(a+b,3) for a,b in zip(q_['t'],CH)],sec=-2) for q_ in ARMS]
car+=[dict(q_,t=[round(a+b,3) for a,b in zip(q_['t'],CH)],sec=-2) for q_ in REAR]
car+=[dict(P('sx_gearbox',G,CH),sec=-2),dict(P('gearbox_top',G,add(CH,(0,153,25))),sec=-2,until=ids.index('gear'))]
car=[p for p in car if p['sec']!=ids.index('steering')]+[dict(q_,t=[round(a+b,3) for a,b in zip(q_['t'],CH)],sec=ids.index('steering')) for q_ in STEER]
scenes={}
for s in S:
    for p in s['parts']:
        if p['c']=='hw': p['c']=COL[p['m']]
    seen=[]; st_=[]
    for i,q in enumerate(s['steps']):
        o=dict(t=q['t'],d=q['d'],warn=q['warn'],cam=q['cam'],fit=q['fit'],hw=q['hw'],marks=q.get('marks') or s.get('marks',[]))
        if q.get('at'): o['at']=list(q['at'])
        if q.get('play'): o['play']=q['play']
        o['old']=q.get('old',[]) if s['id']=='steering' else q.get('old',[k for k in seen if k not in q['hw']])
        seen+=q['hw']; st_.append(o)
    scenes[s['id']]=dict(name=s['name'],at=AT.get(s['id'],list(CH)),parts=s['parts'],steps=st_,plate=s['plate'],ins=s['ins'],scr=s['scr'],nut=s['nut'],extra=s.get('extra',''),opt=OPT.get(s['id'],''),hide=s.get('hide',[]))
used={p['m'] for s in scenes.values() for p in s['parts']}|{p['m'] for p in car}|{h['typ'] for h in H.values()}|{p['m'] for p in DRIVE}
exec(open('plates.py').read())
PLATES=''.join('<tr id="plate-%d"><td class="n">%d</td><td>%s</td><td>%s, %d g</td><td>%s</td></tr>'%(i,i,n.replace(' - ',', '),t,g,', '.join('<a href="#%s">%s</a>'%(k,scenes[k]['name']) for k in w)) for i,n,t,g,w in PL)
# a chapter names exactly the plates that hold its parts; its texts may also name a plate that belongs to no chapter
HOLDS={i:w for i,n,t,g,w in PL}; numbers=lambda text:{int(n) for n in re.findall(r'\d+',text)}
for s in S:
    assert numbers(s['plate'])=={i for i,w in HOLDS.items() if s['id'] in w},(s['id'],s['plate'])
    told=' '.join([OPT.get(s['id'],'')]+[' '.join(filter(None,(q['t'],q['d'],q['warn']))) for q in s['steps']])
    for m in re.finditer(r'[Pp]lates? (\d+(?:, \d+)*(?: and \d+)?)',told):
        for n in numbers(m.group(1)): assert n in HOLDS and (not HOLDS[n] or s['id'] in HOLDS[n]),(s['id'],m.group(0))
exec(open('acc.py').read())
from bought import bought,BOM,GEAR_ROW,POWER,WHEELS
# filament by material: every plate once. Plate 8 repeats plates 1 and 3 to 7 in one color
PLATES_NOT_COUNTED=(8,); TPU_MARK='TPU 95A'
GRAMS={p[0]:p[3] for p in PL}; tpu_plate=lambda chapter:next(i for i,n,t,g,w in PL if chapter in w and TPU_MARK in n); FRONT_BUMPER_PLATE=tpu_plate('bumper')
FINISHED=(FINISHED_TITLE,'The finished car weighs about %.1f kg.'%(CAR_KG_WITHOUT_BUMPER+GRAMS[FRONT_BUMPER_PLATE]/1000))
FILAMENT={m:sum(g for i,n,t,g,w in PL if i not in PLATES_NOT_COUNTED and (TPU_MARK in n)==(m==TPU_MARK)) for m in('PETG',TPU_MARK)}
BOUGHT,CURRENCY,BOUGHT_ROWS,DRAWN=bought(FILAMENT); print('filament',FILAMENT)
# the speed table's words name the gear, the motor and the wheels of the parts list
assert '64T' in GEAR_ROW and '64T' in TOP_SPEED_HEAD[0] and '3900KV' in POWER and '3900 KV' in TOP_SPEED_NOTES[0] and '130 mm' in WHEELS and '130 mm' in TOP_SPEED_NOTES[0]
SPEED='<h3>%s</h3><div class="scroll"><table class="speed"><thead><tr>%s</tr></thead><tbody>%s</tbody></table></div>%s'%(E(TOP_SPEED_TITLE),''.join('<th scope="col">%s</th>'%E(h) for h in TOP_SPEED_HEAD),''.join('<tr>%s</tr>'%''.join('<td>%s</td>'%E(c) for c in row) for row in TOP_SPEED),''.join('<p>%s</p>'%E(n) for n in TOP_SPEED_NOTES))
data=dict(start=list(START),finished=list(FINISHED),speed=SPEED,bought=BOUGHT_ROWS,drawn=DRAWN,mesh={k:mesh[k] for k in sorted(used)},acc=accessories(scenes,PL),scenes=scenes,order=ids,car=car,hw={k:dict(typ=h['typ'],pos=h['pos'],dir=h['dir'],frm=h['frm'],out=h['out'],lab=h['lab'],at=h.get('at'),first=h.get('first'),mv=h.get('mv'),mvs=h.get('mvs')) for k,h in H.items()},drive=[dict(p,t=[round(a+b,3) for a,b in zip(p['t'],CH)],sp=[[round(a+b,3) for a,b in zip(p['sp'][0],CH)],*p['sp'][1:]]) for p in DRIVE],move={k:[[[[round(q,5) for r in m[0] for q in r],[round(q,3) for q in m[1]]] for m in row] for row in v] for k,v in MOVE.items()},sus=SUS,ch=list(CH),col=COL,len=LEN)
pr='<section><h2>%s</h2><p>%s</p></section>'%(E(START[0]),E(START[1]).replace('\n',' '))+''.join('<section><h2>%d. %s</h2>%s<p>Print %s. Inserts: %s. Screws: %s. Nuts and more: %s</p><ol>%s</ol></section>'%(i+1,E(s['name']),OPT.get(s['id'],''),('plates ' if ' and ' in s['plate'] else 'plate ')+s['plate'],E(s['ins']),E(s['scr']),E(', '.join(x for x in (s['nut'],s.get('extra')) if x and not (x=='None' and s.get('extra')))),''.join('<li><b>%s.</b> %s%s</li>'%(E(q['t']),E(q['d']).replace('\n',' '),' <i>%s</i>'%E(q['warn']) if q['warn'] else '') for q in s['steps'])) for i,s in enumerate(S))+'<section><h2>%s</h2><p>%s</p>%s</section>'%(E(FINISHED[0]),E(FINISHED[1]),SPEED)
t=open('tpl3.html').read()
TPU_FOR=[(FRONT_BUMPER_PLATE,'front bumper'),(tpu_plate('shovel'),'V snow shovel'),(tpu_plate('plow'),'plow edge strips')]
TPU=', '.join('%d g for the %s'%(GRAMS[n],w) for n,w in TPU_FOR)
for a,b in(('%%TPU%%',TPU),('%%BUY%%',rows),('%%BOUGHT%%',BOUGHT),('%%CURRENCY%%',CURRENCY),('%%BOM%%',html.escape(BOM)),('%%PLATES%%',PLATES),('%%PLATE_COUNT%%',str(len(PL))),('%%PRINT%%',pr),('%%APP%%',open('app.js').read()),('%%DATA%%',json.dumps(data,separators=(',',':')).replace('</','<\\/'))): assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
open('../assembly-guide.html','w').write(t); print(len(t)//1024,'KB',sum(len(s['steps']) for s in S),'steps')
