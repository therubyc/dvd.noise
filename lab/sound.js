const fs=require('fs'),S=44100,N=32*S,pi=2*Math.PI,{sin,exp,tanh,sqrt}=Math;
let seed=423;function rnd(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/2147483648-1}
const gen=f=>Float32Array.from({length:N},(_,i)=>f(i/S,i)),noise=()=>gen(rnd);
function norm(a,g=1){let e=0;for(let v of a)e+=v*v;let k=g/sqrt(e/N);return a.map(v=>v*k)}
function lp(a,h){let v=0,k=1-exp(-pi*h/S);return a.map((x,i)=>v+=((typeof h=='function'?1-exp(-pi*h(i/S)/S):k))*(x-v))}
function hp(a,h){let b=lp(a,h);return a.map((x,i)=>x-b[i])}
function res(a,h,dec){let r=exp(-1/S/dec),b=2*r*Math.cos(pi*h/S),c=r*r,x=0,y=0;return norm(a.map(z=>{let u=b*x-c*y+z;y=x;x=u;return u}))}
function sum(...as){return gen((t,i)=>{let x=0;for(let a of as)x+=a[i];return x})}
function echo(a,d,f,h){let n=Math.round(d*S),v=0,k=1-exp(-pi*h/S),b=new Float32Array(N);for(let i=n;i<N;i++)b[i]=v+=k*(a[i-n]+f*b[i-n]-v);return b}
function room(a,c){return norm(sum(...[.047,.062,.083,.101,.129,.177,.211,.253].map((d,j)=>echo(a,d+c*.0027*(j%3+1),.83,3000))))}
let wind=noise(),dust=gen(t=>rnd()>.9993-.0006*sin(1.7*t)?rnd()**5:0),keys=[146.83,220,261.63,329.63,349.23,440,523.25],tracks=[];
for(let c=0;c<2;c++){
let z=noise(),w=gen((t,i)=>wind[i]+.65*z[i]),drift=norm(lp(lp(z,.43),.5)),flutter=norm(lp(z,8));
let air=norm(hp(lp(lp(w,t=>410+260*sin(.53*t)+80*sin(1.36*t+c)),850),90)),lo=res(w,109.8,.026),mid=res(w,293,.009);
let pressure=norm(gen((t,i)=>tanh(.52*air[i]+.25*lo[i]+.16*mid[i]*(1+sin(.83*t)))*(.8+.17*sin(.48*t)+.06*drift[i])));
let chord=sum(...keys.map((f,j)=>{let b=res(w,f*(1+(c-.5)*.0009),.47+j*.068);return gen((t,i)=>b[i]*(.54+.43*sin(t*(.37+j*.054)+j*4+c*.32))/(1+j*.16))}));
let halo=room(chord,c),phantom=norm(gen((t,i)=>.28*pressure[i]+(.52-.44*sin(1.4+.237*t))*(.55*chord[i]+.6*halo[i])));
let grit=norm(hp(lp(z,3850),800)),ph=0;
let mag=norm(lp(gen((t,i)=>{ph+=pi*73.416/S*(1+.002*drift[i]+.0016*flutter[i]+.002*sin(4*t));return tanh(.48*sin(ph*2)+.23*sin(ph*3+.4)+.19*sin(ph*5.003)+.31*chord[i]+.13*grit[i]+.32*air[i])*(.72+.24*sin(.91*t+.4*sin(2*t))-.34*Math.pow(.5+.5*sin(t*3.13),36))}),t=>1200+750*sin(.63*t)));
let clicks=norm(lp(hp(dust,400),5400)).map(x=>tanh(x*.48)),bits=norm(sum(clicks,echo(clicks,.356+c*.138,.66,3200),echo(clicks,.661-c*.13,.58,1800))),rain=room(bits,c);
let particles=norm(gen((t,i)=>tanh(bits[i]*.32)+.28*rain[i]+.14*grit[i]+.13*pressure[i]));
let vox=sum(...[392,587,784,1046,1174,1568].map((f,j)=>{let r=res(z,f+c*.45,.072);return gen((t,i)=>r[i]*Math.pow(.5+.5*sin(.93*t+j*4+sin(.37*t)),6))}));
let tx=gen((t,i)=>(vox[i]+.32*grit[i])*(.08+.8*Math.pow(.5+.5*sin(t*1.35+.7*sin(2*t)),5))*(.7+.3*tanh(4*flutter[i])));
let radio=norm(sum(tx,echo(tx,.67+c*.32,.7,1650),norm(room(tx,c),.32),norm(pressure,.23)));
let hull=sum(...[110,164.81,223,333,495,743,881].map((f,j)=>{let r=res(dust,f+c*.21,.65+j*.17);return gen((t,i)=>r[i]*(.6+.38*sin(t*.51+j*3))/(1+j*.36))}));
let sea=norm(sum(hull,room(hull,c),norm(pressure,.92)));
let stab=gen((t,i)=>{let p=t*1.5%12,x=(p+12-(Math.floor(t/8)%2?4.75:1.5))%12/1.5;return (1-exp(-95*x))*exp(-5*x)*tanh(keys.slice(1,6).reduce((s,f,j)=>s+sin(pi*f*(1+c*.0008)*t+.009*flutter[i]+.12*sin(2*t+j)),0)*.46+.33*air[i])});
let dub=norm(lp(sum(stab,echo(stab,.5+c*.002,.69,1400),echo(stab,.833-c*.003,.44,1100),norm(room(stab,c),.084)),1300));
let mix=gen((t,i)=>{let x=t%(2/3),p=t*1.5%8,u=(p+7.25)%8/1.5,v=(p+3.5)%8/1.5;
let kick=sin(pi*(52*x+1.6*(1-exp(-35*x))))*exp(-10*x)*(1-exp(-400*x));
let bass=(x,f)=>sin(pi*f*x)*exp(-2.2*x)*(1-exp(-40*x));
return .96*kick+.48*bass(u,36.708)+.35*bass(v,55)+(.98-.3*exp(-8*x))*(.056*pressure[i]+.061*phantom[i]+.022*mag[i]+.029*particles[i]+.013*radio[i]+.026*sea[i]+.062*dub[i])});
tracks.push([mix,pressure,phantom,mag,particles,radio,sea])
}
let names=['Dub-Study','Pressure','Phantom-Chords','Magnetic-Memory','Organic-Dust','Transmission','Submerged'];
names.forEach((s,j)=>{let a=tracks[0][j],b=tracks[1][j],buf=Buffer.alloc(N*8),e=0,m=0;for(let i=0;i<N;i++)for(let c=0;c<2;c++){let v=.87*tanh((c?b:a)[i]*(j?.155:1.21))*Math.min(1,i/18000,(N-i)/76000);e+=v*v;m=Math.max(m,Math.abs(v));buf.writeFloatLE(v,8*i+4*c)}console.log(s,sqrt(e/N/2),m);fs.writeFileSync('0'+j+'-'+s+'.raw',buf)})
