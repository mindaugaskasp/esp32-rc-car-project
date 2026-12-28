# the Accessories page: one entry for each optional add-on in the print file. Run by build.py after the scenes and the plates exist.
# id: the chapter that fits it. show: the chapter's printed pieces that belong to it. view: where its picture is taken from, as (turn, height) in degrees.
# step and hw: the step whose pieces are drawn, and the hardware drawn with them, where the chapter's last step and all its hardware would be wrong.
ACC=[
 dict(id='phone',name='Phone stand',what='Holds a phone for filming. The stand slides out of the rail on the brace.',mat='PETG',plates=[17,9],view=(-52,24),show=['acc_rail','phone_base','knob','phone_holder','phone_jaw']),
 dict(id='spoiler',name='Rear spoiler',what='A wing on the rear gearbox.',mat='PETG',plates=[16],view=(-58,22),show=['spoiler']),
 dict(id='bumper',name='Front bumper',what='Folds up in a crash and springs back. Its ends reach past the front tires.',mat='TPU 95A',plates=[15],view=(128,38),show=['bumper']),
 dict(id='shovel',name='V snow shovel',what='Parts snow to both sides. Goes on in place of the front bumper.',mat='TPU 95A',plates=[19],view=(128,26),show=['shovel_v','screw_knob']),
 dict(id='plow',name='Snow plow',what='Clears a strip of fresh snow, straight or to either side. Goes on in place of the front bumper.',mat='PETG and TPU 95A',plates=[20,21,22],view=(128,26),show=['plough_mount','plough_swivel','plough_frame','plough_blade','plough_edge'],step=7,hw=['pl_wash','pl_scr','pl_ton','pl_tonn','pl_hin1','pl_hin2','pl_hnut1','pl_hnut2','pl_hnut','pl_hscr','pl_ang'])]
def _minutes(t):
    h,m=(t.split(' h ')+['0 min'])[:2] if ' h ' in t else ('0',t); return int(h)*60+int(m.split(' ')[0])
def _span(n): return ('%d h %d min'%divmod(n,60)) if n>=60 else '%d min'%n
def accessories(scenes,PL):
    by={p[0]:p for p in PL}; out=[]
    for a in ACC:
        s=scenes[a['id']]; last=a.get('step',len(s['steps'])-1); pl=sorted(a['plates'])
        parts=[dict(m=p['m'],c=p['c'],t=p['t'],r=p['r']) for p in s['parts'] if p['m'] in a['show'] and (p['steps'] is None or last in p['steps'])]
        assert {p['m'] for p in parts}==set(a['show']),(a['id'],[p['m'] for p in parts])
        assert all(a['id'] in by[n][4] for n in pl),a['id']
        out.append(dict(id=a['id'],name=a['name'],what=a['what'],az=a['view'][0],el=a['view'][1],parts=parts,hw=a.get('hw') or [k for q in s['steps'] for k in q['hw']],
            facts='%s · %s · %d g'%(a['mat'],_span(sum(_minutes(by[n][2]) for n in pl)),sum(by[n][3] for n in pl)),
            plate=('Plate %d'%pl[0]) if len(pl)==1 else 'Plates '+', '.join(str(n) for n in pl[:-1])+' and %d'%pl[-1],rows=pl))
    return out
