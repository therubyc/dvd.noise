#pragma once
#include "Voice.h"
namespace dvd {
// Self-contained stereo textures. Counter noise is independent of the legacy RNG.
struct Surface {
 struct Channel {
  uint32_t seed=1234567;
  Pole floor,mid,bright,brush,dc;
  Resonance tank,glass;
  float pop=0,tail=0;
  float random(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed*4.656612873e-10f-1;}
 } side[2];
 float sr=48000,spin=0,phase=0,rate[6]{},gain=1;
 void init(float fs){
  *this=Surface{};sr=fs;side[1].seed=8675309;
  for(int c=0;c<2;++c){side[c].tank.tune(307+4*c,.082f,sr);side[c].glass.tune(1742+9*c,.013f,sr);}
  float hz[]={52,440,2800,110,1750,80};
  for(int i=0;i<6;i++)rate[i]=1-expf(-tau*hz[i]/sr);
  gain=sqrtf(sr/48000);
 }
 void process(float* audio,int count,const float* w,float level,float env,float rpm,float density){
  spin+=rpm/(60*sr);if(spin>=1)spin-=1;
  phase+=1/sr;if(phase>=60)phase-=60;
  const float turn=sinf(tau*spin),motor=sinf(phase*tau*5+turn*.16f);
  float near=spin-.34f;
  float scuff=1/(1+near*near*6400);
  for(int c=0;c<count;c++){
   auto& b=side[c];float n=b.random(),m=b.random();
   float rumble=b.floor.lp(n,rate[0])*gain;
   float bed=b.mid.lp(n,rate[1])*gain;
   float air=b.bright.lp(n,rate[2])*gain;
   float event=b.random() < -1+2*(9+100*density+480*scuff)/sr?m:0;
   b.pop+=event*1.6f-b.pop*(2600.f/sr);
   b.tail+=event*.27f-b.tail*float(345/sr);
   float knock=b.tank.run(event*gain*18);
   float ceramic=b.glass.run(event*gain*14);
   float wash=b.brush.lp(b.tail*n,rate[4])*gain;
   float far=.55f+.4f*sinf(tau*.15f*phase+.61f*c+.6f*turn);
   float cut=spin-.342f;
   float tick=.14f*sinf(tau*cut*1030)/(1+cut*cut*400000);
   float groove=(.22f*air+.53f*bed+1.4f*rumble)*(.8f+.17f*turn)+.57f*b.pop+.42f*b.tail+tick;
   float spool=(.23f*air+.92f*bed+.85f*rumble)*(.69f+.18f*motor+.12f*turn)
     +.09f*sinf(tau*phase*100+.6f*motor)+.043f*sinf(tau*phase*197+.3f*turn)+.54f*wash;
   float rain=(.19f*knock+.26f*ceramic+1.3f*wash+.3f*bed)*far;
   float duct=(1.46f*rumble+.35f*bed+.10f*knock)*(.41f+far)
     +.07f*sinf(tau*phase*73+.82f*turn)+.045f*sinf(tau*phase*146+motor);
   float raw=w[1]*groove+w[2]*spool+w[3]*rain+w[4]*duct;
   audio[c]+=.29f*level*env*tanhf(raw-b.dc.lp(raw,rate[5]));
  }
 }
};
// Small-slope velocity-domain approximation. Four fractional time steps
// integrate the nonlinear error only. Not a calibrated cartridge model.
struct Pickup {
 struct Wall{float last=0;Pole pre,lp,hp,aa1,aa2;} wall[2];
 float sr=48000,k=0,dc=0,aa=0;
 void init(float rate){
  *this=Pickup{};sr=rate;k=1-expf(-tau*1650/rate);
  dc=1-expf(-tau*35/rate);aa=1-expf(-tau*.36f/4);
 }
 void process(float* x,int channels,float mix,float inner,float tip,float drive,float pinch,float rpm){
  const float speed=tau*(.146f-.086f*inner)*rpm/60;
  float rho=(5+13*tip)*1.e-6f;
  float scale=rho/(speed*speed)*(.05f+.65f*drive*drive);
  float cut=std::min(.46f*sr,.76f*speed/rho);
  float roll=1-expf(-tau*cut/sr);
  float err[2]{},loss[2]{};
  for(int c=0;c<channels;c++){
   auto& q=wall[c];float a=x[c];
   float pre=a-q.pre.lp(a,k);
   float velocity=a+pre*(.35f+drive*1.65f);
   float delta=velocity-q.last, slope=delta*sr;
   float stress=scale*slope;
   float beta=stress/sqrtf(1+stress*stress);
   float e=0;
   for(int sub=0;sub<4;sub++){
    float u=q.last+(.125f+.25f*sub)*delta;
    float residual=std::min(1.f,std::max(-1.f,u))*(.48f*beta*(1-2*c)-.33f*beta*beta);
    e+=q.aa2.lp(q.aa1.lp(residual,aa),aa);
   }
   q.last=velocity;
   e*=.25f;
   err[c]=e-q.hp.lp(e,dc);
   loss[c]=q.lp.lp(a,roll)-a;
  }
  float common=channels==2?.5f*(err[0]+err[1]):err[0];
  for(int c=0;c<channels;c++){
   float residual=common+pinch*(err[c]-common);
   x[c]+=mix*(.75f*loss[c]+residual);
  }
 }
};
}
