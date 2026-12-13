#pragma once
// Included inside dvd after Processor. Raster coordinates are half of editor units.
namespace ui {
constexpr uint32 K=0xff000000, W=0xffffffff, R=0xffaa0000, G=0xffc0c0c0,
                 B=0xff0000aa, L=0xffe6e6e6, D=0xff888888;
struct Grid {
    Image im;
    Image::BitmapData map;
    Grid(int w,int h): im(Image::ARGB,w,h,false,SoftwareImageType()),map(im,Image::BitmapData::writeOnly){}
    void dot(int x,int y,uint32 c=K){
        if(isPositiveAndBelow(x,map.width)&&isPositiveAndBelow(y,map.height))
            reinterpret_cast<uint32*>(map.getLinePointer(y))[x]=c;
    }
    void box(int x,int y,int w,int h,uint32 c=K){
        for(int j=jmax(0,y);j<jmin(y+h,map.height);++j)
            if(w>0 && x>=0 && x+w<=map.width)
                std::fill_n(reinterpret_cast<uint32*>(map.getLinePointer(j))+x,w,c);
    }
    void shade(int x,int y,int n){
        constexpr int mask[]={0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5};
        dot(x,y,mask[(y&3)*4+(x&3)]<n?K:W);
    }
    void line(int x,int y,int a,int b,uint32 c=K){
        int dx=abs(a-x),dy=-abs(b-y),sx=x<a?1:-1,sy=y<b?1:-1,err=dx+dy;
        for(;;){
            dot(x,y,c); if(x==a&&y==b)break;
            int k=2*err;
            if(k>=dy){err+=dy;x+=sx;}
            if(k<=dx){err+=dx;y+=sy;}
        }
    }
    void show(Graphics& g){
        g.setImageResamplingQuality(Graphics::lowResamplingQuality);
        g.drawImageTransformed(im,AffineTransform::scale(2.f));
    }
};
void label(Graphics& g,String s,int x,int y,int w,int h,int size,uint32 colour=K,
           int align=Justification::centredLeft,bool title=false){
    static const String mono=Font::findAllTypefaceNames().contains("JetBrains Mono")?"JetBrains Mono":"Consolas";
    static const String sans=Font::findAllTypefaceNames().contains("Inter")?"Inter":"Segoe UI";
    g.setFont(Font(FontOptions(title?sans:mono,float(size*2),title?Font::bold:Font::plain)));
    g.setColour(Colour(colour));g.drawText(s,2*x,2*y,2*w,2*h,align,false);
}
struct Zone:Slider {
 Zone(){setSliderStyle(RotaryHorizontalVerticalDrag);setTextBoxStyle(NoTextBox,false,0,0);
  setMouseCursor(MouseCursor::UpDownResizeCursor);setMouseDragSensitivity(200);}
 void paint(Graphics&)override{}
};
struct Key:TextButton {
 void paintButton(Graphics&,bool,bool)override{}
};
}
struct Panel:AudioProcessorEditor,private Timer{
 Processor& proc;
 ui::Zone zones[Count];
 std::unique_ptr<State::SliderAttachment> bind[Count];
 ui::Key keys[10];
 float v[Count]{};
 double phase=0,stamp=0;
 int hot=0,current=0;
 bool locked=false;
 Panel(Processor& pr):AudioProcessorEditor(pr),proc(pr){
  setOpaque(true);setSize(1280,820);
  auto zone=[&](int i,int x,int y,int w,int h){
   auto& s=zones[i];addAndMakeVisible(s);s.setBounds(x*2,y*2,w*2,h*2);
   s.setName(spec[i].name);
   bind[i]=std::make_unique<State::SliderAttachment>(proc.state,spec[i].name,s);
   s.setDoubleClickReturnValue(true,patch[0][i]);
  };
  zone(dvd::Time,146,49,171,127);zone(Size,318,49,164,127);
  zone(Pre,20,92,122,98);zone(Duck,20,191,122,58);zone(Mix,487,98,132,147);
  zone(Diff,178,177,135,72);zone(Width,314,177,157,72);
  zone(Spin,21,278,86,81);zone(Wander,107,278,102,81);
  zone(HP,217,278,86,81);zone(Bass,303,278,87,81);zone(Cut,390,278,93,81);
  zone(Age,493,278,126,81);
  auto key=[&](int i,String name,int x,int y,int w,int h,std::function<void()> fn){
   auto& b=keys[i];addAndMakeVisible(b);b.setBounds(x*2,y*2,w*2,h*2);b.setButtonText(name);
   b.setMouseCursor(MouseCursor::PointingHandCursor);
   b.onClick=[this,fn]{fn();timerCallback();repaint();};
  };
  for(int j=0;j<3;j++)key(j,names[j],140+55*j,13,54,26,[this,j]{proc.set(Mode,float(j));});
  key(3,"Previous",311,13,21,26,[this]{load(current-1);});
  key(4,"Presets",333,13,139,26,[this]{
   PopupMenu menu;
   for(int i=0;i<patches.size();i++)menu.addItem(i+1,patches[i],true,i==current);
   Component::SafePointer<Panel> safe(this);
   menu.showMenuAsync(PopupMenu::Options().withTargetComponent(&keys[4]).withMaximumNumColumns(2),
    [safe](int id){if(safe&&id>0)safe->load(id-1);});
  });
  key(5,"Next",473,13,22,26,[this]{load(current+1);});
  key(6,"Mix lock",498,13,51,26,[this]{locked=!locked;proc.state.state.setProperty("lockMix",locked,nullptr);});
  key(7,"100% wet",550,13,70,26,[this]{proc.set(Mix,1);locked=true;proc.state.state.setProperty("lockMix",true,nullptr);});
  key(8,"Modulation",99,251,43,26,[this]{proc.set(Mod,proc.refs[Mod]->load()>.5f?0.f:1.f);});
  key(9,"Shape",145,251,60,26,[this]{proc.set(Wave,proc.refs[Wave]->load()>.5f?0.f:1.f);});
  current=jlimit(0,patches.size()-1,int(proc.state.state.getProperty("presetIndex",0)));
  locked=bool(proc.state.state.getProperty("lockMix",proc.refs[Mix]->load()>=.999f));
  stamp=juce::Time::getMillisecondCounterHiRes();timerCallback();startTimerHz(60);
 }
 void load(int n){
  current=(n+patches.size())%patches.size();
  proc.state.state.setProperty("presetIndex",current,nullptr);
  proc.loadPreset(current,locked);timerCallback();repaint();
 }
 void timerCallback()override{
  bool changed=false;int over=0;
  for(int i=0;i<Count;i++){
   float next=proc.refs[i]->load();if(next!=v[i])changed=true;v[i]=next;
   if(zones[i].isMouseOverOrDragging())over=i;
  }
  for(int j=0;j<10;j++)if(keys[j].isMouseOver())over=Count+j;
  double now=juce::Time::getMillisecondCounterHiRes();
  if(v[Mod]>.5f&&v[Wander]>.0001f){
   phase=std::fmod(phase+jlimit(0.,60.,now-stamp)*.001*v[Spin]*MathConstants<double>::twoPi,
                   MathConstants<double>::twoPi*10);
   changed=true;
  }
  stamp=now;if(changed||over!=hot)repaint();hot=over;
 }
 double n(int i)const{return (v[i]-spec[i].min)/(spec[i].max-spec[i].min);}
 String value(int i)const{
  if(i==Mix||i==Diff||i==Age||i==Duck)return String(roundToInt(100*v[i]))+"%";
  return String(v[i],spec[i].step>=1?0:i==Pre?1:2)+spec[i].unit;
 }
 void paint(Graphics& g)override{
  using namespace ui;
  Grid p(640,410);
  auto ink=[&](int i){return hot==i?R:K;};
  auto grip=[&](int i,int x,int y){
   p.box(x-4,y-4,9,9,W);p.box(x-3,y-3,7,7,ink(i));p.box(x-1,y-1,3,3,W);
  };
  int mode=int(v[Mode]);bool on=v[Mod]>.5f,wave=v[Wave]>.5f;
  double motion=on?n(Wander):0;
  p.box(0,0,640,410,B);p.box(10,11,624,391);p.box(7,8,624,391);p.box(8,9,622,389,W);
  p.box(8,9,622,34,G);p.box(8,43,622,1);
  for(int i=0;i<3;i++)if(i==mode||hot==Count+i)p.box(140+i*55,15,54,22,i==mode?R:W);
  p.box(310,16,1,20,D);p.box(495,16,1,20,D);
  if(locked)p.box(499,15,50,22,K);
  if(v[Mix]>.999f)p.box(551,15,67,22,R);
  for(int x=28;x<616;x+=10)for(int y=56;y<248;y+=10)p.dot(x,y,L);
  for(int x:{25,612})for(int y:{59,244}){p.box(x-3,y,7,1,D);p.box(x,y-3,1,7,D);}
  p.line(51,158,51,89,D);p.line(51,89,548,89,D);p.line(548,89,548,120,D);
  p.line(545,117,548,120,D);p.line(548,120,551,117,D);
  p.line(27,158,614,158);p.box(25,156,5,5);p.box(612,156,5,5);
  for(int x:{135,485}){p.line(x-4,154,x,158);p.line(x,158,x-4,162);}
  int delay=58+roundToInt(64*n(Pre));
  p.box(50,138,2,40);
  for(int x=delay;x<132;x++){
   int k=x-delay,z=roundToInt(18*exp(-k/10.)*(.65+.35*cos(k*2.7)));
   p.line(x,158-z,x,158+z,ink(Pre));
  }
  p.line(51,133,delay,133,ink(Pre));grip(Pre,delay,133);
  for(int x=0;x<96;x++){
   int h=roundToInt(11*exp(-x/22.)*(.65+.35*cos(x*2.7)));
   p.line(33+x,197-h,33+x,197+h,G);
   p.box(33+x,198+roundToInt(n(Duck)*14*exp(-x/27.)),1,2,ink(Duck));
  }
  grip(Duck,33,198+roundToInt(n(Duck)*14));
  // A fixed bank of transverse sections. Only modulation advances time.
  const double radius=111+36*n(Size)+22*n(Width);
  const double amp=motion*17;
  double ripple[355],tone[355];
  for(int i=-176;i<=176;i++){
   double x=i/radius;
   ripple[i+176]=amp*(wave?sin(6*x-phase):.64*sin(5*x-phase)+.36*sin(11*x+phase*.7));
   tone[i+176]=(1.-.85*n(HP)*exp(-9*(x+.58)*(x+.58)))*
               (1.-.8*(1-n(Cut))*exp(-7*(x-.69)*(x-.69)));
  }
  for(int row=0;row<45;row++){
   double z=(row-22)/22.;int prev=-1;
   double dither=1+sin(z*8)*.25;
   for(int i=-176;i<=176;i++){
    double x=i/radius;
    if(abs(x)>.995-.32*z*z-.12*z*z*z*z){prev=-1;continue;}
    double centre=mode==0?.74*exp(-3*x*x):mode==1?.56*cos(3.2*x):.43*sin(5*x);
    double q=z+.24-.25*centre+.1*sin(6*x);
    double a=exp(-q*q*(2.1+4*(1-n(Diff))));
    double env=pow(jmax(0.,1-x*x),.65);
    double ridge=mode==0?exp(-6*x*x):mode==1?.55+.38*cos(5*x+z*2):.5+.24*cos(x*9)+.2*cos(x*16+z);
    double height=(29+34*n(dvd::Time)+25*ridge+15*n(Bass)*(1-x)*.5+ripple[i+176]
                +v[Age]*3*sin(47*x+z*9)+n(Cut)*3*sin(21*x+z*4))*tone[i+176];
    double ordinate=161+z*45-env*a*height+4*sin(5*x+z*5)*env;
    if(ordinate<115)ordinate=115-22*std::tanh((115-ordinate)/22);
    int y=jlimit(92,214,roundToInt(ordinate));
    int u=317+i;p.box(u,y,1,214-y,W);
    for(int k=1;k<=4;k++)p.shade(u,y+k,int((2+11*v[Age]+3*n(Diff))*a*dither*env));
    if(prev>=0)p.line(u-1,prev,u,y,row==22&&on&&motion>0?R:K);
    prev=y;
   }
  }
  int top=roundToInt(122-22*n(dvd::Time));
  p.line(264,72,280,72,ink(dvd::Time));p.line(280,72,280,top,ink(dvd::Time));grip(dvd::Time,280,top);
  int outer=317+roundToInt(radius*.84);
  p.line(417,72,429,72,ink(Size));p.line(429,72,429,98,ink(Size));p.line(429,98,outer,139,ink(Size));grip(Size,outer,139);
  p.line(247,214,269,184,ink(Diff));grip(Diff,269,184);
  int end=363+roundToInt(87*n(Width));
  p.line(319,209,end,209,ink(Width));p.line(373,209,373,215,ink(Width));grip(Width,end,209);
  for(int y=-26;y<=26;y++)for(int x=-44;x<=44;x++){
   int a=(x+18)*(x+18)+y*y,b=(x-18)*(x-18)+y*y;
   if(jmin(a,b)<=676)p.shade(558+x,158+y,jmin(a,b)>625?16:int(16*((a<=676?1-v[Mix]:0)+(b<=676?v[Mix]:0))));
  }
  grip(Mix,514+roundToInt(88*v[Mix]),158);
  p.line(25,263,612,263);
  for(int x:{25,221,499}){p.box(x,255,x==25?184:66,17,W);p.box(x,260,6,6);}
  p.box(99,255,43,17,on?R:K);p.box(145,255,60,17,L);
  for(int x=26;x<=612;x+=4)p.dot(x,303,D);
  int previous=0,y1=0,y2=0;
  for(int x=28;x<=201;x++){
   double a=(.064+.14*n(Spin))*(x-28),t=on&&motion>0?phase:0.;
   int y=303-roundToInt((4+17*n(Wander))*(wave?sin(a-t):.64*sin(a-t)+.36*sin(1.7*a+t*.7)));
   if(previous)p.line(x-1,previous,x,y,on?ink(x<107?Spin:Wander):D);
   previous=y;if(x==64)y1=y;if(x==153)y2=y;
  }
  grip(Spin,64,y1);grip(Wander,153,y2);
  int a=230+roundToInt(54*n(HP)),b=343,c=399+roundToInt(66*n(Cut));
  auto response=[&](int x){
   double d=(x-b)/46.;
   return jmin(320,roundToInt(296+jmax(0,a-x)*1.62+jmax(0,x-c)*.87+(1-v[Bass])*22*exp(-d*d)));
  };
  for(int x=222;x<=478;x++){
   int y=response(x);for(int j=y;j<=320;j++)p.shade(x,j,3);
   p.line(x-1,response(x-1),x,y,ink(x<304?HP:x<390?Bass:Cut));
  }
  grip(HP,a,response(a));grip(Bass,b,response(b));grip(Cut,c,response(c));
  for(int x=502;x<611;x++)for(int y=285;y<321;y++){
   double q=1+n(Age)*8;p.shade(x,y,int(q*round((8+7*sin(x*.13+y*.15))/q)));
  }
  grip(Age,502+roundToInt(108*v[Age]),303);
  p.box(8,365,622,1);p.box(8,366,622,32,G);p.show(g);
  auto center=[&](String s,int x,int y,int size,uint32 colour=K,bool bold=false,int w=92){
   label(g,s,x-w/2,y-size/2-2,w,size+4,size,colour,Justification::centred,bold);
  };
  label(g,"dvd.space",19,9,119,34,23,K,Justification::centredLeft,true);
  for(int i=0;i<3;i++)center(names[i].toUpperCase(),167+i*55,26,10,mode==i?W:K,true,54);
  bool changed=false;for(int i=0;i<Count;i++)if(std::abs(v[i]-patch[current][i])>.001f)changed=true;
  center("<",322,26,14,ink(Count+3));center(">",484,26,14,ink(Count+5));
  center(patches[current]+(changed?" *":""),402,26,11,ink(Count+4),true,140);
  center("LOCK",524,26,9,locked?W:ink(Count+6),true);
  center("100% WET",584,26,10,v[Mix]>.999f?W:ink(Count+7),true);
  label(g,mode==0?"01  FIGURE EIGHT PLATE":mode==1?"02  ALLPASS RING":"03  16 LINE FDN",36,53,138,14,9);
  center("L + R    /    STEREO",547,60,9,K,false,120);center("DRY",570,89,9,D);
  center("IN",27,174,9);center("OUT",610,174,9);
  auto mark=[&](int i,int x,int y,bool big=false){
   auto colour=(!on&&(i==Spin||i==Wander)&&hot!=i)?D:ink(i);
   center(String(spec[i].name).toUpperCase(),x,y,10,colour,true);
   center(value(i),x,y+(big?16:13),big?16:12,colour);
  };
  mark(dvd::Time,231,60,true);mark(Size,384,60,true);mark(Pre,80,108);
  mark(Duck,80,223);mark(Diff,247,223);mark(Width,373,223);mark(Mix,558,198,true);
  label(g,"MODULATION",36,254,63,18,9,K,Justification::centredLeft,true);
  center(on?"ON":"OFF",120,263,10,W,true);
  center(wave?"WAVE":"DRIFT",175,263,10,ink(Count+9),true);
  label(g,"TONE",232,254,48,18,9,K,Justification::centredLeft,true);
  label(g,"TEXTURE",510,254,54,18,9,K,Justification::centredLeft,true);
  mark(Spin,64,334);mark(Wander,153,334);mark(HP,260,334);mark(Bass,343,334);mark(Cut,433,334);mark(Age,556,334);
  static const char* tips[]={
   "drag a drawing to edit. double-click to reset.",
   "shape the decay time.","delay the first reflections.","scale the room. fast changes can bend pitch.",
   "spread echoes into a denser tail.","set wave frequency or drift speed.","set modulation depth in milliseconds.",
   "dampen high frequencies in the reverb.","scale bass decay below 360 Hz.","remove lows from the wet signal.",
   "add saturation, bandwidth loss and quantisation.","adjust stereo width.","blend dry signal and reverb.",
   "","","reduce the reverb while the input plays, then let the tail bloom.",
   "figure-eight plate","allpass ring","sixteen-line feedback network","previous preset","choose a preset",
   "next preset","keep the current mix when loading presets.","set mix to full wet and lock it for returns.",
   "enable or disable delay modulation without losing the depth setting.","switch between random drift and smooth sine waves."};
  label(g,"> "+String(tips[hot]),20,366,533,32,10);
  label(g,"DVD / 0.4",549,366,66,32,10,K,Justification::centredRight);
 }
};
