"""Two 120 BPM sketches using the Undercurrent renders."""
import os
from pathlib import Path
import numpy as np
from scipy import signal as s
from scipy.io.wavfile import read, write

os.chdir(Path(__file__).resolve().parents[1] / 'build')
R=24000
N=32*R
t=np.arange(N)/R
tau=2*np.pi
sin,exp=np.sin,np.exp
rng=np.random.default_rng(814)

def norm(x):
    return x/np.std(x)

def bp(x,l,h):
    return norm(s.sosfilt(s.butter(2,[l,h],fs=R,btype='bandpass',output='sos'),np.tile(x,(2,1)),axis=0)[-N:])

def hit(a,start,x,pan=.5):
    i=(np.arange(len(x))+int(start*R))%N
    a[i]+=x[:,None]*np.sqrt([1-pan,pan])

def room(a):
    z=rng.normal(size=(R*3,2))*exp(-np.arange(R*3)[:,None]/R*2)
    return norm(np.fft.irfft(np.fft.rfft(a,axis=0)*np.fft.rfft(z,N,axis=0),axis=0))

def echo(a,delay,feedback):
    out=np.zeros_like(a)
    for i in range(1,11):
        out+=np.roll(a[:,::(-1)**i],round(R*(delay*i+.002*sin(i))),axis=0)*feedback**i
    return bp(out,240,2300)

basslines=[
    [(.02,36.71,.38),(.77,55,.16),(1.39,36.71,.39),(2.27,43.65,.21),(2.76,36.71,.44),(3.64,55,.16)],
    [(.25,36.71,.49),(1,36.71,.31),(1.76,49,.46),(2.52,36.71,.74),(3.5,32.7,.3)]
]
positions=[[.266,1.15,2.77,3.52],[.136,.76,1.27,1.89,2.64,3.25,3.76]]
for j,name in enumerate(['01-Soft-Dub','02-Glass-Tide']):
    thump,low,perc,keys,rustle=[np.zeros((N,2)) for _ in range(5)]
    for i in range(64):
        u=t[:11000]
        hit(thump,i*.5,sin(tau*(50*u+1.12*(1-exp(-46*u))))*exp(-11*u)*(1-exp(-780*u)))
        for step in range(4):
            v=t[:2400]
            pos=i*.5+step*.125+.014*(step%2)
            if step==2 or rng.random()<.54:
                h=np.diff(rng.normal(size=len(v)+1))*exp(-v*(35 if step==2 else 107))
                hit(perc,pos,h*(1 if step==2 else .25)*rng.uniform(.5,1),rng.uniform(.28,.72))
            if step==0 and i%2:
                hit(perc,pos+.012,(sin(tau*433*v)+.5*sin(tau*922*v)+rng.normal(size=len(v)))*exp(-v*60),.4)
            for k in range(rng.integers(2,10)):
                u=t[:rng.integers(80,780)]
                f=rng.uniform(740,4700)
                hit(rustle,pos+rng.normal(0,.026),sin(tau*f*u+sin(tau*165*u)*3)*np.hanning(len(u))*rng.uniform(.15,1)*[.25,.4,1,.6][step],rng.random())
    for bar in range(8):
        for p,f,d in basslines[j]:
            u=t[:int(d*R)]
            hit(low,4*bar+p,np.tanh(1.35*sin(tau*f*u)+.23*sin(2*tau*f*u))*exp(-u/d*2)*(1-exp(-160*u))*(1-exp(-200*(d-u))))
        for k,pos in enumerate(positions[j]):
            if (bar+k)%7==4:
                continue
            fr=[174.61,261.63,329.63,440] if k!=2 else [164.81,220,293.66,392]
            if j:
                fr=[[440],[659.26],[587.33],[293.66],[392],[440],[329.63]][k]
            u=t[:R]
            p=bar*4+pos
            x=sum(sin(tau*f*u+sin(tau*f*2*u)*exp(-15*u)*(.61+sin(p*.7)*.4)+f*.01)+.57*sin(tau*f*1.003*u) for f in fr)
            hit(keys,p,np.tanh(x*.64)*(1-exp(-u*(235 if not j else 72)))*exp(-u*(12+5*sin(p*1.41)))*(.69+.3*sin(1.6*p)),.5+.25*sin(p))
    old=norm(read(['02-Current.wav','03-Residual.wav'][j])[1][::2])
    tail=echo(keys,.375 if not j else .5625,.71)
    grain=bp(rustle,950,5500)
    haze=bp(room(keys+tail*np.std(keys)),230,1950)
    breath=(.71+.22*sin(tau*t/16)+.12*sin(tau*5*t/32))[:,None]
    tex=norm(np.tanh((.49*old+.82*haze+.29*tail+.055*echo(grain,.1875,.53))*breath+.052*grain))
    pulse=(1-.52*exp(-14*(t%.5)))[:,None]
    mix=.172*norm(thump)+pulse*(.122*norm(low)+.066*norm(keys)+.045*tex)+.018*bp(perc,320,9600)
    for tag,y in [('Texture',.83*np.tanh(tex*.19)),('Mix',.87*np.tanh(mix*1.3))]:
        write(name+'-'+tag+'-120.wav',48000,s.resample_poly(y,2,1,axis=0,padtype='wrap').astype('float32'))
