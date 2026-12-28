# the motor's small gear as its own mesh. The gear keeps the teeth and hub of the old motor mesh; the motor is rebuilt as can, neck and a whole shaft, so it is complete without the gear
# python3 split_pinion.py   (reads mesh-sources/motor_with_gear.stl, writes into stl/)
import numpy as np, math, struct, os
D=os.path.dirname(os.path.abspath(__file__))+'/'
GEAR_FROM,GEAR_TO=-16.5,-4.5      # the gear along the shaft, in the motor's own axes: teeth, then the hub
def load(f):
    b=open(f,'rb').read(); n=struct.unpack('<I',b[80:84])[0]
    return np.frombuffer(b[84:],dtype=np.dtype([('n','<3f4'),('v','<9f4'),('a','<u2')]),count=n)['v'].reshape(-1,3,3).astype(float)
def save(n,T): T=np.array(T,float); open(D+'stl/'+n+'.stl','wb').write(b'\0'*80+struct.pack('<I',len(T))+b''.join(struct.pack('<12fH',0,0,0,*t.reshape(-1),0) for t in T))
def cylinder(r,z0,z1,n=72):
    T=[]
    for k in range(n):
        a,b=2*math.pi*k/n,2*math.pi*(k+1)/n; p,q=(r*math.cos(a),r*math.sin(a)),(r*math.cos(b),r*math.sin(b))
        T+=[[[*p,z0],[*q,z0],[*q,z1]],[[*p,z0],[*q,z1],[*p,z1]],[[0,0,z1],[*p,z1],[*q,z1]],[[0,0,z0],[*q,z0],[*p,z0]]]
    return T
def scaled(T,k): return [[[p[0]*k[0],p[1]*k[1],p[2]*k[2]] for p in t] for t in T]
def box(lo,hi):
    c=[[(hi if i>>j&1 else lo)[j] for j in range(3)] for i in range(8)]; F=[(0,2,3,1),(4,5,7,6),(0,1,5,4),(2,6,7,3),(0,4,6,2),(1,3,7,5)]
    return [t for a,b,cc,d in F for t in ([c[a],c[b],c[cc]],[c[a],c[cc],c[d]])]
if __name__=='__main__':
    old=load(D+'mesh-sources/motor_with_gear.stl'); z=old[:,:,2]; gear=old[(z.min(1)>=GEAR_FROM-1e-6)&(z.max(1)<=GEAR_TO+1e-6)]
    save('pinion',gear); save('motor',cylinder(18,0,50,96)+cylinder(6.5,-4,0,48)+cylinder(1.6,-17,0,24))
    # the 2.5 mm hex key: the 3 mm key's shape with a thinner bar
    save('x_key25',scaled(load(D+'stl/x_key.stl'),(2.5/3,1,2.5/3)))
    # a strip of thin paper, 0.1 mm thick, hanging between the gears: x across it, z along it
    save('paper',box((-.05,-3.5,-14),(.05,3.5,50)))
    print('pinion',len(gear),'triangles')
