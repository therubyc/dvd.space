#include <juce_audio_utils/juce_audio_utils.h>
#include <iostream>
#include <fstream>
using namespace juce;
int main(){
 ScopedJuceInitialiser_GUI gui;
 std::unique_ptr<AudioProcessor> p(createPluginFilter());
 auto params=p->getParameters();
 auto set=[&](int i,float x){params[i]->setValueNotifyingHost(x);};
 if(params.size()!=28)return 1;
 MemoryBlock saved;p->getStateInformation(saved);set(0,0);set(12,1);p->setStateInformation(saved.getData(),int(saved.getSize()));
 if(std::abs(params[12]->getValue()-.3f)>.001f ||params[0]->getValue()!=.5f)return 2;
 {
 std::unique_ptr<AudioProcessorEditor> ui(p->createEditor());
 auto img=ui->createComponentSnapshot(ui->getLocalBounds());
 File file=File::getCurrentWorkingDirectory().getChildFile("dvd.space-06.png");file.deleteFile();
 FileOutputStream stream(file);PNGImageFormat().writeImageToStream(img,stream);
 }
 MidiBuffer midi;
 for(int rate:{44100,48000,96000})for(int mode=0;mode<3;mode++){
 set(0,mode*.5f);set(12,1);
 p->prepareToPlay(rate,256);AudioBuffer<float> buf(2,256);
 double power=0,tail=0;float peak=0;
 for(int n=0;n<rate*8;n+=256){
 buf.clear();if(n==0){buf.setSample(0,0,.7f);buf.setSample(1,0,.7f);}
 p->processBlock(buf,midi);
 for(int j=0;j<2;j++)for(int i=0;i<256;i++){float x=buf.getSample(j,i);if(!std::isfinite(x))return 3;
 power+=x*x;if(n>rate*7)tail+=x*x;peak=std::max(peak,std::abs(x));}
 }
 std::cout<<rate<<" "<<mode<<" E "<<power<<" tail "<<tail<<" peak "<<peak<<std::endl;
 if(power<1e-6||peak>2||tail>power*.001)return 4;
 p->releaseResources();
 }
 std::ofstream out("abc.f32",std::ios::binary);
 for(int mode=0;mode<3;mode++){
 set(0,mode*.5f);set(12,.42f);p->prepareToPlay(48000,256);
 std::ifstream src("keys.f32",std::ios::binary);if(!src)return 5;
 AudioBuffer<float> buf(2,256);float temp[512];
 for(int n=0;n<288000;n+=256){
 src.read((char*)temp,sizeof(temp));for(int j=0;j<512;j++)buf.setSample(j%2,j/2,temp[j]);
 p->processBlock(buf,midi);for(int j=0;j<512;j++)temp[j]=buf.getSample(j%2,j/2);
 out.write((char*)temp,sizeof(temp));}
 p->releaseResources();}
 set(12,0);p->prepareToPlay(48000,127);
 AudioBuffer<float> odd(2,127);
 odd.clear();odd.setSample(0,42,.3f);p->processBlock(odd,midi);if(odd.getSample(0,42)!=.3f)return 7;
 for(int n=0;n<6000;n++){
 if(n%300==0)for(int j=0;j<16;j++)set(j,j==0?float(n/300%3)*.5f:float((n/300+j)%2));
 odd.clear();odd.setSample(n%2,0,.2f);p->processBlock(odd,midi);
 for(int j=0;j<2;j++)for(int k=0;k<127;k++)if(!std::isfinite(odd.getSample(j,k))||std::abs(odd.getSample(j,k))>5)return 8;
 }
 // With modulation disabled, depth and oscillator shape have no effect.
 auto render=[&](float enabled,float wave,float depth,float duck){
  set(0,.5f);set(12,1);set(13,enabled);set(14,wave);set(6,depth);set(15,duck);
  p->prepareToPlay(48000,256);
  std::vector<float> result;AudioBuffer<float> block(2,256);
  for(int k=0;k<120;k++){
   block.clear();for(int i=0;i<256;i++)block.setSample(0,i,.3f*std::sin((k*256+i)*.04f));
   p->processBlock(block,midi);
   result.insert(result.end(),block.getReadPointer(0),block.getReadPointer(0)+256);
  }
  p->releaseResources();return result;
 };
 p->setStateInformation(saved.getData(),int(saved.getSize()));
 auto off=render(0,0,1,0),zero=render(1,1,0,0),wave=render(1,1,1,0),drift=render(1,0,1,0);
 if(off!=zero||off==wave||wave==drift||off==drift)return 9;
 auto duck=render(0,0,1,1);
 double dryE=0,duckE=0;
 for(size_t i=0;i<off.size();i++){dryE+=off[i]*off[i];duckE+=duck[i]*duck[i];}
 if(!(duckE<dryE*.5&&duckE>0))return 10;
 p->setStateInformation(saved.getData(),int(saved.getSize()));
 {
  std::unique_ptr<AudioProcessorEditor> editor(p->createEditor());
  auto click=[&](String text){
   for(auto* child:editor->getChildren())if(auto* btn=dynamic_cast<TextButton*>(child))
    if(btn->getButtonText()==text){btn->onClick();return true;}
   return false;
  };
  {
   Image sheet(Image::RGB,1320,576,true);{Graphics g(sheet);g.setColour(Colours::white);g.setFont(21.f);
   int i=0;
   for(auto label:{"Silver","Velvet","Orbit","Memory"}){
    if(!click(label))return 26;
    int x=(i%2)*660,y=(i/2)*288;
    g.drawText(label,x+14,y,600,36,Justification::centredLeft);
    g.drawImage(editor->createComponentSnapshot(editor->getLocalBounds()),x,y+36,660,252,304,180,660,252,false);
    ++i;
   }
   click("Velvet");}
   FileOutputStream stream(File::getCurrentWorkingDirectory().getChildFile("dvd.space-06-fields.png"));
   stream.setPosition(0);stream.truncate();PNGImageFormat().writeImageToStream(sheet,stream);
  }
  if(!click("Modulation")||params[13]->getValue()!=0)return 11;
  if(!click("Next"))return 12;
  for(int index=1;index<=69;index++){
   if(index==67){
    FileOutputStream file(File::getCurrentWorkingDirectory().getChildFile("dvd.space-06-spring.png"));
    file.setPosition(0);file.truncate();
    PNGImageFormat().writeImageToStream(editor->createComponentSnapshot(editor->getLocalBounds()),file);
   }
   if(index==46){
    if(!click("Advanced"))return 20;
    FileOutputStream file(File::getCurrentWorkingDirectory().getChildFile("dvd.space-06-advanced.png"));
    file.setPosition(0);file.truncate();
    PNGImageFormat().writeImageToStream(editor->createComponentSnapshot(editor->getLocalBounds()),file);
    click("Advanced");
   }
   p->prepareToPlay(48000,256);AudioBuffer<float> block(2,256);double energy=0;
   for(int j=0;j<180;j++){
    block.clear();if(j==0)block.setSample(0,0,.4f);
    p->processBlock(block,midi);
    for(int k=0;k<256;k++)for(int ch=0;ch<2;ch++){
     float val=block.getSample(ch,k);if(!std::isfinite(val)||std::abs(val)>2)return 13;
     if(j>0)energy+=val*val;
    }
   }
   if(energy<1e-10)return 14;
   p->releaseResources();
   if(index<69)click("Next");
  }
  if(std::abs(params[12]->getValue()-.3f)>.001f)return 15;
  if(!click("Mix lock")||!click("Next")||std::abs(params[12]->getValue()-.3f)>.001f)return 16;
 }
 // Verify effect paths independently, with matched source, wet mix and seed.
 p->setStateInformation(saved.getData(),int(saved.getSize()));
 for(int i:{16,17,19,20}){
  set(i,1);auto changed=render(0,0,1,0);set(i,0);
  if(off==changed)return 21;
 }
 for(int rate:{44100,48000,96000}){
  set(16,1);set(12,1);set(21,0);
  p->prepareToPlay(rate,256);AudioBuffer<float> block(2,256);
  double first=0,last=0;
  for(int k=0;k<rate*6;k+=256){
   if(k>=rate&&k<rate+256)set(21,1);
   if(k>=5*rate&&k<5*rate+256)set(21,0);
   block.clear();
   if(k<rate)for(int j=0;j<256;j++)block.setSample(0,j,.25f*std::sin((j+k)*.06f));
   p->processBlock(block,midi);
   for(int j=0;j<256;j++){
    float q=block.getSample(0,j);if(!std::isfinite(q)||std::abs(q)>2)return 22;
    if(k>rate*2&&k<rate*3)first+=q*q;
    if(k>rate*4&&k<rate*5)last+=q*q;
   }
  }
  if(first<.01||last<first*.7||last>first*1.3)return 23;
  p->releaseResources();
 }
 p->setStateInformation(saved.getData(),int(saved.getSize()));
 set(22,1);set(12,1);
 for(int rate:{44100,48000,96000}){
  p->prepareToPlay(rate,127);AudioBuffer<float> block(2,127);
  double energy=0;float peak=0;
  for(int n=0;n<rate*4;n+=127){
   block.clear();
   if(!n)midi.addEvent(MidiMessage::noteOn(1,39,1.f),73);
   if(n%1397==0)for(int j=23;j<28;j++)set(j,float((n/1397+j)%2));
   p->processBlock(block,midi);
   for(int ch=0;ch<2;ch++)for(int k=0;k<127;k++){
    float q=block.getSample(ch,k);if(!std::isfinite(q)||std::abs(q)>2.f)return 24;
    energy+=q*q;peak=std::max(peak,std::abs(q));
   }
  }
  std::cout<<"Spring crash "<<rate<<" peak "<<peak<<" energy "<<energy<<std::endl;
  if(energy<.001)return 25;
  p->releaseResources();
 }
 std::cout<<"PASS"<<std::endl;
}

