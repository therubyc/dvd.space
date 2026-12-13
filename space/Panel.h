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
struct Chip:TextButton {
    void paintButton(Graphics& g,bool hover,bool down)override{
        int w=getWidth()/2,h=getHeight()/2;
        bool on=getToggleState()||down;
        g.fillAll(Colour(K));g.setColour(Colour(on?R:hover?W:L));g.fillRect(2,2,2*w-6,2*h-6);
        label(g,getButtonText(),0,0,w-1,h-1,10,on?W:K,Justification::centred,true);
    }
};
struct Tile:Slider {
    int id=1;
    Tile(){
        setSliderStyle(RotaryHorizontalVerticalDrag);
        setTextBoxStyle(NoTextBox,false,0,0);
        setMouseDragSensitivity(190);
        setMouseCursor(MouseCursor::UpDownResizeCursor);
    }
    void mouseEnter(const MouseEvent& e)override{Slider::mouseEnter(e);repaint();}
    void mouseExit(const MouseEvent& e)override{Slider::mouseExit(e);repaint();}
    void paint(Graphics& g)override{
        int w=getWidth()/2,h=getHeight()/2,c=w/2,m=h/2+6;
        Grid p(w,h);
        auto s=spec[id];
        double v=(getValue()-s.min)/(s.max-s.min);
        bool hot=isMouseOverOrDragging();
        uint32 ink=hot?R:K;
        p.box(0,0,w,h,ink);p.box(1,1,w-2,h-2,W);
        for(int i=6;i<w-4;i+=5)p.dot(i,m,G);
        if(id==dvd::Time){
            for(int i=0;i<34;i++){
                int a=int(48*exp(-i/(5+24*v))*(.8+.2*cos(i*2.3)));
                p.box(10+3*i,m+22-a,2,a,i==0?R:K);
                p.dot(10+3*i,m+19-int(48*exp(-i/(5+24*v))),D);
            }
        }else if(id==Size){
            for(int i=0;i<6;i++){
                int u=int((19+24*v)*(1-.124*i)),z=int((12+14*v)*(1-.124*i));
                int x=c+i*2,y=m-i;
                p.line(x-u,y-z,x+u,y-z);p.line(x-u,y+z,x+u,y+z);
                p.line(x-u,y-z,x-u,y+z);p.line(x+u,y-z,x+u,y+z);
                for(int sign:{-1,1})p.dot(x+sign*u,y+z,R);
            }
        }else if(id==Pre){
            int a=19+int(74*v);
            p.box(10,m-22,2,44);
            p.line(11,m-26,a,m-26,R);p.box(a-1,m-28,3,5,R);
            for(int x=a;x<w-6;++x){
                int t=x-a,b=int(20*exp(-t/9.)*(.65+.35*cos(t*2.6)));
                p.line(x,m-b,x,m+b);
            }
        }else if(id==Mix){
            for(int y=-26;y<=26;y++)for(int x=-46;x<=46;x++){
                int a=(x+19)*(x+19)+y*y,b=(x-19)*(x-19)+y*y;
                if(a<676||b<676)p.shade(c+x,m+y,a>620&&b>620?16:int((a<676?1-v:0)*16+(b<676?v:0)*16));
            }
        }else if(id==Diff||id==Age){
            for(int x=0;x<128;x++)for(int y=-15;y<=15;y++){
                double level=id==Diff?exp(-abs(y)/(.9+v*12))*12:8+6*sin(x*.14+y*.17);
                if(id==Age)level=round(level/(1+v*7))*(1+v*7);
                p.shade(c-64+x,m+y,int(level));
            }
        }else if(id==Width||id==Spin){
            for(int i=0;i<380;i++){
                double a=i*.0165;
                if(id==Width)p.dot(c+int((6+52*v)*sin(a)),m+int(15*sin(a*2)));
                else{
                    p.dot(c+int(40*cos(a)),m+int(15*sin(a)));
                    if(i%19==0&&i<380*v)p.line(c+int(27*cos(a)),m+int(10*sin(a)),c+int(40*cos(a)),m+int(15*sin(a)));
                }
            }
        }else{
            for(int x=0;x<128;x++){
                double y=id==Cut? -12+jmax(0.,x-15-97*v)*.8:
                         id==HP? -12+jmax(0.,13+92*v-x)*.8:
                         id==Bass? 12-26*exp(-x/(14+90*v)):
                         12*v*sin(.145*x+.8*sin(.23*x));
                int z=m+jlimit(-15,15,int(y));
                if(id!=Wander)for(int j=z;j<m+15;j++)p.shade(c+x-64,j,3);
                p.box(c+x-64,z,1,2);
                if(id==Wander)p.dot(c+x-64,m-int(y),D);
            }
        }
        p.box(5,h-6,w-10,2,G);int n=int((w-10)*v);
        p.box(5,h-6,n,2,ink);if(v>.75)p.box(5+(w-10)*3/4,h-6,n-(w-10)*3/4,2,R);
        p.show(g);
        label(g,String(s.name).toUpperCase(),5,2,w-10,14,10,ink,Justification::centredLeft,true);
        String val=String(getValue(),s.step>=1?0:s.step>=.5f?1:2)+s.unit;
        if(id==Mix||id==Diff||id==Age)val=String(roundToInt(getValue()*100))+"%";
        label(g,val,4,2,w-9,14,10,hot||v>.75?R:K,Justification::centredRight);
    }
};
}

struct Panel:AudioProcessorEditor,private Timer {
    Processor& proc;
    ui::Chip modes[3],wet;
    struct Presets:ComboBox {
        void paint(Graphics& g)override{
            g.fillAll(Colours::black);g.setColour(Colours::white);g.fillRect(2,2,getWidth()-4,getHeight()-4);
            ui::label(g,getTextWhenNothingSelected(),6,0,133,21,10,ui::K,Justification::centredLeft,true);
            g.setColour(Colours::black);
            for(int i=0;i<5;i++)g.fillRect(getWidth()-26+i*2,16+i*2,18-i*4,2);
        }
    } menu;
    ui::Tile tiles[12];
    std::unique_ptr<State::SliderAttachment> bind[12];
    float history[134]{};
    double phase=0;
    int engine=-1,hover=-1;
    Panel(Processor& pr):AudioProcessorEditor(pr),proc(pr){
        setOpaque(true);setSize(1280,820);
        for(int j=0;j<3;j++){
            auto& b=modes[j];addAndMakeVisible(b);b.setBounds(294+j*137,12,130,44);
            b.setButtonText(names[j].toUpperCase());b.onClick=[this,j]{proc.set(0,float(j));};
        }
        addAndMakeVisible(menu);menu.setBounds(752,12,315,42);menu.addItemList(patches,1);
        menu.setTextWhenNothingSelected("LOAD PRESET");
        menu.setColour(ComboBox::backgroundColourId,Colours::white);
        menu.setColour(ComboBox::textColourId,Colours::black);
        menu.setColour(ComboBox::arrowColourId,Colours::black);
        menu.setColour(ComboBox::outlineColourId,Colours::black);
        menu.onChange=[this]{
            int n=menu.getSelectedItemIndex();
            if(n>=0){
                bool send=proc.refs[Mix]->load()>.9999f;
                for(int i=0;i<(send?Mix:Count);i++)proc.set(i,patch[n][i]);
                menu.setSelectedId(0,dontSendNotification);
                menu.setTextWhenNothingSelected(patches[n]);
            }
        };
        wet.setButtonText("100% WET");addAndMakeVisible(wet);wet.setBounds(1082,12,178,44);
        wet.onClick=[this]{proc.set(Mix,1);};
        const int order[]={dvd::Time,Size,Pre,Mix,Diff,Spin,Wander,Width,HP,Cut,Bass,Age};
        for(int j=0;j<12;j++){
            auto& s=tiles[j];s.id=order[j];addAndMakeVisible(s);
            if(j<4)s.setBounds((386+122*(j%2))*2,(48+96*(j/2))*2,234,182);
            else s.setBounds((15+154*(j%4))*2,(249+66*((j-4)/4))*2,296,124);
            s.setName(spec[s.id].name);
            bind[j]=std::make_unique<State::SliderAttachment>(proc.state,spec[s.id].name,s);
            s.setDoubleClickReturnValue(true,patch[0][s.id]);
        }
        timerCallback();startTimerHz(60);
    }
    void timerCallback()override{
        int m=int(proc.refs[0]->load());
        int h=0;
        for(auto& t:tiles)if(t.isMouseOverOrDragging())h=t.id;
        if(menu.isMouseOver(true))h=13;
        if(wet.isMouseOver())h=14;
        for(int j=0;j<3;j++){
            modes[j].setToggleState(m==j,dontSendNotification);
            if(modes[j].isMouseOver())h=15+j;
        }
        wet.setToggleState(proc.refs[Mix]->load()>.9999f,dontSendNotification);
        if(h!=hover){hover=h;repaint(0,778,1280,42);}
        if(engine!=m) repaint(30,94,718,30); engine=m;
        std::move(history+1,history+134,history);
        history[133]=jmax(history[132]*.91f,std::sqrt(jlimit(0.f,1.f,proc.level.exchange(0))));
        phase+=.003+.009*proc.refs[Spin]->load();
        repaint(30,124,718,340);
    }
    void field(Graphics& g){
        using namespace ui;
        Grid p(359,170);p.box(0,0,359,170,W);
        for(int y=8;y<166;y+=10)for(int x=9;x<355;x+=10)p.dot(x,y,G);
        for(int y:{10,132})for(int x:{10,348}){
            p.box(x-3,y,7,1,R);p.box(x,y-3,1,7,R);
        }
        double size=proc.refs[Size]->load(),width=proc.refs[Width]->load();
        double depth=proc.refs[dvd::Time]->load(),wander=proc.refs[Wander]->load();
        // Draw back-to-front slices. White occlusion keeps the silhouette legible.
        for(int row=0;row<49;row++){
            double z=(row-24)/24.;
            int last=0;
            for(int i=-154;i<=154;i++){
                double x=i/(80+30*width+16*size),d=sqrt(x*x+z*z);
                double a=atan2(z,x)+phase;
                double target=engine==0?.58*abs(cos(a))+.15:engine==1?.59+.055*sin(4*a):.63+.08*cos(8*a);
                double q=(d-target)*(6.6-2*size);
                double amp=exp(-q*q);
                double rise=amp*(31+depth*1.6+7*cos(3*a)+wander*3*sin(7*a)+17*history[133-row]);
                int y=jlimit(4,139,int(89+z*46-rise+3*sin(22*d-phase)*exp(-d)));
                int u=179+i;
                if(d<1.09){
                    p.box(u,y,1,140-y,W);
                    if(amp>.08)for(int k=1;k<=4;k++)p.shade(u,y+k,int(amp*(8-6*cos(a))));
                    if(last)p.line(u-1,last,u,y,row%12==0?R:K);
                    last=y;
                }else last=0;
            }
        }
        p.box(0,143,359,27,K);
        for(int i=0;i<134;i++){
            int n=int(history[i]*11);p.box(78+2*i,156-n,1,1+2*n,i>128?R:W);
        }
        Graphics::ScopedSaveState save(g);g.setOrigin(30,124);p.show(g);
        label(g,"OUT  L+R",7,143,70,26,10,W);
    }
    void paint(Graphics& g)override{
        using namespace ui;
        if(g.getClipBounds().getX()>=30&&g.getClipBounds().getRight()<=748&&g.getClipBounds().getY()>=124&&g.getClipBounds().getBottom()<=464){field(g);return;}
        g.fillAll(Colour(B));
        auto box=[&](int x,int y,int w,int h,uint32 c){g.setColour(Colour(c));g.fillRect(x*2,y*2,w*2,h*2);};
        box(0,0,640,34,G);box(0,33,640,1,K);
        label(g,"dvd.space",10,0,128,33,24,K,Justification::centredLeft,true);
        auto frame=[&](int x,int y,int w,int h){
            box(x+3,y+3,w,h,K);box(x,y,w,h,K);box(x+1,y+1,w-2,h-2,G);
        };
        frame(10,43,369,197);frame(381,43,249,197);frame(10,244,620,138);
        box(15,47,359,15,R);box(20,52,5,5,W);
        label(g,engine==0?"01   SILVER   /   FIGURE EIGHT PLATE":engine==1?"02   VELVET   /   ALLPASS RING":"03   ORBIT   /   16 LINE FDN",30,47,330,15,10,W);
        field(g);
        box(0,391,640,19,G);box(0,390,640,1,K);
        static const char* tips[]={
            "drag a display to edit its value. double-click to reset.",
            "set the target decay time in seconds.","delay the first reflections.",
            "scale the internal delay lines. moving this can bend pitch.",
            "spread individual echoes into a denser tail.","set how often the modulation picks a new target.",
            "set the amount of delay drift in milliseconds.","soften high frequencies in the tail.",
            "multiply the decay time below 360 Hz.","remove low frequencies from the wet signal.",
            "add bandwidth loss, saturation and quantisation.","adjust the stereo spread of the reverb.",
            "blend the dry signal with the reverb.","load a preset. full wet stays active on returns.",
            "set mix to 100 percent for a return track.","select the figure-eight plate.",
            "select the allpass ring.","select the sixteen-line feedback network."};
        label(g,"> "+String(tips[jmax(0,hover)]),10,391,545,19,10);
        label(g,"DVD / 0.3",547,391,83,19,10,K,Justification::centredRight);
    }
};


