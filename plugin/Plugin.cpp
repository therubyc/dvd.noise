#include <juce_audio_utils/juce_audio_utils.h>
#include "Voice.h"
using namespace juce;
using namespace dvd;
const StringArray engines{"Pressure","Phantom Chords","Magnetic Memory","Organic Dust","Transmission","Submerged"};
const StringArray labsList{"Off","Coil","Lock-In","Patch"};
const StringArray modes{"Follow","Free","Duck"};
const StringArray notes{"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
const StringArray names{"Engine","Response","Origin","Dust","Residue","Cascade","Memory","Colour","Density","Drift","Dry","Wet","Root","Lab","Field","Tune","Couple","Regen"};
const char* ids[]={"engine","response","origin","dust","residue","cascade","memory","colour","density","drift","dry","wet","root","lab","field","tune","couple","regen"};
const StringArray scenes{"01   Soft return","02   Carrier fog","03   Worn cassette","04   Glass particles","05   Shortwave","06   Underwater","07   Pure residue","08   Free drone","09   Transformer","10   Bus chatter","11   Phase detector","12   Ghost relay","13   Live wires","14   Feedback desk"};
const float presets[][18]={
{1,0,.62,.22,.62,.74,.72,.44,.32,.49,1,.62,2},
{0,2,.51,.19,.52,.9,.82,.26,.4,.7,1,.56,2},
{2,0,.61,.29,.4,.66,.68,.38,.28,.8,1,.64,2},
{3,0,.62,.74,.61,.78,.62,.68,.51,.42,1,.67,2},
{4,0,.72,.25,.57,.97,.83,.57,.32,.85,1,.74,2},
{5,0,.8,.32,.77,.94,.87,.29,.54,.42,1,.61,2},
{0,0,0,0,1,0,.82,.45,.4,.36,1,.85,2},
{1,1,.8,.1,.79,.99,.88,.34,.45,.44,0,.73,2},
{0,1,.09,.04,.47,.77,.71,.32,.16,.41,0,.72,2,1,.85,0,.25,.28},
{4,0,.19,.25,.46,.88,.53,.62,.58,.82,1,.64,2,1,.8,.67,.91,.72},
{1,0,.08,.04,.66,.92,.79,.51,.15,.23,1,.7,2,2,.92,.1666667,.97,.72},
{5,2,.22,.21,.69,.95,.77,.36,.33,.51,1,.62,2,2,.83,.33,.61,.58},
{3,0,.23,.26,.56,.91,.69,.55,.44,.47,1,.75,2,3,.94,.59,.89,.76},
{5,1,.14,.12,.68,.96,.78,.4,.58,.81,0,.71,2,3,.88,.81,.41,.88}};
class Noise final:public AudioProcessor {
public:
 AudioProcessorValueTreeState state;
 std::atomic<float>* raw[18];
 std::atomic<float> meters[3]{};
 Voice voice[2];
 float values[18]{},select[4]{},weights[6]{},response[3]{},fast=0,slow=0,sm=0,rise=0,fall=0,root=0;
 int last=-1;
 static AudioProcessorValueTreeState::ParameterLayout layout(){
  AudioProcessorValueTreeState::ParameterLayout a;
  for(int j=0;j<18;j++){
   ParameterID id(ids[j],1);
   if(j<2||j==12||j==13)a.add(std::make_unique<AudioParameterChoice>(id,names[j],j==0?engines:j==1?modes:j==12?notes:labsList,int(presets[0][j])));
   else a.add(std::make_unique<AudioParameterFloat>(id,names[j],NormalisableRange<float>(0,1),(j>=14?.5f:presets[0][j])));
  }return a;
 }
 Noise():AudioProcessor(BusesProperties().withInput("In",AudioChannelSet::stereo(),true).withOutput("Out",AudioChannelSet::stereo(),true)),state(*this,nullptr,"Noise",layout()){
  for(int j=0;j<18;j++)raw[j]=state.getRawParameterValue(ids[j]);
 }
 void preset(int k){
  for(int j=0;j<18;j++){auto* p=state.getParameter(ids[j]);p->beginChangeGesture();p->setValueNotifyingHost(p->convertTo0to1(k<8&&j>=14?.5f:presets[k][j]));p->endChangeGesture();}
 }
 bool isBusesLayoutSupported(const BusesLayout& l)const override{
  auto a=l.getMainInputChannelSet();return a==l.getMainOutputChannelSet()&&(a==AudioChannelSet::mono()||a==AudioChannelSet::stereo());
 }
 void prepareToPlay(double sr,int) override{
  fast=slow=0;last=-1;sm=1-expf(-1.f/(.016f*float(sr)));rise=1-expf(-1.f/(.002f*float(sr)));fall=1-expf(-1.f/(.19f*float(sr)));
  for(int j=0;j<18;j++)values[j]=raw[j]->load();
  for(int j=0;j<6;j++)weights[j]=float(j==int(values[0]));
  for(int j=0;j<3;j++)response[j]=float(j==int(values[1]));
  for(int j=0;j<4;j++)select[j]=float(j==int(values[13]));
  for(int c=0;c<2;c++)voice[c].init(float(sr),c);
 }
 void releaseResources()override{}
 void processBlock(AudioBuffer<float>& buf,MidiBuffer&) override{
  ScopedNoDenormals no;
  float target[18],meter[3]{};
  for(int j=0;j<18;j++)target[j]=raw[j]->load();
  if(last!=int(target[12])){
   last=int(target[12]);root=130.81278f*powf(2,last/12.f);
   for(auto& q:voice)q.tune(root);
  }
  int ch=buf.getNumChannels();
  for(int i=0;i<buf.getNumSamples();i++){
   for(int j=2;j<12;j++)values[j]+=sm*(target[j]-values[j]);
   for(int j=0;j<6;j++)weights[j]+=sm*(float(j==int(target[0]))-weights[j]);
   for(int j=0;j<3;j++)response[j]+=sm*(float(j==int(target[1]))-response[j]);
   for(int j=0;j<4;j++){
    select[j]+=sm*(float(j==int(target[13]))-select[j]);
    values[14+j]+=sm*(target[14+j]-values[14+j]);
   }
   float amp=0;
   for(int c=0;c<ch;c++)amp=jmax(amp,std::abs(buf.getSample(c,i)));
   fast+=(amp-fast)*(amp>fast?rise:sm);
   slow+=(amp-slow)*(amp>slow?sm:fall);
   float attack=jlimit(0.f,1.f,(fast-slow*1.35f)*8);
   float follow=tanhf(12*slow);
   float env=response[0]*follow+response[1]+response[2]*(1-.93f*follow);
   for(int c=0;c<ch;c++){
    float a[3],x=buf.getSample(c,i);
    voice[c].run(x,env,attack,values,weights,root,c,a,select);
    for(int k=0;k<3;k++)meter[k]=jmax(meter[k],std::abs(a[k]));
    buf.setSample(c,i,values[10]*x+values[11]*tanhf(a[0]+a[1]+a[2]));
   }
  }
  for(int k=0;k<3;k++)meters[k].store(meter[k]);
 }
 const String getName()const override{return "dvd.noise";}
 bool acceptsMidi()const override{return false;}
 bool producesMidi()const override{return false;}
 double getTailLengthSeconds()const override{return 60;}
 bool hasEditor()const override{return true;}
 AudioProcessorEditor* createEditor()override;
 int getNumPrograms()override{return 1;}
 int getCurrentProgram()override{return 0;}
 void setCurrentProgram(int)override{}
 const String getProgramName(int)override{return {};}
 void changeProgramName(int,const String&)override{}
 void getStateInformation(MemoryBlock& b)override{auto xml=state.copyState().createXml();copyXmlToBinary(*xml,b);}
 void setStateInformation(const void* ptr,int n)override{auto x=getXmlFromBinary(ptr,n);if(x&&x->hasTagName("Noise"))state.replaceState(ValueTree::fromXml(*x));}
};
#include "Panel.h"
AudioProcessorEditor* Noise::createEditor(){return new Panel(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Noise();}
