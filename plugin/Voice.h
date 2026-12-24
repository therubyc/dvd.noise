#pragma once
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdint>
namespace dvd {
constexpr float tau=6.283185307f;
struct Pole {
 float y=0;
 float lp(float x,float k){return y+=k*(x-y);}
};
struct Resonance {
 float a=0,b=0,co=1,si=0,r=.99f,g=.1f;
 void tune(float hz,float sec,float sr){
  float w=tau*hz/sr; co=cosf(w);si=sinf(w);
  r=expf(-1/(sec*sr));g=sqrtf(1-r*r);
 }
 float run(float x){
  float next=r*(co*a-si*b)+g*x;
  b=r*(si*a+co*b);a=next;return b;
 }
};
struct Line {
 std::vector<float> data;
 int i=0;
 Pole lo,dc;
 void setup(float size){data.assign(int(size)+6,0);i=0;lo=dc={};}
 float read(float offset){
  float t=i-offset;if(t<0)t+=float(data.size());
  int p=int(t);if(p>=int(data.size()))p=0;
  int q=p+1==int(data.size())?0:p+1;
  return data[p]+(data[q]-data[p])*(t-floorf(t));
 }
 void push(float x){data[i]=x;if(++i==int(data.size()))i=0;}
};
#include "Lab.h"
struct Voice {
 Lab lab;
 Resonance modes[6],radio,body;
 Pole dark,deep,diff,hiss,slow,grain,low;
 Line line[4];
 uint32_t seed=41298;
 float sr=48000,ph=0,motion=0,crackle=0,dt=0,coef[9]{};
 float randf(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return float(seed)*4.656612873e-10f-1;}
 void tune(float root){
  int steps[]={0,7,10,14,15,19};
  for(int j=0;j<6;j++)modes[j].tune(root*powf(2,steps[j]/12.f),.13f+j*.055f,sr);
  radio.tune(root*5.03f,.025f,sr);body.tune(root*1.51f,.042f,sr);
 }
 void init(float rate,int c){
  *this=Voice{};sr=rate;dt=1/sr;seed+=c*17767;motion=c*1.47f;
  float freqs[]={510,108,2330,4700,1.8f,180,1180,130,7700};
  for(int j=0;j<9;j++)coef[j]=1-expf(-tau*freqs[j]/sr);
  lab.init(sr);
  for(auto& d:line)d.setup(.34f*sr);
 }
 void run(float in,float env,float attack,const float* v,const float* weights,float root,int c,float* out,const float* select){
  float n=randf(),f=slow.lp(n,coef[4])*sqrtf(sr/6);
  motion+=(.39f+.18f*v[9])*dt;if(motion>tau)motion-=tau;
  float l=sinf(motion),s=sinf(motion*3+.75f*l),dr=v[9];
  ph+=root*.5f*dt*(1+.004f*dr*(s+f));ph-=floorf(ph);
  float wind=dark.lp(n,coef[0]*(.62f+.34f*l*dr));
  float air=(wind-deep.lp(wind,coef[1]))*sqrtf(sr/1100);
  float fine=hiss.lp(n,coef[3])-diff.lp(n,coef[2]);
  float density=6+v[8]*95+attack*380;
  float impulse=randf() < -1.f+2*density*dt?randf():0;
  crackle=crackle*(1-430*dt)+impulse;
  float grit=grain.lp(crackle,coef[6]);
  float chord=0;
  for(auto& m:modes)chord+=m.run(n);
  chord*=.58f;
  float bodyTone=body.run(impulse*15),tx=radio.run(n);
  float voices[]={
    .8f*air+.23f*chord,
    .95f*chord+.15f*air,
    .48f*sinf(tau*ph*2)+.32f*sinf(tau*ph*3+.5f)+.23f*air+.16f*fine,
    2.1f*grit+.24f*air+.45f*bodyTone,
    (.89f*tx+.34f*fine+.34f*chord)*(.64f+.31f*s+.18f*f),
    1.65f*bodyTone+.23f*air+.44f*chord};
  float x=0;for(int j=0;j<6;j++)x+=weights[j]*voices[j];
  float origin=.19f*tanhf(x)*v[2]*env;
  float dust=.25f*tanhf(4*grit+.33f*bodyTone+.34f*fine)*v[3]*(.09f*env+.94f*attack);
  float field=lab.process(in,origin,dust,attack,env,dr,root,l,s,grit,n,v,select,c);
  float src=(in*(1-.91f*attack))+.95f*v[5]*(origin+dust+field);
  float h=src-low.lp(src,coef[7]);
  float d[4],times[]={.0793f,.1137f,.1771f,.2693f};
  for(int j=0;j<4;j++){
    auto& q=line[j];
    float u=q.read((times[j]+.0017f*c+.0015f*dr*(j%2?s:l))*sr);
    u=q.lo.lp(u,coef[8]*(.07f+.86f*v[7]));
    d[j]=u-q.dc.lp(u,coef[1]);
  }
  float sum=.5f*(d[0]+d[1]+d[2]+d[3]),fb=.42f+.555f*v[6];
  for(int j=0;j<4;j++)line[j].push(tanhf(.46f*h*(j==2?-1:1)+fb*(sum-d[j])));
  float residue=.84f*v[4]*(d[0]-d[1]+d[2]+d[3])*(1-.58f*attack);
  out[0]=origin+field;out[1]=dust;out[2]=residue;
 }
};
}
