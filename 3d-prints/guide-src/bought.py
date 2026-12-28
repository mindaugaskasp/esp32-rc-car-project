import re,html,math,os
PARTS_TXT=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','parts.txt')
BOM='https://github.com/HydranceAK/Upgraded-100km-h-3d-Printed-RC-Car/blob/main/BOM%20For%203d%20Printed%20RC%20Car.csv'
# what the page shows of parts.txt: whole groups, single rows of other groups, and whether the lines outside any group ("Miscellaneous and shipping") are shown
SHOWN_GROUPS=('CAR',)
SHOWN_ROWS=('Voltage sensor modules 30k/7.5k, pack of 5 (2 used)',)
SHOWN_EXTRAS=False
# everything below is keyed by a part's name exactly as parts.txt writes it, without a closing "(N needed)"; names and prices are never copied here
GEAR_ROW='Spur gear (64T used)'   # this row's name in parts.txt, in one place because it may change
BOARD='ESP32-S3-DevKitC-1 board (WROOM-1U) with antenna'; POWER='3650 3900KV brushless motor + 60A ESC set'; SERVO='Steering servo, 25 kg'; WHEELS='Wheels and rims 130 mm, set of 4'
BONES='Wheel drive shafts (dog bones 89.5 mm) with stub axles, set of 4'; SHOCKS='Shock absorbers, front and rear, set of 4'; SMALL_BEARING='Ball bearings MR105-2RS, 5 x 10 x 4 mm, pack of 10'; COUPLERS='Shaft couplers 5 mm to 5 mm, pack (2 used)'; ROD='Carbon rod 5 mm (center shaft), pack of 5 (1 used)'
# filament rows: parts.txt prices the spools it says are needed, "(N needed)", or one. The page counts the spools from the grams of the plates that print in each material, and warns when parts.txt says another number
SPOOLS={'PETG filament, SUNLU 1.75 mm, 1 kg spool':'PETG','TPU 95A filament, SUNLU 1.75 mm, 1 kg spool':'TPU 95A'}; SPOOL_GRAMS=1000; SPOOL_SPARE=.1    # a total within SPOOL_SPARE of a full spool takes one more
A=lambda asin:[('Amazon','https://www.amazon.de/dp/'+asin)]
X=lambda number:[('AliExpress','https://www.aliexpress.com/item/%s.html'%number)]
LINKS={
 BOARD:A('B0GZGYJWK5'),
 'Waveshare ESP32-S3-DevKitC-1 board':[('Waveshare','https://www.waveshare.com/esp32-s3-dev-kit-n8r8.htm')],
 POWER:A('B08GY2L7LL'),
 SERVO:A('B0G7GKDVB7'),
 'Differentials, front and rear (2)':X('32747412687'),
 'Pinion gear set':X('1005013582258249'),
 GEAR_ROW:X('32852070235'),
 BONES:X('1005006387187568'),
 WHEELS:X('1005005124836140'),
 'Wheel hex adapters 12 mm, set of 4':A('B097C5C4CQ'),
 COUPLERS:X('4000196552485'),
 ROD:X('1005004399707115'),
 SHOCKS:A('B08GLZMC23'),
 SMALL_BEARING:A('B0DNJTWMMX'),
 'Ball bearings 6700-2RS, 10 x 15 x 4 mm, pack of 10':A('B0DNKJ53FB'),
 'Ball bearings MR2010ZZ, 10 x 20 x 6 mm, set':A('B08HXRWQ6H'),
 'PETG filament, SUNLU 1.75 mm, 1 kg spool':A('B07TJDTJZD'),
 'TPU 95A filament, SUNLU 1.75 mm, 1 kg spool':A('B0BXP11SYL'),
}
NOTES={
 GEAR_ROW:'Choose the size to suit your gearing.',
 POWER:'Any motor and ESC that fit the mounts will do.',
 COUPLERS:'They join the center shaft to the front differential and to the big gear’s shaft.',
 SMALL_BEARING:'One goes into each front hub.',
}
# rows whose counts stand in another table of the same page: (that table's id, the words of the link)
SCREWS=('screws','See the screw table'); ALSO=('also','See Also needed')
SEE={'M3 cap-head screw assortment':SCREWS,'M4 cap-head screw assortment':SCREWS,'Heat inserts Ruthex RX-M3x5.7 and RX-M4x8.1':SCREWS,'M3 lock nuts':SCREWS,'M3 and M4 washers':SCREWS,
 'Hook-and-loop straps':ALSO,'Cable ties':ALSO,'Foam tape, 1 mm':ALSO}
# which row a drawn bought part belongs to, by the name of its mesh in the 3D guide. Printed parts have no entry
DIFFS='Differentials, front and rear (2)'
DRAWN={'board':BOARD,'jack':BOARD,'antenna':BOARD,'esc':POWER,'motor':POWER,'battery':'2S-3S LiPo battery','sx_servo':SERVO,'sx_servo_arm':SERVO,'spur':GEAR_ROW,'pinion':'Pinion gear set',
 'dr_diff':DIFFS,'dr_input':DIFFS,'dr_bone':BONES,'sx_axle':BONES,'dr_tire':WHEELS,'dr_rim':WHEELS,'sx_wheel':WHEELS,'dr_shaft':ROD,'coupler':COUPLERS,
 'sh_rod':SHOCKS,'sh_body':SHOCKS,'sh_spring':SHOCKS,'sx_big':'Ball bearings 6700-2RS, 10 x 15 x 4 mm, pack of 10','sx_small':SMALL_BEARING}
PRICED=re.compile(r'^(.*\S)\s+(\d+\.\d\d|-)(\s*\*)?\s*$')
COUNTED=re.compile(r'\s*\((\d+)\)$')
NEEDED=re.compile(r'\s*\((\d+) needed\)$')
slug=lambda name:'part-'+re.sub(r'[^a-z0-9]+','-',name.lower()).strip('-')
def read_parts(path=PARTS_TXT):
    lines=open(path).read().splitlines()
    currency=re.search(r'\(([A-Z]{3})\b',lines[0]).group(1)
    rows=[]; group=None; unparsed=[]
    for line in lines[1:]:
        if not line.strip(): continue
        m=PRICED.match(line)
        if not m:
            if line.strip().isupper() and line==line.strip(): group=line.strip()
            else: unparsed.append(line)
            continue
        name,price,star=m.group(1),m.group(2),bool(m.group(3)); price=None if price=='-' else price
        if name=='Subtotal': rows.append(dict(kind='sum',price=price,group=group)); group=None
        elif name.upper()=='TOTAL': rows.append(dict(kind='total',price=price))
        elif group is None: rows.append(dict(kind='extra',name=name,price=price,star=star))
        else:
            n=NEEDED.search(name); name=NEEDED.sub('',name); c=COUNTED.search(name)
            rows.append(dict(kind='part',key=name,id=slug(name),name=COUNTED.sub('',name),count=int(c.group(1)) if c else 1 if price else None,needed=int(n.group(1)) if n else 1,price=price,star=star,links=LINKS.get(name,[]),group=group,note=NOTES.get(name),see=SEE.get(name)))
    return currency,rows,unparsed
def check_sums(rows):
    bad=[]; run=0; subs=0; extra=0
    for r in rows:
        if r['kind']=='part': run+=float(r['price'] or 0)
        if r['kind']=='extra': extra+=float(r['price'] or 0)
        if r['kind']=='sum':
            if abs(run-float(r['price']))>.005: bad.append('%s subtotal %s, rows add up to %.2f'%(r['group'],r['price'],run))
            subs+=float(r['price']); run=0
        if r['kind']=='total' and abs(subs+extra-float(r['price']))>.005: bad.append('total %s, subtotals and extras add up to %.2f'%(r['price'],subs+extra))
    return bad
def spools(grams):
    n=max(1,math.ceil(grams/SPOOL_GRAMS)); return n+1 if grams>n*SPOOL_GRAMS*(1-SPOOL_SPARE) else n
def bought(filament):
    # filament: grams printed in each material. Returns the table's rows as html, the currency, the shown rows as data for the 3D guide's bubble, and which row each drawn mesh belongs to
    currency,rows,unparsed=read_parts(); parts=[r for r in rows if r['kind']=='part']; names=[r['key'] for r in parts]
    bad=check_sums(rows)      # parts.txt's own sums, before the spools are counted
    for r in parts:
        if r['key'] not in SPOOLS: continue
        g=filament[SPOOLS[r['key']]]; n=spools(g)
        if n!=r['needed']: bad.append('%s: the plates need %d, the row prices %d'%(r['key'],n,r['needed']))
        r.update(count=n,name='%s (about %d g used)'%(r['name'],g),price='%.2f'%(float(r['price'])/r['needed']*n))
    missing=[k for k in list(LINKS)+list(NOTES)+list(SEE)+list(SHOWN_ROWS)+list(DRAWN.values())+list(SPOOLS) if k not in names]
    assert not missing,('parts.txt has no row named',missing)
    assert len({r['id'] for r in parts})==len(parts)
    shown=[r for r in parts if r['group'] in SHOWN_GROUPS or r['key'] in SHOWN_ROWS]+([r for r in rows if r['kind']=='extra'] if SHOWN_EXTRAS else [])
    E=html.escape; money=lambda r: '' if r['price'] is None else r['price']+(' *' if r['star'] else '')
    out=[]
    for r in shown:
        if r['kind']=='extra': out.append('<tr><td>%s</td><td></td><td class="p">%s</td><td></td></tr>'%(E(r['name']),money(r))); continue
        small=''.join('<small>%s</small>'%s for s in ([E(r['note'])] if r['note'] else [])+(['<a href="#%s">%s</a>'%r['see']] if r['see'] else []))
        out.append('<tr id="%s"><td>%s%s</td><td>%s</td><td class="p">%s</td><td>%s</td></tr>'%(r['id'],E(r['name']),small,r['count'] or '',money(r),', '.join('<a href="%s" target="_blank" rel="noopener">%s</a>'%(E(u),E(t)) for t,u in r['links'])))
    out.append('<tr class="total"><td>Total</td><td></td><td class="p">%.2f</td><td></td></tr>'%sum(float(r['price'] or 0) for r in shown))
    for w in ['parts.txt line not understood: '+u for u in unparsed]+['parts.txt: '+b for b in bad]: print('WARNING',w)
    listed=[r for r in shown if r['kind']=='part']; ids={r['key']:r['id'] for r in listed}
    hidden=[m for m,k in DRAWN.items() if k not in ids]; assert not hidden,('drawn parts whose row the page does not show',hidden)
    print('parts list: %d rows shown, %d with a link, %d without, %d without a price'%(len(listed),sum(1 for r in listed if r['links']),sum(1 for r in listed if not r['links']),sum(1 for r in listed if r['price'] is None)))
    data=[dict(id=r['id'],name=r['name'],links=[list(l) for l in r['links']]) for r in listed]
    return ''.join(out),currency,data,{m:ids[k] for m,k in DRAWN.items()}
