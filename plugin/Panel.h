#pragma once
struct Panel: AudioProcessorEditor, private Timer {
 using State=AudioProcessorValueTreeState;
 Noise& p;
 Colour ink{0xff152325},paper{0xffe6e5dc},orange{0xffff602e},mint{0xffa4efcf};
 struct Dial:LookAndFeel_V4{
  void drawRotarySlider(Graphics& g,int x,int y,int w,int h,float v,float start,float end,Slider& slider)override{
   float r=jmin(w,h)*.43f,cx=x+w*.5f,cy=y+h*.5f,a=start+(end-start)*v;
   Colour tone=slider.findColour(Slider::rotarySliderFillColourId);
   for(int k=0;k<=24;k++){
    float q=start+(end-start)*k/24.f;
    g.setColour(k<=24*v?tone:Colour(0xffa3aaa1));
    float l=r+(k%4==0?6:3);
    g.drawLine(cx+r*sinf(q),cy-r*cosf(q),cx+l*sinf(q),cy-l*cosf(q),1.6f);
   }
   r-=4;g.setColour(Colour(0xff223031));g.fillEllipse(cx-r,cy-r,r*2,r*2);
   g.setColour(Colour(0xfff3efdb));g.drawLine(cx+.36f*r*sinf(a),cy-.36f*r*cosf(a),cx+.93f*r*sinf(a),cy-.93f*r*cosf(a),2.6f);
  }
 } dial;
 Slider knobs[14];ComboBox menus[5];
 std::unique_ptr<State::SliderAttachment> sa[14];
 std::unique_ptr<State::ComboBoxAttachment> ca[5];
 float level[3]{};
 Panel(Noise& n):AudioProcessorEditor(n),p(n){
  setSize(836,614);
  for(int j=0;j<5;j++){
   auto& m=menus[j];addAndMakeVisible(m);
   m.addItemList(j==0?engines:j==1?modes:j==2?notes:j==3?scenes:labsList,1);
   m.setColour(ComboBox::backgroundColourId,ink);m.setColour(ComboBox::outlineColourId,ink);m.setColour(ComboBox::textColourId,paper);
   if(j!=3)ca[j]=std::make_unique<State::ComboBoxAttachment>(p.state,ids[j==2?12:j==4?13:j],m);
  }
  menus[3].setTextWhenNothingSelected("Load scene...");
  menus[3].onChange=[this]{int k=menus[3].getSelectedItemIndex();if(k>=0){p.preset(k);menus[3].setSelectedId(0,dontSendNotification);}};
  menus[3].setBounds(604,20,208,32);menus[0].setBounds(24,107,213,34);
  menus[1].setBounds(247,107,145,34);menus[2].setBounds(402,107,72,34);
  for(int j=0;j<14;j++){
   auto& k=knobs[j];addAndMakeVisible(k);k.setLookAndFeel(&dial);k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
   k.setTextBoxStyle(Slider::NoTextBox,true,0,0);k.setColour(Slider::rotarySliderFillColourId,j<3||j==9?orange:ink);
   if(j<3)k.setBounds(31+151*j,197,135,125);
   else if(j<8)k.setBounds(26+(j-3)*92,369,75,72);
   else if(j<10)k.setBounds(520+142*(j-8),316,126,108);
   else k.setBounds(296+132*(j-10),505,106,82);
   sa[j]=std::make_unique<State::SliderAttachment>(p.state,ids[j<10?j+2:j+4],k);
  }
  menus[4].setBounds(25,511,220,35);startTimerHz(30);
 }
 ~Panel()override{stopTimer();for(auto& k:knobs)k.setLookAndFeel(nullptr);}
 void timerCallback()override{for(int j=0;j<3;j++)level[j]=jmax(level[j]*.86f,p.meters[j].load());repaint();}
 void paint(Graphics& g)override{
  g.fillAll(paper);
  auto label=[&](String s,int x,int y,int w,float size,Colour colour,bool center=false){
   g.setColour(colour);g.setFont(Font(FontOptions(size,Font::bold)));g.drawText(s,x,y,w,int(size+6),center?Justification::centred:Justification::centredLeft);
  };
  label("dvd.noise",24,10,222,38,ink);label("02    /    FIELD LAB",231,25,300,14,ink);
  g.setColour(orange);g.fillRect(24,63,788,3);g.fillRect(24,467,788,2);
  label("LAB    /    PARALLEL SOURCE",25,482,250,14,ink);
  label("INPUT + CASCADE   >   RESIDUE",25,558,264,12,ink);
  label("SOURCE",24,80,170,13,ink);label("RESPONSE",247,80,130,13,ink);label("ROOT",402,80,76,13,ink);
  g.setColour(ink);g.fillRoundedRectangle(498,82,314,179,8);
  label("LAYER ACTIVITY",516,95,220,14,mint);
  StringArray captions{"I     SOURCE","II    ATTACK","III   TAIL"};
  for(int i=0;i<3;i++){
   label(captions[i],516,130+39*i,100,12,paper);
   for(int q=0;q<28;q++){g.setColour(q<28*sqrtf(jmin(1.f,level[i]*4))?(q>23?orange:mint):Colour(0xff354544));g.fillRect(614+q*6,133+39*i,4,13);}
  }
  g.setColour(ink.withAlpha(.22f));g.fillRect(24,348,450,1);g.fillRect(24,160,450,1);
  for(int j=0;j<14;j++){
   auto r=knobs[j].getBounds();bool big=j<3||j>=8;
   label(names[j<10?j+2:j+4],r.getX(),r.getY()-(big?26:17),r.getWidth(),big?18:13,ink,true);
   label(String(roundToInt(100*knobs[j].getValue()))+"%",r.getX(),r.getBottom()-2,r.getWidth(),13,ink,true);
  }
 }
};
