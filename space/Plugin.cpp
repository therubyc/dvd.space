#include <juce_audio_utils/juce_audio_utils.h>
#include "Space.h"
using namespace juce;
namespace dvd {
struct Spec {const char* name; float min,max,step;const char* unit;};
constexpr Spec spec[Count]={{"Engine",0,2,1,""},{"Time",.4f,10,.01f," s"},{"Predelay",0,200,.5f," ms"},{"Size",.55f,1.6f,.01f,"x"},{"Diffusion",.2f,.95f,.01f,""},{"Spin",.08f,2.5f,.01f," Hz"},{"Wander",0,2,.01f," ms"},{"Damping",1800,16000,50," Hz"},{"Bass RT",.4f,1.4f,.01f,"x"},{"Low cut",20,750,5," Hz"},{"Age",0,1,.01f,""},{"Width",0,1.6f,.01f,"x"},{"Mix",0,1,.01f,""},{"Modulation",0,1,1,""},{"Wave",0,1,1,""},{"Duck",0,1,.01f,""}};
const StringArray names{"Silver","Velvet","Orbit"}, patches{"Late Session","Big Drums (Light)","Orbital Bloom","Brushed Steel","Dub Return","Soft Focus",
 "Dry Booth","Rim Click","Chrome Snare","Break Room","Short Courtyard","Smoked Keys","Midnight Rhodes","Tape Lobby","Still Glass","Submarine Send","Skank Chamber","Warehouse Return","Slow Tide","Ice Shelf","Dust Cathedral","Static Sky","Bent Foil","Liquid Grid"};
constexpr float patch[][Count]={
 {1,2.6f,23,1,.78f,.51f,.56f,6100,.85f,155,.32f,1,.3f,1,0,0},
 {0,1.65f,18,1,.72f,.41f,.22f,7500,.8f,390,0,1,1,1,0,0},
 {2,5.8f,37,1.32f,.85f,.37f,1.35f,4800,1.08f,115,.16f,1.25f,.37f,1,0,0},
 {0,.88f,7,.76f,.87f,.62f,.16f,8900,.62f,245,.29f,.92f,.26f,1,0,0},
 {1,4.7f,113,1.15f,.64f,.74f,1.4f,3900,.81f,280,.85f,.78f,.42f,1,0,0},
 {2,3.8f,12,.89f,.82f,.24f,.75f,6900,.72f,190,.39f,1.18f,.32f,1,0,0},
 {0,0.42f,3,0.6f,0.62f,0.32f,0,8400,0.6f,170,0.1f,0.76f,0.14f,0,0,0},
 {1,0.56f,12,0.72f,0.44f,0.28f,0.13f,9600,0.56f,465,0.24f,0.93f,0.21f,1,0,0.1f},
 {0,1.3f,36,0.94f,0.87f,0.58f,0.29f,9800,0.74f,320,0.1f,1.18f,0.34f,1,1,0.22f},
 {2,0.82f,8,0.78f,0.79f,0.42f,0.18f,5100,0.72f,290,0.48f,1.1f,0.24f,1,0,0.3f},
 {1,0.68f,51,0.7f,0.53f,0.26f,0.21f,4800,0.62f,365,0.37f,1.32f,0.29f,0,0,0.12f},
 {1,2.1f,29,1.06f,0.82f,0.22f,0.35f,4250,0.92f,135,0.54f,1.08f,0.32f,1,0,0.18f},
 {0,3.3f,42,1.13f,0.91f,0.18f,0.38f,5650,0.88f,170,0.33f,1.23f,0.38f,1,1,0.22f},
 {1,1.76f,16,0.91f,0.73f,0.38f,0.84f,3500,1.02f,210,0.79f,0.91f,0.32f,1,0,0.11f},
 {0,4.35f,21,1.23f,0.88f,0.2f,0.3f,12700,0.71f,240,0.04f,1.34f,0.34f,0,0,0.18f},
 {2,5.4f,124,1.34f,0.75f,0.19f,1.12f,2700,1.18f,190,0.73f,1.12f,1,1,1,0.48f},
 {1,2.45f,88,0.8f,0.54f,0.39f,0.73f,4600,0.86f,325,0.66f,1.28f,1,1,0,0.37f},
 {0,4.2f,66,1.3f,0.81f,0.21f,0.53f,6800,0.84f,285,0.38f,1.47f,1,1,1,0.6f},
 {2,7.9f,57,1.44f,0.92f,0.1f,1.42f,5700,1.1f,125,0.21f,1.39f,0.51f,1,1,0.16f},
 {0,8.4f,81,1.51f,0.94f,0.14f,0.56f,11800,0.63f,305,0.04f,1.52f,0.47f,1,1,0.25f},
 {1,6.7f,64,1.46f,0.86f,0.27f,0.87f,3800,1.16f,175,0.8f,1.33f,0.48f,1,0,0.28f},
 {2,9.5f,35,1.54f,0.9f,0.13f,0.8f,7200,0.97f,230,0.12f,1.5f,0.52f,0,0,0.12f},
 {0,1.85f,45,0.8f,0.65f,1.32f,1.55f,8100,0.61f,345,0.45f,1.22f,0.33f,1,1,0.31f},
 {2,3.73f,19,1.17f,0.71f,0.83f,1.8f,4900,0.96f,235,0.41f,1.48f,0.41f,1,0,0.34f}};
using State=AudioProcessorValueTreeState;
State::ParameterLayout layout(){
 State::ParameterLayout l;
 l.add(std::make_unique<AudioParameterChoice>(ParameterID{"Engine",1},"Engine",names,1));
 for(int i=1;i<Count;i++){
 auto s=spec[i];
 l.add(std::make_unique<AudioParameterFloat>(ParameterID{s.name,1},s.name,NormalisableRange<float>(s.min,s.max,s.step),patch[0][i],AudioParameterFloatAttributes().withLabel(s.unit)));}
 return l;
}
struct Processor:AudioProcessor{
 State state{*this,nullptr,"Space",layout()};
 void loadPreset(int index,bool lock){
  if(!isPositiveAndBelow(index,patches.size()))return;
  for(int i=0;i<Count;i++)if(i!=Mix||!lock)set(i,patch[index][i]);
 }
 Engine engine; std::atomic<float> level{0};
 std::atomic<float>* refs[Count];float params[Count]{};
 Processor():AudioProcessor(BusesProperties().withInput("Input",AudioChannelSet::stereo(),true).withOutput("Output",AudioChannelSet::stereo(),true)){
 for(int i=0;i<Count;i++)refs[i]=state.getRawParameterValue(spec[i].name);}
 void read(){for(int i=0;i<Count;i++)params[i]=refs[i]->load();}
 const String getName()const override{return "dvd.space";}
 bool isBusesLayoutSupported(const BusesLayout& b)const override{return b.getMainInputChannelSet()==AudioChannelSet::stereo()&&b.getMainOutputChannelSet()==AudioChannelSet::stereo();}
 void prepareToPlay(double rate,int)override{read();engine.init(float(rate),params);}
 void releaseResources()override{}
 void processBlock(AudioBuffer<float>& b,MidiBuffer&)override{
 ScopedNoDenormals nd;read();auto l=b.getWritePointer(0),r=b.getWritePointer(1);
 for(int i=0;i<b.getNumSamples();i++)engine.step(l[i],r[i],params);if(b.getNumSamples())level.store(b.getMagnitude(0,b.getNumSamples()));}
 bool acceptsMidi()const override{return false;}bool producesMidi()const override{return false;}bool isMidiEffect()const override{return false;}
 double getTailLengthSeconds()const override{return 20;}
 int getNumPrograms()override{return 1;}int getCurrentProgram()override{return 0;}
 void setCurrentProgram(int)override{}const String getProgramName(int)override{return "Current";}void changeProgramName(int,const String&)override{}
 bool hasEditor()const override{return true;}AudioProcessorEditor* createEditor()override;
 void getStateInformation(MemoryBlock& b)override{auto xml=state.copyState().createXml();copyXmlToBinary(*xml,b);}
 void setStateInformation(const void* d,int n)override{if(auto xml=getXmlFromBinary(d,n))if(xml->hasTagName("Space"))state.replaceState(ValueTree::fromXml(*xml));}
 void set(int i,float v){auto q=state.getParameter(spec[i].name);q->beginChangeGesture();q->setValueNotifyingHost(q->convertTo0to1(v));q->endChangeGesture();}
};
#include "Panel.h"
AudioProcessorEditor* Processor::createEditor(){return new Panel(*this);}
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new dvd::Processor;}

