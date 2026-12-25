#include <juce_audio_utils/juce_audio_utils.h>
#include <fstream>
#include <iostream>
using namespace juce;
int main(){
 ScopedJuceInitialiser_GUI gui;
 std::unique_ptr<AudioProcessor> p(createPluginFilter());
 auto params=p->getParameters();
 if(params.size()!=26)return 1;
 auto set=[&](int i,float v){params[i]->setValueNotifyingHost(v);};
 MemoryBlock mem;p->getStateInformation(mem);set(2,0);
 p->setStateInformation(mem.getData(),int(mem.getSize()));
 if(std::abs(params[2]->getValue()-.62f)>.001f)return 2;
 MidiBuffer midi;
 for(int sr:{44100,48000,96000}){
  for(int j=0;j<9;j++){
   set(13,j<6?0:(j-5)/3.f);set(14,.8f);set(15,.4f);set(16,.5f);set(17,.7f);
   set(0,j<6?j/5.f:0);set(2,j<6?.62f:0);set(3,j<6?.22f:0);set(4,j<6?.62f:0);set(1,.5f);set(6,1);set(10,0);set(11,1);
   p->prepareToPlay(sr,127);
   double energy=0;
   for(int n=0;n<sr*2;n+=127){
    AudioBuffer<float>b(2,127);b.clear();p->processBlock(b,midi);
    for(int k=0;k<127;k++){
     float val=b.getSample(0,k);
     if(!std::isfinite(val)||std::abs(val)>1)return 3;
     energy+=val*val;
    }
   }
   if(energy<.001)return 4;
   std::cout<<sr<<" mode "<<j<<" rms "<<sqrt(energy/sr/2)<<std::endl;
  }
 }
 p->setStateInformation(mem.getData(),int(mem.getSize()));
 p->prepareToPlay(48000,128);
 AudioBuffer<float> silent(2,128);silent.clear();p->processBlock(silent,midi);
 if(silent.getMagnitude(0,128)!=0)return 5;
 for(int j=1;j<=4;j++){
  set(1,.5f);set(2,0);set(3,0);set(4,0);set(10,0);set(11,1);
  set(18,j*.25f);set(19,1);set(20,1);set(21,1);set(22,1);set(23,1);set(24,1);
  p->prepareToPlay(48000,128);
  float peak=0;
  for(int n=0;n<375;n++){
   silent.clear();p->processBlock(silent,midi);
   for(int c=0;c<2;c++)for(int i=0;i<128;i++){
    auto x=silent.getSample(c,i);if(!std::isfinite(x))return 8;
    peak=jmax(peak,std::abs(x));
   }
  }
  if(peak<.0001f)return 9;
 }
 std::ofstream out("demo.raw",std::ios::binary);
 constexpr int sr=48000;
 for(int part=0;part<11;part++){
  p->setStateInformation(mem.getData(),int(mem.getSize()));
  set(10,part==0||part==4?1:0);set(11,part==0?0:1);
  if(part==1){set(3,0);set(4,0);}
  if(part==2){set(2,0);set(3,.9f);set(4,0);}
  if(part==3){set(2,0);set(3,0);set(4,1);}
  if(part>=5){set(0,(part-5)/5.f);set(1,.5f);set(2,.88f);set(3,0);set(4,.3f);}
  p->prepareToPlay(sr,128);
  double energy=0;
  int length=(part==4?8:4)*sr;
  for(int n=0;n<length;n+=128){
   AudioBuffer<float>b(2,128);
   for(int i=0;i<128;i++){
    double t=(n+i)/48000.,x=fmod(t,.5),y=fmod(t+1.74,2.);
    double a=.39*sin(6.283185*(52*x+1.13*(1-exp(-49*x))))*exp(-13*x)*(1-exp(-630*x));
    for(double f:{146.83,220.,261.63,329.63})a+=.104*sin(6.283185*f*y+.34*sin(12.56637*f*y))*exp(-5*y)*(1-exp(-176*y));
    for(int c=0;c<2;c++)b.setSample(c,i,part>=5?0:float(a));
   }
   p->processBlock(b,midi);
   for(int i=0;i<128;i++)for(int c=0;c<2;c++){
    float v=b.getSample(c,i)*jlimit(0.f,1.f,jmin((n+i)/480.f,(length-n-i)/2600.f));
    if(!std::isfinite(v))return 6;
    energy+=v*v;out.write((char*)&v,4);
   }
  }
  std::cout<<"Part "<<part<<" rms "<<sqrt(energy/(length*2))<<std::endl;
  if(energy<.00001)return 7;
 }
 p->setStateInformation(mem.getData(),int(mem.getSize()));
 std::unique_ptr<AudioProcessorEditor> ui(p->createEditor());
 auto img=ui->createComponentSnapshot(ui->getLocalBounds());
 File file=File::getCurrentWorkingDirectory().getChildFile("dvd.noise.png");file.deleteFile();
 FileOutputStream stream(file);PNGImageFormat().writeImageToStream(img,stream);
 std::cout<<"PASS"<<std::endl;
}
