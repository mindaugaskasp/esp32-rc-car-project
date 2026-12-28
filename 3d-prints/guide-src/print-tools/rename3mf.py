# Renames objects (and their parts) in the print file; geometry, places and settings stay.
# python3 -I rename3mf.py SRC DST "Old name=New name" ...
import zipfile,sys,html
z=zipfile.ZipFile(sys.argv[1]); ms=z.read('Metadata/model_settings.config').decode()
for pair in sys.argv[3:]:
    old,new=pair.split('=',1); a='<metadata key="name" value="%s"/>'%html.escape(old,quote=True); n=ms.count(a); assert n>=1,old
    ms=ms.replace(a,'<metadata key="name" value="%s"/>'%html.escape(new,quote=True)); print(n,'x',old,'->',new)
with zipfile.ZipFile(sys.argv[2],'w',zipfile.ZIP_DEFLATED) as out:
    for i in z.infolist(): out.writestr(i,ms if i.filename=='Metadata/model_settings.config' else z.read(i.filename))
