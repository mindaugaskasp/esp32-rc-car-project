# Turns a binary STL half a turn about the upright axis, where it stands.
# python3 -I rot180.py IN.stl OUT.stl
import struct,sys
b=open(sys.argv[1],'rb').read(); n=struct.unpack('<I',b[80:84])[0]; out=bytearray(b[:84])
for i in range(n):
    v=list(struct.unpack('<12f',b[84+50*i:132+50*i]))
    for k in range(0,12,3): v[k],v[k+1]=-v[k],-v[k+1]
    out+=struct.pack('<12f',*v)+b[132+50*i:134+50*i]
open(sys.argv[2],'wb').write(out)
