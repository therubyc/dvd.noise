const fs=require('fs'),S=44100,N=32*S,T=2*Math.PI,{sin,cos,exp,tanh,sqrt}=Math;
let seed=577;function rand(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/2147483648-1}
function band(){let x=0,y=0;return (a,h,q)=>{let b=Math.PI*h/S,k=1/q,u=(x+b*(a-y))/(1+b*(b+k)),v=y+b*u;x=2*u-x;y=2*v-y;return u*sqrt(k/b)}}
function pole(){let p=0;return (a,h)=>p+=Math.min(.99,6.283*h/S)*(a-p)}
let raw=fs.readFileSync('00-Dub-Study.raw'),out=['A-Dry','B-With-Air','01-Undertow','02-Murmur','03-Oxide'].map(()=>Buffer.alloc(N*8));
for(let j=0;j<3;j++){
let d=[0,1].map(()=>new Float32Array(S*2)),buf=new Float32Array(2*N),st=[0,1].map(()=>Array.from({length:6},band)),fx=[0,1].map(()=>Array.from({length:5},pole)),energy=0,slow=pole(),medium=pole(),grain=pole(),sh=0,wand=0;
for(let i=-S*8;i<N;i++){
let t=i/S,p=t*1.5+16,ph=p%1,x=rand(),r=slow(x,.17)*365,mm=medium(x,2)*101,g=grain(x,18)*32;
wand+=T/S*(.103+.028*r);let swell=.5+.5*sin(wand+.53*sin(.37*t)+.18*r),flick=sin(T*p*2+.46*sin(T*p*.5)+.28*mm),move=.5+.5*sin(T*p*.5+.7*sin(.44*t)),lift=.5-.5*cos(T*ph);
let k=(i+10*S)%(2*S),ret=[];
for(let c=0;c<2;c++){
let [l,m,h,v,z,b]=st[c],[a1,a2,a3,a4,a5]=fx[c],src=.78*x+.54*rand(),base=src-a1(src,110),soft=a2(base,920+450*swell)*4.6;
let hz=[520,790,1150][j]*exp(.36*sin(wand*1.66+c*.19)+.13*mm+.09*g+(.1+.105*j)*flick);
let vowel=m(src,hz,[3.2,9,2.4][j])+.54*h(src,hz*1.54,5);
let fog=.55*l(src,250+90*move,1.3)+.32*v(src,380+90*swell,2)+.32*soft;
let grit=a3(src,4350)-a4(src,1280);
let sig=[.83*fog+.27*vowel*(.38+swell)+.32*grit,.43*fog+.64*vowel*(.17+.98*swell)*(.6+.4*move)+.29*grit,.48*fog+.24*vowel+1.6*grit*(.76+.2*mm+.13*g)][j];
let delay=S*((c?.502:.498)+.00092*sin(t*1.61+c*.5)+.00013*sin(9*t+c)),pos=k-delay+2*S,ix=Math.floor(pos),s=pos-ix;
let back=d[1-c][ix%(2*S)]*(1-s)+d[1-c][(ix+1)%(2*S)]*s;
let wet=a5(back,1950),feed=(sig*(.74+.26*lift)+.77*wet);d[c][k]=1.7*tanh(feed/1.7);
let val=(sig*.68+wet*.72)*(.76+.22*swell+.08*move+.05*mm)*(.93+.07*lift);
if(i>=0){buf[2*i+c]=val;energy+=val*val}
}}
let rms=sqrt(energy/(N*2));for(let i=0;i<2*N;i++){let f=Math.min(1,i/36000,(2*N-i)/152000),v=buf[i]/rms*f;out[j+2].writeFloatLE(.89*tanh(v*.157),4*i);let dry=raw.readFloatLE(i*4)*.87;if(!j)out[0].writeFloatLE(dry,i*4);out[1].writeFloatLE((j?out[1].readFloatLE(i*4):dry)+v*[.034,.024,.014][j],i*4)}
}
out.forEach((b,j)=>{let peak=0,e=0;for(let i=0;i<N*2;i++){let v=b.readFloatLE(4*i);peak=Math.max(peak,Math.abs(v));e+=v*v}console.log(j,peak,sqrt(e/N/2));fs.writeFileSync('air'+j+'.raw',b)})
