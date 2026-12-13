#include <juce_audio_utils/juce_audio_utils.h>
#include "Space.h"
using namespace juce;
namespace dvd {
struct Spec {const char* name; float min,max,step;const char* unit;};
constexpr Spec spec[Count]={{"Engine",0,2,1,""},{"Time",.4f,10,.01f," s"},{"Predelay",0,200,.5f," ms"},{"Size",.55f,1.6f,.01f,"x"},{"Diffusion",.2f,.95f,.01f,""},{"Spin",.08f,2.5f,.01f," Hz"},{"Wander",0,2,.01f," ms"},{"Damping",1800,16000,50," Hz"},{"Bass RT",.4f,1.4f,.01f,"x"},{"Low cut",20,750,5," Hz"},{"Age",0,1,.01f,""},{"Width",0,1.6f,.01f,"x"},{"Mix",0,1,.01f,""}};
const StringArray names{"Silver","Velvet","Orbit"}, patches{"Late Session","Big Drums (Light)","Orbital Bloom","Brushed Steel","Dub Return","Soft Focus"};
constexpr float patch[][Count]={
 {1,2.6f,23,1,.78f,.51f,.56f,6100,.85f,155,.32f,1,.3f},
 {0,1.65f,18,1,.72f,.41f,.22f,7500,.8f,390,0,1,1},
 {2,5.8f,37,1.32f,.85f,.37f,1.35f,4800,1.08f,115,.16f,1.25f,.37f},
 {0,.88f,7,.76f,.87f,.62f,.16f,8900,.62f,245,.29f,.92f,.26f},
 {1,4.7f,113,1.15f,.64f,.74f,1.4f,3900,.81f,280,.85f,.78f,.42f},
 {2,3.8f,12,.89f,.82f,.24f,.75f,6900,.72f,190,.39f,1.18f,.32f}};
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

