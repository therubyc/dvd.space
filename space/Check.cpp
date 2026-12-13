#include <juce_audio_utils/juce_audio_utils.h>
#include <iostream>
#include <fstream>
using namespace juce;
int main(){
 ScopedJuceInitialiser_GUI gui;
 std::unique_ptr<AudioProcessor> p(createPluginFilter());
 auto params=p->getParameters();
 auto set=[&](int i,float x){params[i]->setValueNotifyingHost(x);};
 if(params.size()!=13)return 1;
 MemoryBlock saved;p->getStateInformation(saved);set(0,0);set(12,1);p->setStateInformation(saved.getData(),int(saved.getSize()));
 if(std::abs(params[12]->getValue()-.3f)>.001f ||params[0]->getValue()!=.5f)return 2;
 {
 std::unique_ptr<AudioProcessorEditor> ui(p->createEditor());
 auto img=ui->createComponentSnapshot(ui->getLocalBounds());
 File file=File::getCurrentWorkingDirectory().getChildFile("dvd.space-03.png");file.deleteFile();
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
 if(n%300==0)for(int j=0;j<13;j++)set(j,j==0?float(n/300%3)*.5f:float((n/300+j)%2));
 odd.clear();odd.setSample(n%2,0,.2f);p->processBlock(odd,midi);
 for(int j=0;j<2;j++)for(int k=0;k<127;k++)if(!std::isfinite(odd.getSample(j,k))||std::abs(odd.getSample(j,k))>5)return 8;
 }
 std::cout<<"PASS"<<std::endl;
}

