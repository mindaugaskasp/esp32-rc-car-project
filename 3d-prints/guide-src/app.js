(function(){
"use strict";
var D=JSON.parse(document.getElementById('data').textContent),$=function(i){return document.getElementById(i)};
// ---- drawing with WebGL
function bytes(s){var b=atob(s),a=new Uint8Array(b.length);for(var i=0;i<b.length;i++)a[i]=b.charCodeAt(i);return a.buffer}
var glc=$('gl'),gl=glc.getContext('webgl',{alpha:true,antialias:true,premultipliedAlpha:true});
var VS='attribute vec3 p;attribute vec3 n;uniform vec3 lo,t;uniform float s;uniform mat3 r;uniform mat4 vp;varying vec3 vn;void main(){vec3 q=r*(lo+p*s)+t;vn=r*n;gl_Position=vp*vec4(q,1.);}';
var FS='precision mediump float;varying vec3 vn;uniform vec4 c;uniform vec3 eye;uniform float flat_;void main(){vec3 n=normalize(vn);float a=max(dot(n,normalize(eye+vec3(.35,.25,.9))),0.);float b=max(dot(n,normalize(eye+vec3(-.8,.3,-.2))),0.);float l=mix(.42+.5*a+.18*b,1.,flat_);gl_FragColor=vec4(c.rgb*l*c.a,c.a);}';
var pr,loc={},buf={},edge=null;
// the outline of chosen pieces: they are drawn into a mask, and every point near the mask but not on it gets the page's accent color with a thin white rim
var QVS='attribute vec2 p;varying vec2 uv;void main(){uv=p*.5+.5;gl_Position=vec4(p,0.,1.);}';
var QFS='precision mediump float;uniform sampler2D mask;uniform vec2 px;uniform vec3 ink;varying vec2 uv;void main(){float own=texture2D(mask,uv).a,ring=0.,rim=0.;for(int i=0;i<12;i++){float a=float(i)*.5235988;vec2 d=vec2(cos(a),sin(a))*px;ring=max(ring,max(texture2D(mask,uv+d*3.).a,texture2D(mask,uv+d*1.5).a));rim=max(rim,texture2D(mask,uv+d*4.5).a);}ring*=1.-own;rim=max(rim*(1.-own)-ring,0.)*.85;gl_FragColor=vec4(ink*ring+vec3(rim),ring+rim);}';
var INK=[.561,.298,.22];
var PANE=.6,PANE_EDGE=.95;      // the car's own frame is a tinted pane: this much of it covers what lies behind, and its edges are drawn nearly whole
function sh(t,x){var o=gl.createShader(t);gl.shaderSource(o,x);gl.compileShader(o);if(!gl.getShaderParameter(o,gl.COMPILE_STATUS))throw gl.getShaderInfoLog(o);return o}
function program(vs,fs){var o=gl.createProgram();gl.attachShader(o,sh(gl.VERTEX_SHADER,vs));gl.attachShader(o,sh(gl.FRAGMENT_SHADER,fs));gl.bindAttribLocation(o,0,'p');gl.linkProgram(o);return o}
function startGL(){var q=program(QVS,QFS),corners=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,corners);gl.bufferData(gl.ARRAY_BUFFER,new Float32Array([-1,-1,1,-1,-1,1,1,1]),gl.STATIC_DRAW);
edge={pr:q,corners:corners,mask:null,px:gl.getUniformLocation(q,'px'),ink:gl.getUniformLocation(q,'ink')};pr=program(VS,FS);gl.useProgram(pr);buf={};
['lo','t','s','r','vp','c','eye','flat_'].forEach(function(k){loc[k]=gl.getUniformLocation(pr,k)});loc.p=gl.getAttribLocation(pr,'p');loc.n=gl.getAttribLocation(pr,'n');gl.enableVertexAttribArray(loc.p)}
if(gl){startGL();glc.addEventListener('webglcontextlost',function(e){e.preventDefault()});glc.addEventListener('webglcontextrestored',function(){startGL();wake()})}else $('nogl').hidden=false;
function mesh(k){if(buf[k])return buf[k];var m=D.mesh[k],b={n:m.n,k:m.k};[['p',m.p],['m',m.m],['l',m.l]].forEach(function(x){b[x[0]]=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,b[x[0]]);gl.bufferData(gl.ARRAY_BUFFER,bytes(x[1]),gl.STATIC_DRAW)});return buf[k]=b}
function rgb(h){return[1,3,5].map(function(i){return parseInt(h.substr(i,2),16)/255})}
function add(a,b,k){k=k===undefined?1:k;return[a[0]+b[0]*k,a[1]+b[1]*k,a[2]+b[2]*k]}
function dot(p,q){return p[0]*q[0]+p[1]*q[1]+p[2]*q[2]}
function mul(R,v){return R?[dot(R[0],v),dot(R[1],v),dot(R[2],v)]:v}
function col(R){return R?[R[0][0],R[1][0],R[2][0],R[0][1],R[1][1],R[2][1],R[0][2],R[1][2],R[2][2]]:[1,0,0,0,1,0,0,0,1]}
// ---- moving the finished car: steering in degrees, suspension travel in mm (pressed in is positive), and how far the motor has turned
var steer=0,susp=0,phi=0,spinning=false,pull=null,xray=false,ride=0;
function mm(A,B){return[0,1,2].map(function(i){return[0,1,2].map(function(k){return A[i][0]*B[0][k]+A[i][1]*B[1][k]+A[i][2]*B[2][k]})})}
var I3=[[1,0,0],[0,1,0],[0,0,1]];
function about(u,a){var c=Math.cos(a),s=Math.sin(a),k=1-c;return[[c+u[0]*u[0]*k,u[0]*u[1]*k-u[2]*s,u[0]*u[2]*k+u[1]*s],[u[1]*u[0]*k+u[2]*s,c+u[1]*u[1]*k,u[1]*u[2]*k-u[0]*s],[u[2]*u[0]*k-u[1]*s,u[2]*u[1]*k+u[0]*s,c+u[2]*u[2]*k]]}
// a group's place: a table with a row for each wheel travel and, in a row, an entry for each steering angle. A table with one row or one entry does not depend on that
function between(L,x){x*=L.length-1;var i=Math.max(0,Math.min(L.length-2,Math.floor(x)));return[L[i],L[Math.min(L.length-1,i+1)],x-i]}
function blend(A,B,f){return[0,1].map(function(n){return A[n].map(function(v,k){return v+(B[n][k]-v)*f})})}
function rig(g){var S=D.sus,rows=between(D.move[g],(susp-S.lo)/(S.hi-S.lo)),at=function(row){var e=between(row,(steer+20)/40);return blend(e[0],e[1],e[2])},m=blend(at(rows[0]),at(rows[1]),rows[2]),R=m[0];return{r:[R.slice(0,3),R.slice(3,6),R.slice(6,9)],d:m[1]}}
// the wheels stand on the road, so the car's body sinks and rises instead: how far the wheels' centres have moved against the body
function lift(){if(!now.move||!susp)return 0;var s=0,n=0,C=D.ch;D.drive.forEach(function(p){if(p.m!=='dr_tire'||!p.mv)return;var c=add(p.t,mul(p.r,[15,0,0])),g=rig(p.mv);s+=dot(g.r[2],add(c,C,-1))+g.d[2]+C[2]-c[2];n++});return n?s/n:0}
function travel(){var S=D.sus,n=function(v){return Math.abs(v).toFixed(1)},by=function(L){var e=between(L,(susp-S.lo)/(S.hi-S.lo));return e[0]+(e[1]-e[0])*e[2]},f=by(S.f),r=by(S.r);
$('travel').textContent=susp?'Body '+n(lift())+' mm '+(susp>0?'lower':'higher')+' · shocks '+n(f)+' mm '+(f<0?'shorter':'longer')+' in front, '+n(r)+' mm at the rear':''}
// where a piece sits now. o: its place in the drawing, T: how far the steering's own axes are moved there
function moved(p,o,T){var t=o.t,R=o.r;if(p.sp&&phi){var Q=about(p.sp[1],phi*p.sp[2]);t=add(mul(Q,add(t,p.sp[0],-1)),p.sp[0]);R=mm(Q,R||I3)}
if(p.mv&&(steer||susp)){var g=rig(p.mv);t=add(add(mul(g.r,add(t,T,-1)),g.d),T);R=mm(g.r,R||I3)}return{t:t,r:R}}
function canMove(q){return q.kind==='end'||q.kind==='step'&&q.id==='steering'&&q.i===D.scenes.steering.steps.length-1}
var Z={'0,0,1':null,'0,0,-1':[[1,0,0],[0,-1,0],[0,0,-1]],'1,0,0':[[0,0,1],[0,1,0],[-1,0,0]],'-1,0,0':[[0,0,-1],[0,1,0],[1,0,0]],'0,1,0':[[1,0,0],[0,0,1],[0,-1,0]],'0,-1,0':[[1,0,0],[0,0,-1],[0,1,0]]};
function ZR(d){var k=d.join(',');if(!(k in Z)){var n=d,x=Math.abs(n[1])<.99?[n[2],0,-n[0]]:[1,0,0],l=Math.hypot(x[0],x[1],x[2]);x=x.map(function(v){return v/l});var y=[n[1]*x[2]-n[2]*x[1],n[2]*x[0]-n[0]*x[2],n[0]*x[1]-n[1]*x[0]];Z[k]=[0,1,2].map(function(i){return[x[i],y[i],n[i]]})}return Z[k]}
function put(k,c,al,t,R,ghost,edge){var m=D.mesh[k],b=mesh(k);gl.uniform3fv(loc.lo,m.lo);gl.uniform1f(loc.s,m.s);gl.uniform3fv(loc.t,t);gl.uniformMatrix3fv(loc.r,false,col(R));
gl.uniform1f(loc.flat_,0);gl.uniform4f(loc.c,c[0],c[1],c[2],al);gl.enableVertexAttribArray(loc.n);gl.bindBuffer(gl.ARRAY_BUFFER,b.p);gl.vertexAttribPointer(loc.p,3,gl.UNSIGNED_SHORT,false,0,0);gl.bindBuffer(gl.ARRAY_BUFFER,b.m);gl.vertexAttribPointer(loc.n,3,gl.BYTE,true,0,0);
gl.enable(gl.POLYGON_OFFSET_FILL);gl.polygonOffset(1,1);gl.drawArrays(gl.TRIANGLES,0,b.n);gl.disable(gl.POLYGON_OFFSET_FILL);
gl.uniform1f(loc.flat_,1);gl.disableVertexAttribArray(loc.n);gl.vertexAttrib3f(loc.n,0,0,1);if(ghost)gl.uniform4f(loc.c,.3,.35,.4,.1);else gl.uniform4f(loc.c,c[0]*.35,c[1]*.35,c[2]*.35,edge||al);
gl.bindBuffer(gl.ARRAY_BUFFER,b.l);gl.vertexAttribPointer(loc.p,3,gl.UNSIGNED_SHORT,false,0,0);gl.drawArrays(gl.LINES,0,b.k)}
// ---- the build as one timeline: a start, every step in order, and the finished car
var seq=[{kind:'start',title:D.start[0],text:D.start[1]}];
D.order.forEach(function(id,si){D.scenes[id].steps.forEach(function(s,i){seq.push({kind:'step',id:id,si:si,i:i,s:s,title:s.t,text:s.d,warn:s.warn})})});
seq.push({kind:'end',title:D.finished[0],text:D.finished[1],more:D.speed,tips:'Click a name in the picture to go to that part.\nSteer it, press its suspension in or spin its wheels with the controls below the car, or pull a wheel.\nTurn on See through to watch the shafts and gears.\nThe wheel speed is approximate.'});
var N=seq.length,time=0,goal=null,playing=false,cur=-1,rest='ghost',labels=true,tags=[],calm=matchMedia('(prefers-reduced-motion: reduce)').matches;
var STEP=4.2;                                                    // seconds a step takes when it plays
function apart(f){var x=(f-.3)/.5;x=x<0?0:x>1?1:x;return 1-x*x*(3-2*x)}   // 1: pulled apart, 0: fitted
function shift(q){return q.s.at||D.scenes[q.id].at}
function partsOf(k){var q=seq[k];return q.kind==='step'?D.scenes[q.id].parts.filter(function(p){return !p.steps||p.steps.indexOf(q.i)>=0}):[]}
function hwOf(k){var q=seq[k];return q.kind==='step'?(q.s.hw||[]).map(function(n){return D.hw[n]}):[]}
function contextOf(k){var q=seq[k],si=q.kind==='step'?q.si:q.kind==='end'?1e3:-1,own={};partsOf(k).forEach(function(p){own[p.m]=1});if(q.kind==='step')D.scenes[q.id].hide.forEach(function(m){own[m]=1});
return D.car.filter(function(p){return(p.sec<si)&&(p.until===undefined||si<=p.until&&q.kind!=='end')&&!(q.kind==='step'&&own[p.m])})}
function pose(p,e,T){var t=add(p.t,p.ex,e),R=p.r;if(p.sw&&e){var a=p.sw[2]*e*Math.PI/180,u=p.sw[1],c=Math.cos(a),s=Math.sin(a),k=1-c,Q=[[c+u[0]*u[0]*k,u[0]*u[1]*k-u[2]*s,u[0]*u[2]*k+u[1]*s],[u[1]*u[0]*k+u[2]*s,c+u[1]*u[1]*k,u[1]*u[2]*k-u[0]*s],[u[2]*u[0]*k-u[1]*s,u[2]*u[1]*k+u[0]*s,c+u[2]*u[2]*k]];
t=add(mul(Q,add(t,p.sw[0],-1)),p.sw[0]);R=R||[[1,0,0],[0,1,0],[0,0,1]];R=[0,1,2].map(function(i){return[0,1,2].map(function(j){return Q[i][0]*R[0][j]+Q[i][1]*R[1][j]+Q[i][2]*R[2][j]})})}return{t:add(t,T),r:R}}
var now={};
// ---- a step that plays a procedure: its pieces follow tracks, lists of [seconds, value], over the step's own time
function playOf(k){var q=seq[Math.max(0,Math.min(N-1,Math.floor(k)))];return q.kind==='step'&&q.s.play||null}
function along(K,s){if(s<=K[0][0])return K[0][1];for(var i=1;i<K.length;i++)if(s<K[i][0]){var x=(s-K[i-1][0])/(K[i][0]-K[i-1][0]),f=x*x*(3-2*x),a=K[i-1][1],b=K[i][1];return typeof a==='number'?a+(b-a)*f:a.map(function(v,j){return v+(b[j]-v)*f})}return K[K.length-1][1]}
function within(W,s){return !!W&&W.some(function(w){return s>=w[0]&&s<w[1]})}
// a piece's place s seconds into the step: turned about its track's axis (tk.a, in degrees, about tk.ax), then moved (tk.d)
function played(tk,o,s,T){var t=o.t,R=o.r;if(tk.a){var c=add(tk.ax[0],T),Q=about(tk.ax[1],along(tk.a,s)*Math.PI/180);t=add(mul(Q,add(t,c,-1)),c);R=mm(Q,R||I3)}return{t:tk.d?add(t,along(tk.d,s)):t,r:R}}
// everything a frame draws apart from the hardware, in drawing order. Each piece has its place, whether it is solid, and for a bought part the row of the parts list it belongs to
function pieces(e){var q=seq[cur],T=now.T,s=now.s,mv=now.move,X=mv&&xray,full=q.kind!=='step'||rest==='solid',faint=rest!=='hide'||q.kind!=='step',out=[],at=function(p){return mv?moved(p,p,D.ch):p};
function take(p,o,solid,al,ghost,pane){out.push({m:p.m,c:p.c,t:o.t,r:o.r,solid:solid,al:al,ghost:ghost,pane:!!pane,id:D.drawn[p.m],hot:!!p.tk&&within(p.tk.hot,s)})}
now.ctx.forEach(function(p){var whole=X?!!(p.sp||p.mv&&!p.sg):full;if(whole&&p.own)take(p,at(p),false,PANE,false,true);else if(whole&&!p.g)take(p,at(p),true,1);else if(faint)take(p,at(p),false,p.g?.16:.065,true)});
if(mv)D.drive.forEach(function(p){take(p,at(p),!p.g,p.g?.34:1,false)});
now.parts.forEach(function(p){if(mv&&p.m==='sx_wheel'||p.tk&&p.tk.on&&!within(p.tk.on,s))return;var o;
if(!p.g){o=pose(p,e,T);if(mv)o=moved(p,o,T)}else if(rest==='hide'||!now.ctx.some(function(c){return c.m===p.m}))o={t:add(add(p.t,p.ex,e),T),r:p.r};else return;
take(p,p.tk?played(p.tk,o,s,T):o,!p.g,p.g?.22:1,!!p.g)});return out}
// ---- camera
var view={c:[0,125,-8],h:150,w:150,az:-38,el:38},aim=null,user={az:0,el:0,zoom:1,pan:[0,0,0]},keep=false;
function axes(az,el){var a=az*Math.PI/180,e=el*Math.PI/180,t=[Math.cos(e)*Math.cos(a),Math.cos(e)*Math.sin(a),Math.sin(e)],r=[-Math.sin(a),Math.cos(a),0];return{t:t,r:r,u:[t[1]*r[2]-t[2]*r[1],t[2]*r[0]-t[0]*r[2],t[0]*r[1]-t[1]*r[0]]}}
function boxOf(p){var m=D.mesh[p.m],P=[];for(var i=0;i<8;i++)P.push(add(mul(p.r,[i&1?m.hi[0]:m.lo[0],i&2?m.hi[1]:m.lo[1],i&4?m.hi[2]:m.lo[2]]),p.t));return P}
function off(h,e){return[h.frm[0]*h.out*e,h.frm[1]*h.out*e,h.frm[2]*h.out*e]}
function fit(k){var q=seq[k];if(q.kind!=='step')return{c:q.kind==='end'?[0,136,-14]:[0,130,-40],h:q.kind==='end'?205:150,w:q.kind==='end'?232:170,az:-38,el:q.kind==='end'?34:44};
var s=q.s,T=shift(q),o={az:s.cam[0],el:s.cam[1]};if(s.fit){o.c=add(s.fit.c,T);o.h=o.w=s.fit.r;return o}
var P=[];partsOf(k).forEach(function(p){if(!p.g)P=P.concat(boxOf(p))});hwOf(k).forEach(function(h){h.pos.forEach(function(v){P.push(add(v,off(h,1)))})});
var F=frameOf(P,o.az,o.el);o.c=add(F.c,T);o.w=F.w*1.2+8;o.h=F.h*1.3+8;return o}
// some points seen from an angle: the middle of the picture they make (c) and half its width and height. mid and R: the middle of their box and half its diagonal
function frameOf(P,az,el){var lo=[1e9,1e9,1e9],hi=[-1e9,-1e9,-1e9];P.forEach(function(v){for(var i=0;i<3;i++){lo[i]=Math.min(lo[i],v[i]);hi[i]=Math.max(hi[i],v[i])}});
var c=[0,1,2].map(function(i){return(lo[i]+hi[i])/2}),A=axes(az,el),a=[1e9,-1e9,1e9,-1e9];P.forEach(function(v){var d=add(v,c,-1),x=dot(d,A.r),y=dot(d,A.u);a=[Math.min(a[0],x),Math.max(a[1],x),Math.min(a[2],y),Math.max(a[3],y)]});
return{c:add(add(c,A.r,(a[0]+a[1])/2),A.u,(a[2]+a[3])/2),w:(a[1]-a[0])/2,h:(a[3]-a[2])/2,mid:c,R:Math.hypot(hi[0]-lo[0],hi[1]-lo[1],hi[2]-lo[2])/2}}
function turn(a,b){var d=(b-a)%360;return d>180?d-360:d<-180?d+360:d}
function camera(w,h,dt){var g=aim,k=calm?1:1-Math.exp(-dt*(goal===null?5:9)),az=g.az+user.az,el=Math.max(-89,Math.min(89,g.el+user.el)),c=add(g.c,user.pan);
var left=0;view.c=view.c.map(function(v,i){left=Math.max(left,Math.abs(c[i]-v));return v+(c[i]-v)*k});['h','w'].forEach(function(n){left=Math.max(left,Math.abs(g[n]-view[n]));view[n]+=(g[n]-view[n])*k});
var ka=drag?1:k,da=turn(view.az,az),de=el-view.el;left=Math.max(left,Math.abs(da),Math.abs(de));view.az+=da*ka;view.el+=de*ka;
var L=lens(view,user.zoom,w,h);now.vp=L.vp;now.eye=L.eye;now.from=L.from;now.unit=L.unit;now.A=L.A;return left>.05}
// what a camera shows: v has the point it looks at (c), half the height and width to fit (h, w) and its angles (az, el)
var FOCAL=3.6;
function lens(v,zm,w,h){var A=axes(v.az,v.el),t=A.t,r=A.r,u=A.u,f=FOCAL,asp=w/h,dist=Math.max(v.h,v.w/asp)*f/zm,n=Math.max(1,dist-520),far=dist+700,ex=add(v.c,t,dist);
var M=[r[0],u[0],t[0],0,r[1],u[1],t[1],0,r[2],u[2],t[2],0,-dot(r,ex),-dot(u,ex),-dot(t,ex),1],P=[f/asp,0,0,0,0,f,0,0,0,0,(far+n)/(n-far),-1,0,0,2*far*n/(n-far),0],o=[];
for(var i=0;i<4;i++)for(var j=0;j<4;j++){var q=0;for(var m=0;m<4;m++)q+=P[m*4+j]*M[i*4+m];o[i*4+j]=q}return{vp:o,eye:t,from:ex,unit:dist/f/h*2,A:A}}
function pt(v,w,h){var m=now.vp,W=m[3]*v[0]+m[7]*v[1]+m[11]*v[2]+m[15];return[(1+(m[0]*v[0]+m[4]*v[1]+m[8]*v[2]+m[12])/W)*w/2,(1-(m[1]*v[0]+m[5]*v[1]+m[9]*v[2]+m[13])/W)*h/2]}
// ---- one step's labels
function tag(text,cls,color){var b=document.createElement(cls==='jump'?'button':'span');b.className='tag '+cls;b.textContent=text;if(color)b.style.borderLeftColor=color;$('tags').appendChild(b);return b}
function enter(k){cur=k;var q=seq[k];now.parts=partsOf(k);now.hw=hwOf(k);now.old=q.kind==='step'?(q.s.old||[]).map(function(n){return D.hw[n]}):[];now.ctx=contextOf(k);now.T=q.kind==='step'?shift(q):[0,0,0];now.move=canMove(q);$('drive').hidden=!now.move;if(!now.move){steer=susp=0;$('steer').value=$('susp').value=0;travel();spinNow(false)}
var old=aim;aim=fit(k);if(keep&&old){user.az=turn(aim.az,old.az+user.az);user.el=old.el+user.el-aim.el}else{user.az=user.el=0}user.zoom=1;user.pan=[0,0,0];
$('tags').textContent='';tags=[];
if(q.kind==='end')D.car.forEach(function(p){if(p.id&&!tags.some(function(x){return x.go===p.id}))tags.push({b:tag(D.scenes[p.id].name,'jump'),p:p,go:p.id})});
else{now.hw.forEach(function(h){if(!h.lab)return;var one=/^\d+ ×/.test(h.lab),n=one||h.first?1:h.pos.length;for(var j=0;j<n;j++)tags.push({b:tag(h.lab,'screw',D.col[h.typ]),h:h,j:one?-1:j})});
(q.kind==='step'&&q.s.marks||[]).forEach(function(m){tags.push({b:tag(m[0],'mark'),m:m[1]})});now.parts.forEach(function(p){if(p.lab)tags.push({b:tag(p.lab,'mark'),p:p})})}
tags.forEach(function(t){if(t.go)t.b.onclick=function(){go(first[t.go])}});now.s=0;$('act').hidden=!playOf(k);card(k);choose(null);listBought()}
// ---- drawing one frame
// the car's own frame as a tinted pane: its depth goes down first, so only its nearest surface is tinted and it reads as one plate
function pane(L){if(!L.length)return;gl.colorMask(false,false,false,false);L.forEach(function(i){put(i.m,[0,0,0],1,i.t,i.r)});gl.colorMask(true,true,true,true);L.forEach(function(i){put(i.m,rgb(i.c),i.al,i.t,i.r,false,PANE_EDGE)})}
// the chosen pieces again, on top of everything in their own colors, with an outline round them all
function outline(L,W,H,d){if(!L.length)return;var M=edge.mask;if(!M||M.W!==W||M.H!==H){if(M){gl.deleteTexture(M.tex);gl.deleteFramebuffer(M.f)}M=edge.mask={W:W,H:H,tex:gl.createTexture(),f:gl.createFramebuffer()};
gl.bindTexture(gl.TEXTURE_2D,M.tex);gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,W,H,0,gl.RGBA,gl.UNSIGNED_BYTE,null);[[gl.TEXTURE_MIN_FILTER,gl.LINEAR],[gl.TEXTURE_MAG_FILTER,gl.LINEAR],[gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE],[gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE]].forEach(function(x){gl.texParameteri(gl.TEXTURE_2D,x[0],x[1])});
gl.bindFramebuffer(gl.FRAMEBUFFER,M.f);gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,gl.TEXTURE_2D,M.tex,0)}
gl.bindFramebuffer(gl.FRAMEBUFFER,M.f);gl.clear(gl.COLOR_BUFFER_BIT);gl.disable(gl.DEPTH_TEST);L.forEach(function(i){put(i.m,[1,1,1],1,i.t,i.r)});gl.bindFramebuffer(gl.FRAMEBUFFER,null);
gl.enable(gl.DEPTH_TEST);gl.clear(gl.DEPTH_BUFFER_BIT);L.forEach(function(i){put(i.m,rgb(i.c),1,i.t,i.r)});
gl.useProgram(edge.pr);gl.disable(gl.DEPTH_TEST);gl.bindBuffer(gl.ARRAY_BUFFER,edge.corners);gl.vertexAttribPointer(0,2,gl.FLOAT,false,0,0);gl.bindTexture(gl.TEXTURE_2D,M.tex);gl.uniform2f(edge.px,d/W,d/H);gl.uniform3fv(edge.ink,INK);gl.drawArrays(gl.TRIANGLE_STRIP,0,4);gl.useProgram(pr);gl.enable(gl.DEPTH_TEST)}
function begin(W,H,vp,eye){if(glc.width!==W||glc.height!==H){glc.width=W;glc.height=H}gl.viewport(0,0,W,H);gl.clearColor(0,0,0,0);gl.clearDepth(1);gl.depthMask(true);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);gl.enable(gl.DEPTH_TEST);gl.depthFunc(gl.LEQUAL);gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE_MINUS_SRC_ALPHA);gl.uniformMatrix4fv(loc.vp,false,vp);gl.uniform3fv(loc.eye,eye)}
function draw(dt){var el=$('stage'),w=el.clientWidth,h=el.clientHeight,d=Math.min(2,window.devicePixelRatio||1);if(!w||!h)return false;
var k=Math.min(N-1,Math.floor(time)),f=time-k;if(k!==cur)enter(k);var act=playOf(k);now.s=act?Math.min(1,f/.97)*act.len:0;if(act)showPhase(act);
var e=seq[k].kind==='step'&&!act?apart(f):0,moving=camera(w,h,dt);ride=lift();for(var vi=0;vi<4;vi++)now.vp[12+vi]-=ride*now.vp[8+vi];var W=Math.round(w*d),H=Math.round(h*d),T=now.T,mv=now.move,L=now.pieces=pieces(e),lit=hover||chosen;
if(gl){begin(W,H,now.vp,now.eye);
L.forEach(function(i){if(i.solid)put(i.m,rgb(i.c),1,i.t,i.r)});
now.hw.forEach(function(x){var o=add(off(x,e),T),R=ZR(x.dir);x.pos.forEach(function(v){put(x.typ,rgb(D.col[x.typ]),1,add(v,o),R)})});
now.old.forEach(function(x){var R=ZR(x.dir);x.pos.forEach(function(v,i){var o={t:add(v,T),r:R};if(mv)o=moved(x.mvs?{mv:x.mvs[i]}:x,o,T);put(x.typ,rgb(D.col[x.typ]),1,o.t,o.r)})});
pane(L.filter(function(i){return i.pane}));
gl.depthMask(false);L.forEach(function(i){if(!i.solid&&!i.pane)put(i.m,rgb(i.c),i.al,i.t,i.r,i.ghost)});gl.depthMask(true);
outline(L.filter(function(i){return i.hot||lit&&i.id===lit}),W,H,d)}
label(w,h,d,e,T);bubble();return moving}
function label(w,h,d,e,T){var cv=$('lines'),x=cv.getContext('2d'),W=Math.round(w*d),H=Math.round(h*d);if(cv.width!==W||cv.height!==H){cv.width=W;cv.height=H}x.setTransform(d,0,0,d,0,0);x.clearRect(0,0,w,h);
if(e>.03)now.hw.forEach(function(q){var o=off(q,e);q.pos.forEach(function(v){var a=pt(add(v,T),w,h),b=pt(add(add(v,o),T),w,h);x.setLineDash([4,4]);x.strokeStyle='#0008';x.lineWidth=1.2;x.beginPath();x.moveTo(a[0],a[1]);x.lineTo(b[0],b[1]);x.stroke()})});x.setLineDash([]);
$('tags').style.visibility=labels?'':'hidden';if(!labels)return;
var L=tags.map(function(t){var q;if(t.p){var m=D.mesh[t.p.m],o;o=t.go?{t:t.p.t,r:t.p.r}:pose(t.p,e,T);q=add(mul(o.r,[0,1,2].map(function(i){return(m.lo[i]+m.hi[i])/2})),o.t)}
else if(t.m)q=add(t.m,T);else if(t.h.at)q=add(t.h.at,T);else{var o=add(off(t.h,e),T),P=t.j<0?t.h.pos:[t.h.pos[t.j]],l=D.len[t.h.typ]/2;q=[0,0,0];P.forEach(function(v){for(var i=0;i<3;i++)q[i]+=(v[i]+o[i]+t.h.dir[i]*l)/P.length})}
var s=pt(q,w,h);return{t:t,ax:s[0],ay:s[1],w:t.b.offsetWidth,h:t.b.offsetHeight}});
L.forEach(function(l){l.x=l.ax+(l.ax>w/2?16:-16-l.w);l.y=l.ay-l.h/2});
if(seq[cur].kind==='end'){var mid=w/2,m=Math.min(mid,520);L.slice().sort(function(a,b){return a.ax-b.ax}).forEach(function(l,i,s){l.x=i<s.length/2?mid-m+8:mid+m-l.w-8})}
var top=$('tools').offsetHeight+20,bars=[$('drive'),$('act')].filter(function(b){return!b.hidden});
function floor(l){var f=h-8;bars.forEach(function(b){if(l.x<b.offsetLeft+b.offsetWidth&&l.x+l.w>b.offsetLeft)f=Math.min(f,b.offsetTop-6)});return f}
for(var it=0;it<60;it++){var mv=false;for(var i=0;i<L.length;i++)for(var j=i+1;j<L.length;j++){var a=L[i],b=L[j],ox=Math.min(a.x+a.w,b.x+b.w)-Math.max(a.x,b.x),oy=Math.min(a.y+a.h,b.y+b.h)-Math.max(a.y,b.y)+4;if(ox>0&&oy>0){var s=(a.y<=b.y?1:-1)*oy/2;a.y-=s;b.y+=s;mv=true}}
L.forEach(function(l){l.x=Math.max(6,Math.min(w-l.w-6,l.x));l.y=Math.max(top,Math.min(floor(l)-l.h,l.y))});if(!mv)break}
L.forEach(function(l){l.t.b.style.transform='translate('+l.x.toFixed(1)+'px,'+l.y.toFixed(1)+'px)';var cx=Math.max(l.x,Math.min(l.x+l.w,l.ax)),cy=Math.max(l.y,Math.min(l.y+l.h,l.ay));if(Math.hypot(cx-l.ax,cy-l.ay)>3){x.strokeStyle='#0009';x.lineWidth=1;x.beginPath();x.moveTo(cx,cy);x.lineTo(l.ax,l.ay);x.stroke();x.fillStyle='#000a';x.beginPath();x.arc(l.ax,l.ay,2.2,0,7);x.fill()}})}
// ---- time: playing, and running forward or back to a chosen step
var last=0,awake=false,goalSpeed=0,stopAt=null;
function wake(){if(!awake){awake=true;last=0;requestAnimationFrame(frame)}}
function frame(t){var dt=last?Math.min(.05,(t-last)/1000):.016;last=t;var busy=false;
if(goal!==null){var d=goal-time,m=goalSpeed*dt;if(Math.abs(d)<=m||calm){time=goal;goal=null;if(!calm){playing=true;stopAt=Math.floor(time)+.97}else time=Math.floor(time)+.97}else time+=d<0?-m:m;busy=true}
else if(spinning){phi+=dt*7;busy=true}
else if(playing){var end=stopAt===null?N-1:stopAt,act=playOf(time);time=Math.min(end,time+dt/(act?act.len:STEP));if(time>=end){if(act&&stopAt!==null&&!calm)time=Math.floor(time)+.001;else{playing=false;stopAt=null}}busy=true}
var mv=draw(dt);bar();if(busy||mv||drag){requestAnimationFrame(frame)}else awake=false}
function go(k,quiet){if(matchMedia('(max-width:660px)').matches)scrollTo(0,0);k=Math.max(0,Math.min(N-1,k));playing=false;stopAt=null;goal=k+(seq[k].kind==='step'?.001:0);goalSpeed=Math.max(4,Math.abs(goal-time)/1.6);if(!quiet)history.replaceState(null,'','#'+name(k));wake()}
function name(k){var q=seq[k];return q.kind==='step'?q.id+(q.i?'-'+(q.i+1):''):q.kind}
// ---- the panel on the right
var first={},rows=[];seq.forEach(function(q,k){if(q.kind==='step'&&first[q.id]===undefined)first[q.id]=k});
function menu(){var m=$('menu');function row(k,text,cls){var b=document.createElement('button');b.type='button';b.className=cls;b.textContent=text;b.onclick=function(){go(k)};rows[k]=b;return b}
m.appendChild(row(0,'Start','row top'));
D.order.forEach(function(id,si){var s=D.scenes[id],g=document.createElement('div');g.className='group';g.dataset.id=id;var h=document.createElement('button');h.type='button';h.className='head';h.innerHTML='<i></i><b></b><span></span>';h.children[0].textContent=si+1;h.children[1].textContent=s.name;h.children[2].textContent=s.opt?'optional':'';h.setAttribute('aria-expanded','false');h.onclick=function(){go(first[id])};g.appendChild(h);
var l=document.createElement('div');l.className='list';s.steps.forEach(function(q,i){l.appendChild(row(first[id]+i,q.t,'row'))});g.appendChild(l);m.appendChild(g)});
m.appendChild(row(N-1,'Finished car','row top'))}
function lines(list,text){list.textContent='';list.hidden=!text;if(text)text.split('\n').forEach(function(l){var i=document.createElement('li');i.textContent=l;list.appendChild(i)})}
function card(k){var q=seq[k],s=q.kind==='step'?D.scenes[q.id]:null;$('count').textContent=s?'Step '+k+' of '+(N-2):q.kind==='start'?(N-2)+' steps':'Built';$('where').textContent=s?s.name+' · step '+(q.i+1)+' of '+s.steps.length:q.kind==='start'?'Start':'Done';$('title').textContent=q.title;lines($('text'),q.text);lines($('tips'),q.tips||'');$('more').innerHTML=q.more||'';$('more').hidden=!q.more;$('warn').textContent=q.warn||'';$('warn').hidden=!q.warn;
$('need').hidden=!s;if(s){$('facts').innerHTML='';[['Print',s.plate.indexOf(' and ')<0?'Plate '+s.plate:'Plates '+s.plate],['Heat inserts',s.ins],['Screws',s.scr],['Nuts and more',s.extra?(s.nut==='None'?s.extra.charAt(0).toUpperCase()+s.extra.slice(1):s.nut+', '+s.extra):s.nut]].forEach(function(f){if(/^None$/.test(f[1]))return;var a=document.createElement('dt'),b=document.createElement('dd');a.textContent=f[0];b.textContent=f[1];$('facts').appendChild(a);$('facts').appendChild(b)});$('about').innerHTML=s.opt||'';$('need').open=false;$('sum').textContent=s.opt?'About this part, plates and screws':'Plates, screws and nuts for this part'}
rows.forEach(function(b,i){b.classList.toggle('on',i===k);b.classList.toggle('done',i<k);if(i===k)b.setAttribute('aria-current','step');else b.removeAttribute('aria-current')});
document.querySelectorAll('.group').forEach(function(g){var on=q.kind==='step'&&g.dataset.id===q.id;g.classList.toggle('open',on);g.classList.toggle('done',D.order.indexOf(g.dataset.id)<(q.kind==='step'?q.si:q.kind==='end'?99:-1));g.firstChild.setAttribute('aria-expanded',on)});
var b=rows[k],m=$('menu'),y=b.getBoundingClientRect().top-m.getBoundingClientRect().top;if(y<40||y>m.clientHeight-60)m.scrollTop+=y-m.clientHeight*.4;$('card').scrollTop=0;
$('prev').disabled=k===0;$('next').disabled=k===N-1}
function chapters(){var c=$('chapters');[['Start',1]].concat(D.order.map(function(id){return[D.scenes[id].name,D.scenes[id].steps.length]}),[['Finished car',1]]).forEach(function(x){var s=document.createElement('span');s.style.flexGrow=x[1];s.title=x[0];s.appendChild(document.createElement('i'));s.dataset.n=x[1];c.appendChild(s)})}
function bar(){var a=0;[].forEach.call($('chapters').children,function(s){var n=+s.dataset.n,p=Math.max(0,Math.min(1,(time-a)/n));if(a+n===N&&time>=N-1)p=1;s.firstChild.style.width=(p*100).toFixed(1)+'%';a+=n});if(document.activeElement!==$('scrub')||playing||goal!==null)$('scrub').value=time;$('scrub').setAttribute('aria-valuetext',seq[Math.floor(Math.min(N-1,time))].title);
var on=playing&&stopAt===null;$('play').classList.toggle('playing',on);$('play').setAttribute('aria-label',on?'Pause':'Play the build');$('actplay').textContent=playing?'Pause':'Play'}
// ---- controls
function spinNow(on){spinning=on;$('spin').setAttribute('aria-pressed',on);$('spin').textContent=on?'Stop':'Spin the wheels';if(on)wake()}
$('spin').onclick=function(){playing=false;spinNow(!spinning)};$('xray').onchange=function(){xray=this.checked;wake()};$('steer').oninput=function(){steer=+this.value;wake()};$('susp').min=D.sus.lo;$('susp').max=D.sus.hi;$('susp').value=0;$('susp').oninput=function(){susp=+this.value;travel();wake()};
// a played step: its phase and reading in words, a slider to move through it by hand, and a button to stop and start it
function showPhase(act){var s=now.s,n=0;act.caps.forEach(function(c,i){if(s>=c[0])n=i});var text=(n+1)+' of '+act.caps.length+' · '+act.caps[n][1],read=act.read.label+' '+along(act.read.k,s).toFixed(1)+act.read.unit;
if($('phase').textContent!==text)$('phase').textContent=text;if($('gauge').textContent!==read)$('gauge').textContent=read;if(document.activeElement!==$('hand')||playing)$('hand').value=s/act.len}
$('hand').oninput=function(){goal=null;playing=false;stopAt=null;time=cur+this.value*.97;wake()};
$('actplay').onclick=function(){goal=null;if(playing)playing=false;else{if(time-cur>=.96)time=cur+.001;playing=true;stopAt=cur+.97}wake()};
// which wheel lies under the pointer
function wheelAt(x,y){if(!now.move)return null;var b=$('stage').getBoundingClientRect(),best=null;D.drive.forEach(function(p){if(p.m!=='dr_tire')return;var c=add(p.t,mul(p.r,[15,0,0])),s=pt(add(c,[0,0,ride]),b.width,b.height),d=Math.hypot(s[0]-(x-b.left),s[1]-(y-b.top)),n=dot(c,now.eye);if(d<72/now.unit&&(!best||n>best.n))best={n:n,front:!!p.mv&&p.mv.charAt(0)==='h'}});return best}
var drag=null,ptr={};function pan(dx,dy){user.pan=add(add(user.pan,now.A.r,-dx*now.unit),now.A.u,dy*now.unit)}
var st=$('grab');var press=null,SLIP={mouse:6,pen:8,touch:12},BRIEF=600;      // a press that moves no more than SLIP pixels (a finger is less steady than a mouse) and ends within BRIEF milliseconds is a click, not a turn of the view
st.addEventListener('pointerdown',function(ev){ptr[ev.pointerId]=[ev.clientX,ev.clientY];press=Object.keys(ptr).length===1&&ev.button===0?{x:ev.clientX,y:ev.clientY,at:ev.timeStamp,slip:SLIP[ev.pointerType]||SLIP.mouse}:null;st.setPointerCapture(ev.pointerId);pull=ev.button===0&&!ev.shiftKey?wheelAt(ev.clientX,ev.clientY):null;if(pull)spinNow(false);drag={pan:ev.button===2||ev.shiftKey};if(playing&&stopAt===null)playing=false;wake()});
st.addEventListener('pointermove',function(ev){var p=ptr[ev.pointerId];if(!p)return;if(press&&Math.hypot(ev.clientX-press.x,ev.clientY-press.y)>press.slip)press=null;var ids=Object.keys(ptr),dx=ev.clientX-p[0],dy=ev.clientY-p[1];
if(ids.length>1){var o=ptr[ids[0]===String(ev.pointerId)?ids[1]:ids[0]],a=Math.hypot(p[0]-o[0],p[1]-o[1]),b=Math.hypot(ev.clientX-o[0],ev.clientY-o[1]);zoom(b/Math.max(20,a));pan(dx/2,dy/2)}else if(pull){if(pull.front){steer=Math.max(-20,Math.min(20,steer+dx*.16*(now.A.r[0]<0?-1:1)));$('steer').value=steer}phi-=dy*.035*(now.eye[1]<0?1:-1)*-1}else if(drag.pan)pan(dx,dy);else{user.az-=dx*.45;user.el=Math.max(-89-aim.el,Math.min(89-aim.el,user.el+dy*.45))}ptr[ev.pointerId]=[ev.clientX,ev.clientY];wake()});
['pointerup','pointercancel'].forEach(function(n){st.addEventListener(n,function(ev){delete ptr[ev.pointerId];if(!Object.keys(ptr).length){drag=null;pull=null}if(n==='pointerup'&&press&&ev.timeStamp-press.at<BRIEF)pick(ev.clientX,ev.clientY);press=null})});st.addEventListener('contextmenu',function(e){e.preventDefault()});
function zoom(f){user.zoom=Math.max(.35,Math.min(9,user.zoom*f));wake()}
st.addEventListener('wheel',function(ev){ev.preventDefault();zoom(Math.exp(-ev.deltaY*.0011))},{passive:false});
$('in').onclick=function(){zoom(1.3)};$('out').onclick=function(){zoom(1/1.3)};$('reset').onclick=function(){user={az:0,el:0,zoom:1,pan:[0,0,0]};wake()};
$('prev').onclick=function(){go(Math.floor(time)-1)};$('next').onclick=function(){go(Math.floor(time)+1)};
$('again').onclick=function(){var k=Math.floor(time);if(seq[k].kind==='step'){goal=null;time=k+.001;playing=true;stopAt=k+.97;wake()}};
$('play').onclick=function(){goal=null;if(playing&&stopAt===null)playing=false;else{if(time>=N-1.01)time=0;playing=true;stopAt=null}wake()};
$('scrub').max=N-1;$('scrub').oninput=function(){goal=null;playing=false;stopAt=null;time=+this.value;wake()};$('scrub').onchange=function(){history.replaceState(null,'','#'+name(Math.floor(time)))};
$('keep').onchange=function(){keep=this.checked};$('labels').onchange=function(){labels=this.checked;wake()};
document.querySelectorAll('[name=rest]').forEach(function(r){r.onchange=function(){rest=this.value;listBought();wake()}});
document.addEventListener('keydown',function(e){if(e.key==='Escape'&&chosen&&!$('viewer').open){choose(null);return}if(/INPUT|SELECT|TEXTAREA/.test(e.target.tagName)||document.body.dataset.page!=='guide')return;if(e.key==='ArrowRight'||e.key==='ArrowLeft'){e.preventDefault();go(Math.floor(time)+(e.key==='ArrowRight'?1:-1))}else if(e.key===' '&&e.target.tagName!=='BUTTON'){e.preventDefault();$('play').click()}});
// ---- pages and links: #rail opens the rail's first step, #rail-3 its third, #list and the others a written page, #plate-15 a row of Print files, #part-… a row of the parts list
function route(){var h=location.hash.slice(1),m=/^([a-z]+)(?:-(\d+))?$/.exec(h),part=/^part-/.test(h)&&$(h),rows=part?[part]:/^plate(-\d+)+$/.test(h)?h.split('-').slice(1).map(function(n){return $('plate-'+n)}).filter(Boolean):[],pg=part?'list':rows.length?'files':h&&$(h)&&$(h).classList.contains('page')?h:'guide';if($('viewer').open)$('viewer').close();choose(null);document.body.dataset.page=pg;document.querySelectorAll('header a').forEach(function(a){a.classList.toggle('on',a.getAttribute('href')==='#'+pg)});
document.querySelectorAll('.page').forEach(function(p){p.hidden=p.id!==pg});document.querySelectorAll('tr.hit').forEach(function(r){r.classList.remove('hit')});if(pg==='guide'){if(h==='end')go(N-1,true);else if(m&&first[m[1]]!==undefined)go(Math.min(first[m[1]]+(m[2]?m[2]-1:0),N-1),true);wake()}else if(rows.length){rows.forEach(function(r){r.classList.add('hit')});rows[0].scrollIntoView({block:'center'})}else scrollTo(0,0);if(pg==='acc')pictures()}
// ---- bought parts. One is chosen by clicking it in the picture or by pressing its entry in the Bought parts list: either way it gets an outline, and a small bubble at the part gives its name and its links
var chosen=null,hover=null,cpu={},spot=null;      // spot: what the bubble points at. A piece of the picture (its mesh, and which of that mesh's pieces in drawing order) and a point in the piece's own axes; without a point, the piece's middle
function rowOf(id){return D.bought.filter(function(b){return b.id===id})[0]||null}
function openList(on){var L=$('blist');L.hidden=!on;$('bbtn').setAttribute('aria-expanded',on);if(on)L.style.maxHeight=Math.max(120,$('stage').getBoundingClientRect().bottom-L.getBoundingClientRect().top-12)+'px';else hover=null}
function listBought(){var have={};pieces(0).forEach(function(o){if(o.id)have[o.id]=1});var rows=D.bought.filter(function(b){return have[b.id]}),L=$('blist');$('bwrap').hidden=!rows.length;L.textContent='';hover=null;
rows.forEach(function(b){var x=document.createElement('button');x.type='button';x.textContent=b.name;x.dataset.id=b.id;x.onmouseenter=function(){hover=b.id;wake()};x.onmouseleave=function(){hover=null;wake()};x.onclick=function(){openList(false);choose(b.id);if(chosen)$('bublinks').firstChild.focus();else $('bbtn').focus()};L.appendChild(x)});
if(!rows.length)openList(false);if(chosen&&!have[chosen])choose(null);else mark()}
function mark(){[].forEach.call($('blist').children,function(x){x.setAttribute('aria-pressed',x.dataset.id===chosen)})}
function middle(i){var m=D.mesh[i.m];return[0,1,2].map(function(k){return(m.lo[k]+m.hi[k])/2})}
// the piece of a row that is nearest the camera, for a part chosen from the list
function nearest(id){var best=null,turn={};(now.pieces||[]).forEach(function(i){var n=turn[i.m]=(turn[i.m]||0)+1;if(i.id!==id)return;var d=dot(add(mul(i.r,middle(i)),i.t),now.eye);if(!best||d>best.d)best={m:i.m,n:n-1,p:null,d:d}});return best}
function spotPiece(){var n=0,first=null,L=now.pieces||[];for(var j=0;j<L.length;j++){var i=L[j];if(i.id===chosen&&!first)first=i;if(spot&&i.m===spot.m&&n++===spot.n)return i.id===chosen?i:first}return first}
function link(text,href,away){var a=document.createElement('a');a.textContent=text;a.href=href;if(away){a.target='_blank';a.rel='noopener'}return a}
function choose(id,at){var b=id&&rowOf(id),B=$('bub'),held=B.contains(document.activeElement);chosen=b?b.id:null;spot=b?at||nearest(b.id):null;
if(b){$('bubname').textContent=b.name;var K=$('bublinks');K.textContent='';K.append(link('Parts list','#'+b.id));b.links.forEach(function(l){K.append(link(l[0],l[1],true))})}
B.hidden=!b;if(b)bubble();else if(held&&!$('bwrap').hidden)$('bbtn').focus();mark();wake()}
// the bubble stands above its spot with a tail pointing at it, or below when there is no room above. It stays inside the picture and clear of the buttons at the top
var TAIL=9,EDGE=8;
function bubble(){if(!chosen)return;var i=spotPiece(),B=$('bub'),el=$('stage'),w=el.clientWidth,h=el.clientHeight;if(!i){choose(null);return}if(!w||!h||!now.vp)return;
var a=pt(add(mul(i.r,spot&&spot.p||middle(i)),i.t),w,h),bw=B.offsetWidth,bh=B.offsetHeight,top=$('tools').offsetHeight+22,below=a[1]-TAIL-bh<top,x=Math.max(EDGE,Math.min(w-bw-EDGE,a[0]-bw/2)),y=Math.max(Math.min(top,h-bh-EDGE),Math.min(h-bh-EDGE,below?a[1]+TAIL:a[1]-TAIL-bh));
B.classList.toggle('below',below);B.style.transform='translate('+x.toFixed(1)+'px,'+y.toFixed(1)+'px)';B.style.setProperty('--tail',Math.max(16,Math.min(bw-16,a[0]-x)).toFixed(1)+'px')}
$('bbtn').onclick=function(){openList($('blist').hidden)};$('bwrap').addEventListener('keydown',function(e){if(e.key==='Escape'&&!$('blist').hidden){e.stopPropagation();openList(false);$('bbtn').focus()}});
// ---- which bought part a click in the picture lands on. Solid pieces hide what is behind them; faint ones are looked through, so a faint bought part can be clicked
function rayAt(x,y){var b=$('stage').getBoundingClientRect(),A=now.A,nx=((x-b.left)/b.width*2-1)*b.width/b.height/FOCAL,ny=(1-(y-b.top)/b.height*2)/FOCAL;return{o:add(now.from,[0,0,ride]),d:add(add([-A.t[0],-A.t[1],-A.t[2]],A.r,nx),A.u,ny)}}
// how far along a ray a piece is first met, in the ray's own lengths. The ray is taken into the mesh's stored numbers, so no corner has to be moved
function reach(i,ray){var m=D.mesh[i.m],R=i.r||I3,back=[[R[0][0],R[1][0],R[2][0]],[R[0][1],R[1][1],R[2][1]],[R[0][2],R[1][2],R[2][2]]],o=add(mul(back,add(ray.o,i.t,-1)),m.lo,-1).map(function(v){return v/m.s}),d=mul(back,ray.d).map(function(v){return v/m.s}),near=0,far=1e30;
for(var j=0;j<3;j++){var top=(m.hi[j]-m.lo[j])/m.s;if(Math.abs(d[j])<1e-12){if(o[j]<0||o[j]>top)return Infinity}else{var u=-o[j]/d[j],v=(top-o[j])/d[j];near=Math.max(near,Math.min(u,v));far=Math.min(far,Math.max(u,v))}}if(near>far)return Infinity;
var V=cpu[i.m]||(cpu[i.m]=new Uint16Array(bytes(m.p))),best=Infinity,ox=o[0],oy=o[1],oz=o[2],dx=d[0],dy=d[1],dz=d[2];
for(var n=0;n<V.length;n+=9){var ax=V[n],ay=V[n+1],az=V[n+2],ex=V[n+3]-ax,ey=V[n+4]-ay,ez=V[n+5]-az,fx=V[n+6]-ax,fy=V[n+7]-ay,fz=V[n+8]-az,px=dy*fz-dz*fy,py=dz*fx-dx*fz,pz=dx*fy-dy*fx,det=ex*px+ey*py+ez*pz;if(det>-1e-9&&det<1e-9)continue;
var tx=ox-ax,ty=oy-ay,tz=oz-az,a=(tx*px+ty*py+tz*pz)/det;if(a<0||a>1)continue;var qx=ty*ez-tz*ey,qy=tz*ex-tx*ez,qz=tx*ey-ty*ex,b=(dx*qx+dy*qy+dz*qz)/det;if(b<0||a+b>1)continue;var t=(fx*qx+fy*qy+fz*qz)/det;if(t>0&&t<best)best=t}return best}
function boughtAt(x,y){var ray=rayAt(x,y),wall=Infinity,front=null,seen=Infinity,through=null;(now.pieces||[]).forEach(function(i){if(!i.solid&&!i.id)return;var t=reach(i,ray);if(i.solid){if(t<wall){wall=t;front=i.id?i:null}}else if(t<seen){seen=t;through=i}});var i=seen<wall?through:front;return i&&{i:i,at:add(ray.o,ray.d,Math.min(seen,wall))}}
// a click in the picture: the bought part under it is chosen, with the bubble's tail at the clicked point. A click on anything else lets go of the chosen part. Either way the list closes, so it does not cover the car
function pick(x,y){var hit=boughtAt(x,y);openList(false);if(!hit){choose(null);return}var i=hit.i,R=i.r||I3,d=add(hit.at,i.t,-1),n=0;now.pieces.some(function(o){if(o===i)return true;if(o.m===i.m)n++;return false});
choose(i.id,{m:i.m,n:n,p:[0,1,2].map(function(k){return R[0][k]*d[0]+R[1][k]*d[1]+R[2][k]*d[2]})})}
// Bambu Studio's own link types: one on a Mac, another on Windows and Linux. Phones and tablets have no Bambu Studio
(function(){var u=navigator.userAgent,touch=/Android|iPhone|iPad/.test(u)||(/Mac/.test(u)&&navigator.maxTouchPoints>1);if(touch)return;document.querySelectorAll('[data-bambu]').forEach(function(a){var f=encodeURIComponent(a.dataset.bambu);a.href=/Mac/.test(u)?'bambustudioopen://'+f:'bambustudio://open?file='+f;a.hidden=false});$('bnote').hidden=false})();
// ---- accessories: a card for each, with a picture drawn from its own meshes, and a viewer that turns it alone. Both draw on the guide's canvas, which moves into the viewer while that is open
var alone=null,repainting=false;
function pointsOf(a){var P=[];a.parts.forEach(function(p){P=P.concat(boxOf(p))});return P}
function drawAlone(a,cam,w,h,d){var L=lens(cam,cam.zoom,w,h);begin(Math.round(w*d),Math.round(h*d),L.vp,L.eye);a.parts.forEach(function(p){put(p.m,rgb(p.c),1,p.t,p.r)});
a.hw.forEach(function(k){var x=D.hw[k],R=ZR(x.dir);x.pos.forEach(function(v){put(x.typ,rgb(D.col[x.typ]),1,v,R)})})}
function cards(){D.acc.forEach(function(a,i){var b=document.createElement('button');b.type='button';b.className='acard';b.innerHTML='<span class="pic"><img alt="" hidden></span><b></b><span></span><span class="dim"></span><span class="dim"></span>';
[a.name,a.what,a.facts,a.plate].forEach(function(t,n){b.children[n+1].textContent=t});b.onclick=function(){showAlone(i)};$('cards').appendChild(b)})}
// a WebGL canvas keeps its picture only until the browser next paints, so each one is copied out right after it is drawn
function pictures(){if(!gl||pictures.done)return;pictures.done=true;D.acc.forEach(function(a,i){var P=pointsOf(a),F=frameOf(P,a.az,a.el),W=snug(P,F,a.az,a.el,4/3),img=$('cards').children[i].querySelector('img');
drawAlone(a,{c:F.c,w:W.w,h:W.h,az:a.az,el:a.el,zoom:1},400,300,2);img.src=glc.toDataURL();img.hidden=false})}
// half the width and height a picture needs to hold the points: those nearer the camera look larger, so the flat measure F is grown until they fit
function snug(P,F,az,el,asp){var A=axes(az,el),w=F.w,h=F.h;for(var n=0;n<4;n++){var dist=Math.max(h,w/asp)*FOCAL,mw=0,mh=0;P.forEach(function(v){var d=add(v,F.c,-1),k=dist/(dist-dot(d,A.t));mw=Math.max(mw,Math.abs(dot(d,A.r))*k);mh=Math.max(mh,Math.abs(dot(d,A.u))*k)});w=mw;h=mh}return{w:w*1.05,h:h*1.05}}
function homeView(a){var F=frameOf(pointsOf(a),a.az,a.el);return{c:F.mid,w:F.R,h:F.R,az:a.az,el:a.el,zoom:1}}
function showAlone(i){var a=D.acc[i];if(!gl){location.hash='#'+a.id;return}alone={a:a,cam:homeView(a)};$('vname').textContent=a.name;$('vsteps').href='#'+a.id;$('vplate').href='#plate-'+a.rows.join('-');$('vplate').textContent=a.plate+' in Print files';
$('vstage').appendChild(glc);$('viewer').showModal();$('vstage').focus();repaint()}
function repaint(){if(repainting)return;repainting=true;requestAnimationFrame(function(){repainting=false;var el=$('vstage'),w=el.clientWidth,h=el.clientHeight;if(alone&&w&&h)drawAlone(alone.a,alone.cam,w,h,Math.min(2,window.devicePixelRatio||1))})}
function turnAlone(az,el){alone.cam.az+=az;alone.cam.el=Math.max(-89,Math.min(89,alone.cam.el+el));repaint()}
function zoomAlone(f){alone.cam.zoom=Math.max(.5,Math.min(9,alone.cam.zoom*f));repaint()}
$('viewer').addEventListener('close',function(){alone=null;$('stage').insertBefore(glc,$('stage').firstChild);wake()});
$('vclose').onclick=function(){$('viewer').close()};$('vin').onclick=function(){zoomAlone(1.3)};$('vout').onclick=function(){zoomAlone(1/1.3)};$('vreset').onclick=function(){alone.cam=homeView(alone.a);repaint()};
(function(){var el=$('vstage'),held={},KEY={ArrowLeft:[10,0],ArrowRight:[-10,0],ArrowUp:[0,10],ArrowDown:[0,-10]};
el.addEventListener('pointerdown',function(ev){held[ev.pointerId]=[ev.clientX,ev.clientY];el.setPointerCapture(ev.pointerId)});
el.addEventListener('pointermove',function(ev){var p=held[ev.pointerId];if(!p||!alone)return;var ids=Object.keys(held);
if(ids.length>1){var o=held[ids[0]===String(ev.pointerId)?ids[1]:ids[0]];zoomAlone(Math.hypot(ev.clientX-o[0],ev.clientY-o[1])/Math.max(20,Math.hypot(p[0]-o[0],p[1]-o[1])))}else turnAlone(-(ev.clientX-p[0])*.45,(ev.clientY-p[1])*.45);held[ev.pointerId]=[ev.clientX,ev.clientY]});
['pointerup','pointercancel'].forEach(function(n){el.addEventListener(n,function(ev){delete held[ev.pointerId]})});
el.addEventListener('wheel',function(ev){ev.preventDefault();zoomAlone(Math.exp(-ev.deltaY*.0011))},{passive:false});
el.addEventListener('keydown',function(ev){var k=KEY[ev.key];if(k){ev.preventDefault();turnAlone(k[0],k[1])}else if(ev.key==='+'||ev.key==='=')zoomAlone(1.3);else if(ev.key==='-')zoomAlone(1/1.3)});
if('ResizeObserver' in window)new ResizeObserver(repaint).observe(el)})();
menu();chapters();cards();window.addEventListener('hashchange',route);if('ResizeObserver' in window)new ResizeObserver(wake).observe($('stage'));window.addEventListener('resize',wake);
route();wake();
})();
