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
 Slider knobs[20];ComboBox menus[7]; TextButton page{"Vinyl + Textures"};
 std::unique_ptr<State::SliderAttachment> sa[20];
 std::unique_ptr<State::ComboBoxAttachment> ca[7];
 float level[3]{};
 Panel(Noise& n):AudioProcessorEditor(n),p(n){
  setSize(836,614);
  for(int j=0;j<7;j++){
   auto& m=menus[j];addAndMakeVisible(m);
   m.addItemList(j==0?engines:j==1?modes:j==2?notes:j==3?scenes:j==4?labsList:j==5?textures:StringArray{"33 1/3","45"},1);
   m.setColour(ComboBox::backgroundColourId,ink);m.setColour(ComboBox::outlineColourId,ink);m.setColour(ComboBox::textColourId,paper);
   if(j!=3)ca[j]=std::make_unique<State::ComboBoxAttachment>(p.state,ids[j==2?12:j==4?13:j==5?18:j==6?25:j],m);
  }
  menus[3].setTextWhenNothingSelected("Load scene...");
  menus[3].onChange=[this]{int k=menus[3].getSelectedItemIndex();if(k>=0){p.preset(k);page.setToggleState(k>=14,dontSendNotification);showPage();menus[3].setSelectedId(0,dontSendNotification);}};
  menus[3].setBounds(604,20,208,32);menus[0].setBounds(24,107,213,34);
  menus[1].setBounds(247,107,145,34);menus[2].setBounds(402,107,72,34);
  for(int j=0;j<20;j++){
   auto& k=knobs[j];addAndMakeVisible(k);k.setLookAndFeel(&dial);k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
   k.setTextBoxStyle(Slider::NoTextBox,true,0,0);k.setColour(Slider::rotarySliderFillColourId,j<3||j==9?orange:ink);
   if(j<3)k.setBounds(31+151*j,197,135,125);
   else if(j<8)k.setBounds(26+(j-3)*92,369,75,72);
   else if(j<10)k.setBounds(520+142*(j-8),316,126,108);
   else if(j<14)k.setBounds(296+132*(j-10),505,106,82);
   else k.setBounds(226+98*(j-14),510,96,76);
   sa[j]=std::make_unique<State::SliderAttachment>(p.state,ids[j<10?j+2:j<14?j+4:j+5],k);
  }
  menus[4].setBounds(25,511,220,35);menus[5].setBounds(24,508,184,30);menus[6].setBounds(98,553,110,30);
  addAndMakeVisible(page);page.setBounds(419,20,164,32);page.setClickingTogglesState(true);
  page.setColour(TextButton::buttonColourId,ink);page.setColour(TextButton::buttonOnColourId,ink);
  page.onClick=[this]{showPage();};showPage();startTimerHz(30);
 }
 void showPage(){
  bool vinyl=page.getToggleState();
  page.setButtonText(vinyl?"Show Field Lab":"Vinyl + Textures");
  menus[4].setVisible(!vinyl);menus[5].setVisible(vinyl);menus[6].setVisible(vinyl);
  for(int j=10;j<20;j++)knobs[j].setVisible((j>=14)==vinyl);
  repaint();
 }
 ~Panel()override{stopTimer();for(auto& k:knobs)k.setLookAndFeel(nullptr);}
 void timerCallback()override{for(int j=0;j<3;j++)level[j]=jmax(level[j]*.86f,p.meters[j].load());repaint();}
 void paint(Graphics& g)override{
  g.fillAll(paper);
  auto label=[&](String s,int x,int y,int w,float size,Colour colour,bool center=false){
   g.setColour(colour);g.setFont(Font(FontOptions(size,Font::bold)));g.drawText(s,x,y,w,int(size+6),center?Justification::centred:Justification::centredLeft);
  };
  label("dvd.noise",24,10,222,38,ink);label("03    /    SURFACE",231,25,300,14,ink);
  g.setColour(orange);g.fillRect(24,63,788,3);g.fillRect(24,467,788,2);
  if(page.getToggleState()){
   label("TEXTURE",25,482,190,14,ink);label("RPM",25,557,68,14,ink);
  }else{
  label("LAB    /    PARALLEL SOURCE",25,482,250,14,ink);
  label("INPUT + CASCADE   >   RESIDUE",25,558,264,12,ink);
  }
  label("SOURCE",24,80,170,13,ink);label("RESPONSE",247,80,130,13,ink);label("ROOT",402,80,76,13,ink);
  g.setColour(ink);g.fillRoundedRectangle(498,82,314,179,8);
  label("LAYER ACTIVITY",516,95,220,14,mint);
  StringArray captions{"I     SOURCE","II    ATTACK","III   TAIL"};
  for(int i=0;i<3;i++){
   label(captions[i],516,130+39*i,100,12,paper);
   for(int q=0;q<28;q++){g.setColour(q<28*sqrtf(jmin(1.f,level[i]*4))?(q>23?orange:mint):Colour(0xff354544));g.fillRect(614+q*6,133+39*i,4,13);}
  }
  g.setColour(ink.withAlpha(.22f));g.fillRect(24,348,450,1);g.fillRect(24,160,450,1);
  for(int j=0;j<20;j++){
   if(!knobs[j].isVisible())continue;
   auto r=knobs[j].getBounds();bool big=j<3||(j>=8&&j<14);
   label(names[j<10?j+2:j<14?j+4:j+5],r.getX(),r.getY()-(big?26:17),r.getWidth(),big?18:13,ink,true);
   String value=String(roundToInt(100*knobs[j].getValue()))+"%";
   if(j==16)value=String(roundToInt(146-86*knobs[j].getValue()))+" mm";
   if(j==17)value=String(5+13*knobs[j].getValue(),1)+" um";
   label(value,r.getX(),r.getBottom()-2,r.getWidth(),13,ink,true);
  }
 }
};
