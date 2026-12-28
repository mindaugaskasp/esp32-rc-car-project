# the coil-over shock as three pieces, so it can telescope: rod with the lower eye and spring seat, body with the upper eye, and the spring
# rough: a stand-in drawn to fit between the car's screw holes. Its sizes are not measured from the real shock
import math
FREE=110.2      # between the eyes with the spring relaxed: the longest the shocks get over the travel shown
SEAT=14.5       # lower eye to the spring's lower seat
COLLAR=39.      # upper eye down to the spring's upper seat
SPRING=FREE-SEAT-COLLAR
if __name__=='__main__':
    import numpy as np, struct, os
    D=os.path.join(os.path.dirname(os.path.abspath(__file__)),'stl','')
    def save(n,T):
        T=np.array(T,float); a=np.linalg.norm(np.cross(T[:,1]-T[:,0],T[:,2]-T[:,0]),axis=1); T=T[a>1e-7]; open(D+n+'.stl','wb').write(b'\0'*80+struct.pack('<I',len(T))+b''.join(struct.pack('<12fH',0,0,0,*t.reshape(-1),0) for t in T))
    quad=lambda a,b,c,d:[[a,b,c],[a,c,d]]
    def lathe(P,n=28):      # profile of (radius, height), turned about z
        T=[]
        for i in range(len(P)):
            a,b=P[i],P[(i+1)%len(P)]
            for k in range(n):
                u,v=2*math.pi*k/n,2*math.pi*(k+1)/n; f=lambda p,t:[p[0]*math.cos(t),p[0]*math.sin(t),p[1]]; T+=quad(f(a,u),f(b,u),f(b,v),f(a,v))
        return T
    def eye(z,n=20):        # the eye's screw lies along y
        T=[]
        for k in range(n):
            a,b=[(4.4*math.cos(2*math.pi*j/n),4.4*math.sin(2*math.pi*j/n)) for j in(k,k+1)]
            T+=quad([a[0],-4,a[1]+z],[b[0],-4,b[1]+z],[b[0],4,b[1]+z],[a[0],4,a[1]+z])+[[[0,4,z],[a[0],4,a[1]+z],[b[0],4,b[1]+z]],[[0,-4,z],[b[0],-4,b[1]+z],[a[0],-4,a[1]+z]]]
        return T
    # the rod reaches 21 mm into the body at full length, so it never shows a gap
    save('sh_rod',lathe([(0,4),(1.6,4),(1.6,12),(9,12),(9,SEAT),(1.6,SEAT),(1.6,FREE-38),(0,FREE-38)])+eye(0))
    save('sh_body',lathe([(0,-59),(6,-59),(6,-COLLAR),(9.2,-COLLAR),(9.2,-36),(6,-36),(6,-13),(7.5,-13),(7.5,-6),(2.5,-6),(2.5,-3),(0,-3)])+eye(0))
    NS,NW,RC,RW,TURNS=150,8,7.6,1.1,6.5; SP=[]
    def ring(k):
        t=2*math.pi*TURNS*k/NS; c=np.array([RC*math.cos(t),RC*math.sin(t),SPRING*k/NS]); e1=np.array([math.cos(t),math.sin(t),0.]); e2=np.array([0,0,1.])
        return [list(c+RW*(math.cos(2*math.pi*j/NW)*e1+math.sin(2*math.pi*j/NW)*e2)) for j in range(NW)]
    for k in range(NS):
        A,B=ring(k),ring(k+1)
        for j in range(NW): SP+=quad(A[j],A[(j+1)%NW],B[(j+1)%NW],B[j])
    save('sh_spring',SP); print('shock pieces written: free length',FREE,'spring',SPRING,'solid at',TURNS*2*RW)
