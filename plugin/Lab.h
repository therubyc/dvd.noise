#pragma once
// Included after Pole and Line, within namespace dvd.
struct Lab {
 Line patch;
 Pole i1,q1,i2,q2,colour,dc,burst,probe;
 float mains=0,carrier=0,phase=0,scan=0,gate=0,hold=0,sr=48000;
 float display=0;
 void init(float rate){
  sr=rate;
  patch.setup(rate*.09f);
 }
 static float oscillator(float& p,float step){
  p+=step;p-=floorf(p);
  return sinf(tau*p);
 }
 float process(float input,float origin,float dust,float attack,float env,
               float drift,float root,float l,float s,float grit,float n,
               const float* v,const float* select,int channel){
  const float tune=v[15],couple=v[16],regen=v[17],dt=1/sr;
  const float source=input+v[5]*(origin+dust)*3;
  const float sense=tanhf(source*(2+10*couple));
  // Induction pickup: mains harmonics, intermittent clock and rectifier leakage.
  float hum=oscillator(mains,(50+10*tune+.12f*l*drift)*dt);
  float sweep=oscillator(scan,(.18f+drift*.7f+channel*.008f)*dt);
  float edge=probe.lp(tanhf(4*sweep+1.4f*s+couple*sense),dt*95);
  float clk=oscillator(carrier,(275+1950*tune+drift*(160*edge+33*s)+110*attack)*dt);
  float flux=burst.lp(fabsf(grit)*8+attack,dt*120);
  float coil=(.27f*hum+.33f*sinf(2*tau*mains)+.13f*sinf(5*tau*mains))*(.72f+.24f*l)
    +(.11f+.26f*edge*edge+.32f*flux)*tanhf((1+3*regen)*clk+.73f*sinf(7*tau*mains))
    *(.55f+.42f*edge)+.24f*couple*sense*clk;
  // Quadrature detector: two cascaded low passes per axis, then remodulation.
  float ref=oscillator(phase,root*(.5f+3*tune)*(1+.013f*drift*s)*dt);
  float quad=cosf(tau*phase);
  float k=dt*(8+320*(1-regen)*(1-regen));
  float test=.11f*sinf(tau*phase+.54f*s)+.06f*n+.21f*grit;
  float pickup=test*(1-.89f*couple)+couple*sense;
  float I=i2.lp(i1.lp(pickup*ref,k),k),Q=q2.lp(q1.lp(pickup*quad,k),k);
  float lock=tanhf((I*ref+Q*quad)*(5+9*regen))+.14f*couple*sense*ref;
  // Short, saturating feedback loop. Detect rising edges with hysteresis.
  if(attack>.28f && gate<.5f){hold=n;gate=1;}
  if(attack<.12f)gate=0;
  float delay=(.0037f+.052f*(1-tune)*(1-tune))*(1+.038f*drift*s+.006f*channel);
  float ret=patch.read(delay*sr);
  float damp=patch.lo.lp(ret,std::min(.89f,dt*(3200+12500*tune)));
  float band=damp-patch.dc.lp(damp,dt*440);
  patch.push(tanhf(.6f*grit+.18f*hum+.1f*ref+couple*(.59f*sense+.24f*hold*attack)
                   +(.35f+.82f*regen)*band));
  float feedback=tanhf(2.5f*band+.16f*grit);
  float x=select[1]*coil+select[2]*lock+select[3]*feedback;
  x=colour.lp(x,std::min(.96f,dt*(2400+v[7]*23000)));
  display=.21f*v[14]*env*tanhf(1.48f*(x-dc.lp(x,dt*164)));
  return display;
 }
};
