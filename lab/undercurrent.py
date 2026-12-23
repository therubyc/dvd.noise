"""Reconstruction of Undercurrent from the listening sessions. Run before afterglow.py."""
import os
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io.wavfile import write

build = Path(__file__).resolve().parents[1] / "build"
build.mkdir(exist_ok=True)
os.chdir(build)
R = 24000
N = 32*R
t = np.arange(N)/R
tau = 2*np.pi
sin = np.sin
rng = np.random.default_rng(314)

def unit(x):
    return x / x.std()

def bp(x,l,h):
    sos = signal.butter(3,[l,h],fs=R,btype='bandpass',output='sos')
    return unit(signal.sosfilt(sos,np.tile(x,2))[-N:])

def wob(n,p=0):
    return sin(tau*n*t/32+p)

def grains(j):
    a = np.zeros(N)
    for k in range(128):
        g,b = k%8,k//8
        pos = k*.25+.016*sin(g*2)+.034*sin(.4*b)
        if j==1:
            pos += .077*sin(k*1.41)
        amp = [1,.27,.54,.11,.73,.42,.18,.51][g]*(.67+.33*sin(b*.81+g*.4))
        if j==2 and g not in (0,3,6):
            amp=0  # still advance the random sequence
        dur = [.175,.32,.76][j]
        u = np.arange(int(R*dur))/R
        x = u/dur
        env = sin(x*np.pi)**[1.6,.9,1.3][j]
        h = [680,335,220][j]*(1+.31*sin(.47*b+g*.35)+.14*sin(b*1.21))
        for m in range([22,32,14][j]):
            f = h*rng.lognormal(0,[.084,.18,.022][j]) if j!=2 else rng.choice([146.83,220,261.63,329.63,440])*rng.uniform(.976,1.024)
            chirp = [.59,.18,.014][j]*sin(tau*x*.83+.37*g)
            phi = tau*np.cumsum(f*(1+chirp+.029*sin(tau*29*u+m)))/R
            sound = sin(phi+3*m)+.26*sin(phi*1.84+m)
            a[(int(pos*R)+np.arange(len(u)))%N] += sound*env*amp
    return unit(a)

def dub(a,j,c):
    out,v = a.copy(),a.copy()
    for k in range(11):
        d = [.249,.493,.666][j]+.0018*wob(13+k,c+k)+.00031*wob(85,k)+.001*c
        ix = (t-d)*R
        z = np.floor(ix).astype(int)
        frac = ix-z
        v = bp(v[z%N]*(1-frac)+v[(z+1)%N]*frac,135,[1570,900,740][j])
        out += v*(.8**(k+1))
    return unit(out)

def room(x):
    u = np.arange(R*3)/R
    ir = rng.normal(size=len(u))*np.exp(-u*2.35)
    return unit(np.fft.irfft(np.fft.rfft(x)*np.fft.rfft(ir,N)))

beds=[]
for j in range(3):
    a=grains(j)
    tick=np.zeros(N)
    idx=rng.integers(N,size=8500)
    tick[idx]=rng.laplace(size=len(idx))
    dust=bp(np.tanh(.3*bp(tick,220,2400)),290,1450)
    z=[]
    for c in range(2):
        h=dub(a,j,c)
        low=room(bp(h,155,410))
        mid=room(h)
        x=(h*.69+.38*mid+.27*low)*(.72+.26*wob(3,.5)+.19*wob(5,1.4))+.09*dust
        z.append(bp(np.tanh(.68*x),115,[1770,1130,980][j]))
    beds.append(unit(np.array(z).T))

R=48000
N=32*R
t=np.arange(N)/R
A,B,C=[signal.resample_poly(.87*np.tanh(.195*y),2,1,axis=0,padtype='wrap').astype('float32') for y in beds]

def warp(x,d):
    p=t*R+d*R
    i=p.astype(int)
    k=(p-i)[:,None]
    return x[i%N]*(1-k)+x[(i+1)%N]*k

def wash(x):
    taps=zip([0,.086,.165,.33,.417,.584,.672],[1,.65,.81,.62,.44,.49,.52])
    return sum(np.roll(x,int(d*R),axis=0)*g for d,g in taps)*.58

def norm(x):
    return .84*np.tanh(.174*unit(x))

a=.088*np.tanh(7*wash(warp(A,.2+.003*wob(43)+.00092*wob(176))))
b,c=wash(B),wash(C)
v=norm(a*(.45+.32*wob(4)+.14*wob(7))[:,None]+.59*b+.4*c)
u=norm(.79*b+.32*c+.048*a)
z=norm(.79*c+.28*b+.025*a)
p=norm(.43*v+.58*u+.23*z)
for name,x in zip(['00-Blend','01-Flutter','02-Current','03-Residual'],[p,v,u,z]):
    write(name+'.wav',R,x.astype('float32'))
