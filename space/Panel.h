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
 ui::Key keys[16];bool advanced=false,tankPage=false;
 float level=0;double pulse=0;
 struct Coil:Component{
  std::function<void(int)> trigger;
  int pull=0;
  void mouseDown(const MouseEvent&)override{pull=0;}
  void mouseDrag(const MouseEvent& e)override{pull=jlimit(-12,12,e.getDistanceFromDragStartY()/3);getParentComponent()->repaint();}
  void mouseUp(const MouseEvent&)override{trigger(jmin(995,310+std::abs(pull)*56));pull=0;getParentComponent()->repaint();}
 } coils[3];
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
  for(int j=0;j<5;j++)zone(Tension+j,23+119*j,275,118,86);
  for(int j=0;j<3;j++){
   auto& coil=coils[j];addAndMakeVisible(coil);coil.setBounds(362,230+50*j,544,50);
   coil.setMouseCursor(MouseCursor::DraggingHandCursor);
   coil.trigger=[this,j](int force){proc.strike.store(j*1000+force);};
  }
  zone(Early,22,274,145,85);zone(Spacing,167,274,143,85);
  zone(Feedback,313,274,150,85);zone(Bloom,465,274,151,85);
  auto key=[&](int i,String name,int x,int y,int w,int h,std::function<void()> fn){
   auto& b=keys[i];addAndMakeVisible(b);b.setBounds(x*2,y*2,w*2,h*2);b.setButtonText(name);
   b.setMouseCursor(MouseCursor::PointingHandCursor);
   b.onClick=[this,fn]{fn();timerCallback();repaint();};
  };
  for(int j=0;j<3;j++)key(j,names[j],112+39*j,13,39,26,[this,j]{proc.set(Spring,0);proc.set(Mode,float(j));proc.set(Memory,0);});
  key(3,"Previous",311,13,21,26,[this]{load(current-1);});
  key(4,"Presets",333,13,139,26,[this]{
   PopupMenu menu;
   const StringArray groups{"Original","Short spaces","Keys","Returns","Ambient","Pitch","Drums & rooms","Keys & voice","Dub sends","Long tails","Memory","Spring"};
   constexpr int starts[]={0,6,11,15,18,22,24,32,40,46,54,64,69};
   for(int j=0;j<groups.size();j++){
    PopupMenu sub;
    for(int i=starts[j];i<starts[j+1];i++)sub.addItem(i+1,patches[i],true,i==current);
    menu.addSubMenu(groups[j],sub);
   }
   Component::SafePointer<Panel> safe(this);
   menu.showMenuAsync(PopupMenu::Options().withTargetComponent(&keys[4]).withMaximumNumColumns(2),
    [safe](int id){if(safe&&id>0)safe->load(id-1);});
  });
  key(5,"Next",473,13,22,26,[this]{load(current+1);});
  key(6,"Mix lock",498,13,51,26,[this]{locked=!locked;proc.state.state.setProperty("lockMix",locked,nullptr);});
  key(7,"100% wet",550,13,70,26,[this]{proc.set(Mix,1);locked=true;proc.state.state.setProperty("lockMix",true,nullptr);});
  key(8,"Modulation",99,251,43,26,[this]{proc.set(Mod,proc.refs[Mod]->load()>.5f?0.f:1.f);});
  key(9,"Shape",145,251,60,26,[this]{proc.set(Wave,proc.refs[Wave]->load()>.5f?0.f:1.f);});
  key(10,"Memory",229,13,42,26,[this]{proc.set(Spring,0);proc.set(Memory,1);});
  key(11,"Freeze",505,48,89,25,[this]{proc.set(Freeze,proc.refs[Freeze]->load()>.5f?0.f:1.f);});
  key(12,"Advanced",523,368,96,28,[this]{tankPage=false;advanced=!advanced;showPage();});
  key(13,"Spring",271,13,39,26,[this]{proc.set(Spring,1);tankPage=true;advanced=false;showPage();});
  key(14,"Crash",505,76,89,22,[this]{proc.strike.store(3920);});
  key(15,"Tank",431,368,84,28,[this]{tankPage=!tankPage;advanced=false;showPage();});
  tankPage=proc.refs[Spring]->load()>.5f;
  showPage();
  current=jlimit(0,patches.size()-1,int(proc.state.state.getProperty("presetIndex",0)));
  locked=bool(proc.state.state.getProperty("lockMix",proc.refs[Mix]->load()>=.999f));
  stamp=juce::Time::getMillisecondCounterHiRes();timerCallback();startTimerHz(60);
 }
 void showPage(){
  bool spring=proc.refs[Spring]->load()>.5f;
  if(!spring)tankPage=false;
  for(auto& coil:coils){coil.setVisible(spring);if(spring)coil.toFront(false);}
  keys[14].setVisible(spring);keys[15].setVisible(spring);
  for(int i=Tension;i<=Drive;i++)zones[i].setVisible(tankPage);
  for(int i:{Spin,Wander,HP,Bass,Cut,Age})zones[i].setVisible(!advanced&&!tankPage);
  keys[8].setVisible(!advanced&&!tankPage);keys[9].setVisible(!advanced&&!tankPage);
  for(int i:{Early,Spacing,Feedback,Bloom})zones[i].setVisible(advanced);
 }
 void load(int n){
  current=(n+patches.size())%patches.size();
  proc.state.state.setProperty("presetIndex",current,nullptr);
  proc.loadPreset(current,locked);if(current>=64){advanced=false;tankPage=true;}showPage();timerCallback();repaint();
 }
 void timerCallback()override{
  bool changed=false;int over=0;
  for(int i=0;i<Count;i++){
   float next=proc.refs[i]->load();if(next!=v[i])changed=true;v[i]=next;
   if(zones[i].isMouseOverOrDragging())over=i;
  }
  for(int j=0;j<16;j++)if(keys[j].isMouseOver())over=Count+j;
  if(keys[14].isVisible()!=(v[Spring]>.5f))showPage();
  double now=juce::Time::getMillisecondCounterHiRes();
  if(v[Freeze]<.5f&&v[Mod]>.5f&&v[Wander]>.0001f){
   phase=std::fmod(phase+jlimit(0.,60.,now-stamp)*.001*v[Spin]*MathConstants<double>::twoPi,
                   MathConstants<double>::twoPi*10);
   changed=true;
  }
  if(v[Spring]>.5f&&v[Freeze]<.5f){float next=jmin(1.f,jmax(level*.87f,proc.motion.load()*5));if(next>.002f||level>.002f){changed=true;pulse=std::fmod(pulse+.56,MathConstants<double>::twoPi);}level=next;}
  stamp=now;if(changed||over!=hot)repaint();hot=over;
 }
 double n(int i)const{return (v[i]-spec[i].min)/(spec[i].max-spec[i].min);}
 String value(int i)const{
  if(i==Mix||i==Diff||i==Age||i==Duck||i==Early||i==Feedback||i>=Tension)return String(roundToInt(100*v[i]))+"%";
  return String(v[i],spec[i].step>=1?0:i==Pre?1:2)+spec[i].unit;
 }
 void paint(Graphics& g)override{
  using namespace ui;
  Grid p(640,410);
  auto ink=[&](int i){return hot==i?R:K;};
  auto grip=[&](int i,int x,int y){
   p.box(x-4,y-4,9,9,W);p.box(x-3,y-3,7,7,ink(i));p.box(x-1,y-1,3,3,W);
  };
  int mode=v[Spring]>.5f?4:v[Memory]>.5f?3:int(v[Mode]);bool frozen=v[Freeze]>.5f;bool on=v[Mod]>.5f,wave=v[Wave]>.5f;
  double motion=on?n(Wander):0;
  p.box(0,0,640,410,B);p.box(10,11,624,391);p.box(7,8,624,391);p.box(8,9,622,389,W);
  p.box(8,9,622,34,G);p.box(8,43,622,1);
  int tabs[]={112,151,190,229,271,310};
  for(int i=0;i<5;i++)if(i==mode||hot==Count+(i==4?13:i==3?10:i))p.box(tabs[i],15,tabs[i+1]-tabs[i],22,i==mode?R:W);

  p.box(310,16,1,20,D);p.box(495,16,1,20,D);
  if(locked)p.box(499,15,50,22,K);
  if(v[Mix]>.999f)p.box(551,15,67,22,R);
  for(int x=28;x<616;x+=10)for(int y=56;y<248;y+=10)p.dot(x,y,L);
  p.box(505,50,89,21,frozen?R:K);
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
   ripple[i+176]=amp*(wave?sin(6*x-phase):.64*sin(5*x-phase)+.36*sin(11*x-phase*.7));
   tone[i+176]=(1.-.85*n(HP)*exp(-9*(x+.58)*(x+.58)))*
               (1.-.8*(1-n(Cut))*exp(-7*(x-.69)*(x-.69)));
  }
  if(mode==4){
   p.box(505,76,89,22,hot==Count+14?R:L);
   for(int x:{167,457}){
    p.box(x+2,116,14,78);p.box(x,114,14,78);p.box(x+1,115,12,76,G);
    for(int y:{119,186}){p.box(x+4,y-2,6,5);p.line(x+5,y+1,x+8,y-1,W);}
   }
   for(int j=0;j<3;j++){
    int y=128+j*25;
    for(int x:{181,444}){
     p.box(x,y-6,9,13);
     for(int k=1;k<9;k+=2)p.box(x+k,y-4,1,7,x==181?R:W);
    }
    int steps=1100;
    for(int pass=0;pass<2;pass++){
     int px=0,py=0;
     for(int k=0;k<=steps;k++){
      double t=double(k)/steps,angle=t*MathConstants<double>::twoPi*(26+4*j+9*n(Size));
      double crest=(ripple[roundToInt(254*t)+49]*.38+coils[j].pull
                  +level*8*sin(22*t-pulse+j))*sin(MathConstants<double>::pi*t);
      int X=roundToInt(190+254*t+3.8*cos(angle));
      int Y=y+roundToInt((8.5-3*n(Tension))*sin(angle)+crest);
      if(k&&((cos(angle)>0)==(pass==1))){
       p.line(px,py,X,Y,pass?(keys[14].isMouseButtonDown()?R:K):D);
       if(pass)p.line(px,py+1,X,Y+1,K);
      }
      px=X;py=Y;
     }
    }
   }
  }else{
  for(int row=0;row<45;row++){
   double z=(row-22)/22.;int prev=-1;
   double dither=1+sin(z*8)*.25;
   for(int i=-176;i<=176;i++){
    double x=i/radius;
    double span=mode==0?.97-.18*z*z:mode==1?.99-.39*z*z:mode==2?1-.40*z*z-.11*abs(z):.93-.10*floor((z+1)*2.5);
    if(abs(x)>span){prev=-1;continue;}
    double q=z+.19-.31*n(Bloom);
    double env=pow(jmax(0.,1-x*x),.55);
    double a=0,ridge=0;
    if(mode==0){ // a pair of linked plate lobes
     double r=(abs(x)-.46)*2.9;
     a=exp(-r*r-2.7*q*q);ridge=.36+.35*cos(9*x);
     env=.95-.12*abs(x);
    }else if(mode==1){ // soft folds
     double fold=cos(x*7+z*2.7+.9*sin(z*3));
     a=exp(-q*q*(1.9+3*(1-n(Diff))));
     ridge=.48+.68*fold;
    }else if(mode==2){ // receding serrated ridges
     double peak=1-abs(sin(6*x+2*z+sin(11*x+z)));
     a=exp(-q*q*1.35)*(.44+.56*pow(abs(cos(5.4*z)),3));
     ridge=1.6*peak;
    }else{ // terraced steps
     double block=floor((x+1)*7);
     a=.46+.52*cos(.81*block+floor((z+1)*3)*1.32);
     a=.4+.6*a;ridge=.4+.5*sin(block*2.3);env=1;
    }
    double height=(29+34*n(dvd::Time)+25*ridge+15*n(Bass)*(1-x)*.5+ripple[i+176]
                +v[Age]*3*sin(47*x+z*9)+n(Cut)*3*sin(21*x+z*4))*tone[i+176];
    double ordinate=161+z*45-env*a*height+4*sin(5*x+z*5)*env;
    if(ordinate<115)ordinate=115-22*std::tanh((115-ordinate)/22);
    int y=jlimit(92,214,roundToInt(ordinate));
    if(mode==3)y=(y/6)*6;
    if(frozen)y=(y/5)*5;
    int u=317+i;p.box(u,y,1,214-y,W);
    for(int k=1;k<=4;k++)p.shade(u,y+k,int((2+10*v[Age]+6*v[Feedback]+3*n(Diff))*a*dither*env));
    if(prev>=0)p.line(u-1,prev,u,y,row==22&&on&&motion>0?R:K);
    prev=y;
   }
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
  for(int j=0;j<6&&v[Early]>.01f;j++){
   int u=delay+3+int((j+1)*n(Spacing)*8);
   int h=roundToInt(v[Early]*(16-2*j));p.line(u,158-h,u,158+h,R);
  }
  p.line(25,263,612,263);
  if(tankPage){
   p.box(25,255,124,17,W);p.box(25,260,6,6);
   for(int j=0;j<5;j++){
    int left=33+j*119;double amt=n(Tension+j);
    for(int x=0;x<96;x++){
     double t=x/95.;
     double y=j==0?(14-9*amt)*sin(t*(29+24*amt)):j==1?14*sin(t*9+amt*49*t*t):j==2?16*sin(30*t)*exp(-t*amt*6):j==3?13*sin(17*t)*cos(amt*7*t):16*tanh((1+amt*6)*sin(t*6.28));
     p.box(left+x,301+roundToInt(y),1,2,ink(Tension+j));
     if(j==3)p.dot(left+x,301-roundToInt(y),D);
    }
    grip(Tension+j,left+roundToInt(95*amt),321);
   }
  }else if(!advanced){
  for(int x:{25,221,499}){p.box(x,255,x==25?184:66,17,W);p.box(x,260,6,6);}
  p.box(99,255,43,17,on?R:K);p.box(145,255,60,17,L);
  for(int x=26;x<=612;x+=4)p.dot(x,303,D);
  int previous=0,y1=0,y2=0;
  for(int x=28;x<=201;x++){
   double a=(.064+.14*n(Spin))*(x-28),t=on&&motion>0?phase:0.;
   int y=303-roundToInt((4+17*n(Wander))*(wave?sin(a-t):.64*sin(a-t)+.36*sin(1.7*a-t*.7)));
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
  }else{
   for(int x:{25,315,470}){p.box(x,255,109,17,W);p.box(x,260,6,6);}
   for(int i=0;i<12;i++){
    int x=39+i*int(9+14*n(Spacing)),h=int(3+(36-2*i)*n(Early));
    p.box(x,319-h,2,h,i==0?R:K);
    for(int j=3;j<8;j++)p.line(x+j,319-h/j,x+j,319,D);
   }
   p.line(34,319,305,319);grip(Early,40,316-int(36*n(Early)));
   grip(Spacing,39+11*int(9+14*n(Spacing)),319);
   for(int x=0;x<132;x++){
    double t=x/131.;
    int y=301-roundToInt(19*sin(24*t)*exp(-t*(.25+3*n(Feedback))));
    for(int k=jmin(y,301);k<=jmax(y,301);k++)p.shade(322+x,k,7);
    p.dot(322+x,y);
    double b=.04+.7*n(Bloom);
    int h=roundToInt(38*jmin(1.,t/b)*exp(-jmax(0.,t-b)*4));
    if(x%3==0)p.line(478+x,319,478+x,319-h,ink(Bloom));
   }
   grip(Feedback,322+roundToInt(n(Feedback)*130),301);
   grip(Bloom,478+roundToInt(131*(.04+.7*n(Bloom))),281);
  }
  p.box(8,365,622,1);p.box(8,366,622,32,G);p.box(523,371,96,22,advanced?R:K);if(mode==4)p.box(431,371,84,22,tankPage?R:K);p.show(g);
  auto center=[&](String s,int x,int y,int size,uint32 colour=K,bool bold=false,int w=92){
   label(g,s,x-w/2,y-size/2-2,w,size+4,size,colour,Justification::centred,bold);
  };
  label(g,"dvd.space",16,9,100,34,20,K,Justification::centredLeft,true);
  for(int i=0;i<5;i++)center(i==4?String("SPRING"):i==3?String("MEMORY"):names[i].toUpperCase(),(tabs[i]+tabs[i+1])/2,26,9,mode==i?W:K,true,tabs[i+1]-tabs[i]);
  bool changed=false;for(int i=0;i<Count;i++)if(std::abs(v[i]-patch[current][i])>.001f)changed=true;
  center("<",322,26,14,ink(Count+3));center(">",484,26,14,ink(Count+5));
  center(patches[current]+(changed?" *":""),402,26,11,ink(Count+4),true,140);
  center("LOCK",524,26,9,locked?W:ink(Count+6),true);
  center("100% WET",584,26,10,v[Mix]>.999f?W:ink(Count+7),true);
  label(g,mode==4?"05  SPRING TANK":mode==3?"04  MEMORY BANK":mode==0?"01  FIGURE EIGHT PLATE":mode==1?"02  ALLPASS RING":"03  16 LINE FDN",36,53,138,14,9);
  center(frozen?"THAW":"FREEZE",549,60,10,W,true);if(mode==4){center("CRASH",549,87,10,hot==Count+14?W:K,true);center(tankPage?"< MAIN":"TANK  >",473,382,10,W,true);}else center("DRY",570,89,9,D);
  center("IN",27,174,9);center("OUT",610,174,9);
  auto mark=[&](int i,int x,int y,bool big=false){
   auto colour=(!on&&(i==Spin||i==Wander)&&hot!=i)?D:ink(i);
   center(i==Feedback?String("COLOUR"):String(spec[i].name).toUpperCase(),x,y,10,colour,true);
   center(value(i),x,y+(big?16:13),big?16:12,colour);
  };
  mark(dvd::Time,231,60,true);mark(Size,384,60,true);mark(Pre,80,108);
  mark(Duck,80,223);mark(Diff,247,223);mark(Width,373,223);mark(Mix,558,198,true);
  if(tankPage){
   label(g,"SPRING MECHANICS",36,254,110,18,9,K,Justification::centredLeft,true);
   for(int j=0;j<5;j++)mark(Tension+j,81+j*119,334);
  }else if(advanced){
   label(g,"EARLY REFLECTIONS",36,254,105,18,9,K,Justification::centredLeft,true);
   label(g,"FEEDBACK",326,254,96,18,9,K,Justification::centredLeft,true);
   label(g,"LATE FIELD",481,254,96,18,9,K,Justification::centredLeft,true);
   mark(Early,90,334);mark(Spacing,236,334);mark(Feedback,388,334);mark(Bloom,545,334);
  }else{
  label(g,"MODULATION",36,254,63,18,9,K,Justification::centredLeft,true);
  center(on?"ON":"OFF",120,263,10,W,true);
  center(wave?"WAVE":"DRIFT",175,263,10,ink(Count+9),true);
  label(g,"TONE",232,254,48,18,9,K,Justification::centredLeft,true);
  label(g,"TEXTURE",510,254,54,18,9,K,Justification::centredLeft,true);
  mark(Spin,64,334);mark(Wander,153,334);mark(HP,260,334);mark(Bass,343,334);mark(Cut,433,334);mark(Age,556,334);
  }
  static const char* tips[]={
   "drag a drawing to edit. double-click to reset.",
   "shape the decay time.","delay the first reflections.","scale the room. fast changes can bend pitch.",
   "spread echoes into a denser tail.","set wave frequency or drift speed.","set modulation depth in milliseconds.",
   "dampen high frequencies in the reverb.","scale bass decay below 360 Hz.","remove lows from the wet signal.",
   "add saturation, bandwidth loss and quantisation.","adjust stereo width.","blend dry signal and reverb.",
   "","","reduce the reverb while the input plays, then let the tail bloom.",
   "","blend in the first reflections.","spread the reflections over time.","darken and saturate each feedback pass.","spread the late reverb onset over time.","",
   "","tighten the springs.","increase dispersion.","absorb high frequencies.","couple the three returns.","push the input driver.",
   "figure-eight plate","allpass ring","sixteen-line feedback network","previous preset","choose a preset",
   "next preset","keep the current mix when loading presets.","set mix to full wet and lock it for returns.",
   "enable or disable delay modulation without losing the depth setting.","switch between random drift and smooth sine waves.",
   "eight quantised delay lines.","hold the last 560 ms of wet signal. click again to release.","switch between tone controls and the advanced field.",
   "select spring. drag and release a coil or play MIDI 36-39.","strike all three coils.","show spring mechanics."};
  label(g,"> "+String(tips[hot]),20,366,mode==4?405:498,32,10);
  center(advanced?"<  MAIN":"ADVANCED  >",571,382,10,W,true);
 }
};
