#include <juce_audio_utils/juce_audio_utils.h>
#include "Space.h"
using namespace juce;
namespace dvd {
struct Spec {const char* name; float min,max,step;const char* unit;};
constexpr Spec spec[Count]={{"Engine",0,2,1,""},{"Time",.4f,10,.01f," s"},{"Predelay",0,200,.5f," ms"},{"Size",.55f,1.6f,.01f,"x"},{"Diffusion",.2f,.95f,.01f,""},{"Spin",.08f,2.5f,.01f," Hz"},{"Wander",0,2,.01f," ms"},{"Damping",1800,16000,50," Hz"},{"Bass RT",.4f,1.4f,.01f,"x"},{"Low cut",20,750,5," Hz"},{"Age",0,1,.01f,""},{"Width",0,1.6f,.01f,"x"},{"Mix",0,1,.01f,""},{"Modulation",0,1,1,""},{"Wave",0,1,1,""},{"Duck",0,1,.01f,""},{"Memory",0,1,1,""},{"Early",0,1,.01f,""},{"Spacing",10,160,1," ms"},{"Feedback colour",0,1,.01f,""},{"Bloom",0,480,1," ms"},{"Freeze",0,1,1,""},{"Spring",0,1,1,""},{"Tension",0,1,.01f,""},{"Drip",0,1,.01f,""},{"Damper",0,1,.01f,""},{"Coupling",0,1,.01f,""},{"Drive",0,1,.01f,""}};
const StringArray names{"Silver","Velvet","Orbit"}, patches{"Late Session","Big Drums (Light)","Orbital Bloom","Brushed Steel","Dub Return","Soft Focus",
 "Dry Booth","Rim Click","Chrome Snare","Break Room","Short Courtyard","Smoked Keys","Midnight Rhodes","Tape Lobby","Still Glass","Submarine Send","Skank Chamber","Warehouse Return","Slow Tide","Ice Shelf","Dust Cathedral","Static Sky","Bent Foil","Liquid Grid",
 "Dust Boot","Tiled Stair","Tin Relay","Wire Brush","Velour Kit","Glass Break","Concrete Slap","Garage Tiles","Night Bus","Felt Piano","Cloud Organ","Soft Mallets","Spoken Instructions","AM Receiver","Breath Print","Window Rain","Tape Well","Black Canal","Signal Return","Rust Chamber","Blue Buoy","Short Throw","Slow Regrowth","Last Transmission","Spore Cloud","Solar Ice","Still Water","Long Exposure","Velvet Fog","Bloom Choir","Lost Sector","Broken Clock","Bit Garden","Ghost Printer","Oxide Trail","Blue Screen","Bent Antenna","Error Bloom","Dead Pixel","After Image","S01 Short","S02 Surf","S03 Studio","S04 Kingston","S05 Abandoned"};
constexpr float patch[][Count]={
 {1,2.6f,23,1,.78f,.51f,.56f,6100,.85f,155,.32f,1,.3f,1,0,0,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,1.65f,18,1,.72f,.41f,.22f,7500,.8f,390,0,1,1,1,0,0,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,5.8f,37,1.32f,.85f,.37f,1.35f,4800,1.08f,115,.16f,1.25f,.37f,1,0,0,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,.88f,7,.76f,.87f,.62f,.16f,8900,.62f,245,.29f,.92f,.26f,1,0,0,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,4.7f,113,1.15f,.64f,.74f,1.4f,3900,.81f,280,.85f,.78f,.42f,1,0,0,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,3.8f,12,.89f,.82f,.24f,.75f,6900,.72f,190,.39f,1.18f,.32f,1,0,0,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,0.42f,3,0.6f,0.62f,0.32f,0,8400,0.6f,170,0.1f,0.76f,0.14f,0,0,0,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,0.56f,12,0.72f,0.44f,0.28f,0.13f,9600,0.56f,465,0.24f,0.93f,0.21f,1,0,0.1f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,1.3f,36,0.94f,0.87f,0.58f,0.29f,9800,0.74f,320,0.1f,1.18f,0.34f,1,1,0.22f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,0.82f,8,0.78f,0.79f,0.42f,0.18f,5100,0.72f,290,0.48f,1.1f,0.24f,1,0,0.3f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,0.68f,51,0.7f,0.53f,0.26f,0.21f,4800,0.62f,365,0.37f,1.32f,0.29f,0,0,0.12f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,2.1f,29,1.06f,0.82f,0.22f,0.35f,4250,0.92f,135,0.54f,1.08f,0.32f,1,0,0.18f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,3.3f,42,1.13f,0.91f,0.18f,0.38f,5650,0.88f,170,0.33f,1.23f,0.38f,1,1,0.22f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,1.76f,16,0.91f,0.73f,0.38f,0.84f,3500,1.02f,210,0.79f,0.91f,0.32f,1,0,0.11f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,4.35f,21,1.23f,0.88f,0.2f,0.3f,12700,0.71f,240,0.04f,1.34f,0.34f,0,0,0.18f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,5.4f,124,1.34f,0.75f,0.19f,1.12f,2700,1.18f,190,0.73f,1.12f,1,1,1,0.48f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,2.45f,88,0.8f,0.54f,0.39f,0.73f,4600,0.86f,325,0.66f,1.28f,1,1,0,0.37f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,4.2f,66,1.3f,0.81f,0.21f,0.53f,6800,0.84f,285,0.38f,1.47f,1,1,1,0.6f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,7.9f,57,1.44f,0.92f,0.1f,1.42f,5700,1.1f,125,0.21f,1.39f,0.51f,1,1,0.16f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,8.4f,81,1.51f,0.94f,0.14f,0.56f,11800,0.63f,305,0.04f,1.52f,0.47f,1,1,0.25f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,6.7f,64,1.46f,0.86f,0.27f,0.87f,3800,1.16f,175,0.8f,1.33f,0.48f,1,0,0.28f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,9.5f,35,1.54f,0.9f,0.13f,0.8f,7200,0.97f,230,0.12f,1.5f,0.52f,0,0,0.12f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,1.85f,45,0.8f,0.65f,1.32f,1.55f,8100,0.61f,345,0.45f,1.22f,0.33f,1,1,0.31f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,3.73f,19,1.17f,0.71f,0.83f,1.8f,4900,0.96f,235,0.41f,1.48f,0.41f,1,0,0.34f,0,0,55,0,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,0.62f,5,0.68f,0.66f,0.3f,0,8200,0.58f,310,0.65f,0.84f,0.24f,0,0,0.13f,1,0.45f,24,0.34f,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,0.91f,12,0.74f,0.77f,0.2f,0.32f,5800,0.73f,220,0.22f,1.18f,0.23f,1,1,0.13f,0,0.62f,57,0.18f,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,1.27f,23,0.83f,0.84f,0.46f,0.73f,9600,0.64f,480,0.21f,1.34f,0.3f,1,0,0.13f,1,0.48f,86,0.08f,12,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,0.57f,14,0.67f,0.91f,0.12f,0.14f,11600,0.5f,370,0.08f,0.98f,0.18f,1,1,0.13f,0,0.24f,34,0.12f,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,1.05f,28,0.89f,0.73f,0.21f,0.3f,4800,0.83f,210,0.48f,0.91f,0.26f,1,0,0.13f,0,0.31f,41,0.49f,17,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,1.44f,34,0.92f,0.66f,0.46f,0.21f,13750,0.57f,330,0.06f,1.51f,0.31f,1,1,0.13f,0,0.21f,61,0.07f,35,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,0.78f,72,0.71f,0.77f,0.3f,0,4100,0.73f,180,0.57f,1.02f,0.24f,0,0,0.13f,1,0.82f,103,0.45f,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,1.19f,19,0.91f,0.84f,0.32f,0.37f,7350,0.61f,290,0.26f,1.16f,0.27f,1,1,0.13f,0,0.55f,39,0.22f,26,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,2.64f,26,1.1f,0.91f,0.32f,0.51f,4300,0.81f,160,0.59f,1.13f,0.36f,1,0,0.13f,1,0.26f,72,0.32f,62,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,1.75f,16,0.97f,0.73f,0.14f,0.19f,5550,0.78f,135,0.22f,1.06f,0.24f,1,1,0.13f,0,0.46f,45,0.31f,18,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,4.9f,56,1.21f,0.66f,0.17f,0.66f,6800,0.97f,200,0.18f,1.4f,0.42f,1,0,0.13f,0,0.13f,104,0.19f,206,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,2.12f,33,0.88f,0.77f,0.28f,0.21f,8700,0.76f,285,0.15f,1.2f,0.28f,1,1,0.13f,0,0.28f,56,0.14f,58,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,1.85f,69,0.94f,0.84f,0.12f,0.11f,5000,0.64f,225,0.16f,1.11f,0.21f,1,0,0.68f,0,0.22f,48,0.19f,33,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,2.46f,51,0.79f,0.91f,0.41f,0.67f,2450,0.52f,490,0.91f,0.74f,0.34f,1,1,0.13f,1,0.18f,63,0.73f,75,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,3.9f,88,1.18f,0.73f,0.13f,0.43f,9800,0.72f,315,0.21f,1.46f,0.36f,1,0,0.13f,0,0.11f,65,0.12f,161,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,3.15f,44,1.07f,0.66f,0.37f,0.31f,7200,0.86f,180,0.29f,1.23f,0.31f,1,1,0.13f,0,0.37f,81,0.28f,112,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,4.9f,123,1.14f,0.77f,0.23f,1.04f,3500,1.05f,210,0.78f,1.26f,1,1,0,0.4f,1,0.48f,136,0.42f,34,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,6.6f,169,1.41f,0.84f,0.15f,0.81f,2600,1.23f,165,0.55f,1.31f,1,1,1,0.4f,0,0.21f,92,0.44f,144,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,2.28f,96,0.93f,0.91f,0.44f,0.67f,6350,0.69f,425,0.34f,1.22f,1,1,0,0.4f,0,0.72f,114,0.3f,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,3.46f,147,0.87f,0.73f,0.34f,0.46f,4500,0.91f,270,0.69f,0.99f,1,1,1,0.4f,1,0.56f,149,0.67f,43,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,5.37f,189,1.39f,0.66f,0.19f,1.31f,4800,1.13f,190,0.14f,1.46f,1,1,0,0.4f,0,0.45f,158,0.18f,174,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,1.5f,162,0.81f,0.77f,0.3f,0,5200,0.75f,250,0.35f,1.15f,1,0,1,0.4f,0,0.91f,85,0.45f,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,7.8f,75,1.51f,0.84f,0.1f,0.63f,4200,0.94f,185,0.42f,1.46f,0.56f,1,0,0.13f,1,0.11f,111,0.18f,351,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,9.1f,97,1.47f,0.91f,0.14f,1.11f,3400,0.84f,280,0.81f,1.37f,0.6f,1,1,0.13f,1,0.08f,144,0.13f,273,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,8.6f,17,1.6f,0.73f,0.09f,1.45f,8500,1.12f,90,0.19f,1.56f,0.64f,1,0,0.13f,0,0.06f,120,0.1f,438,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,7.45f,57,1.49f,0.66f,0.18f,0.83f,14300,0.67f,215,0.04f,1.49f,0.54f,1,1,0.13f,0,0.15f,87,0.07f,298,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,8.2f,20,1.38f,0.77f,0.3f,0,6300,0.85f,150,0.13f,1.28f,0.47f,0,0,0.13f,0,0.1f,94,0.08f,326,0,0,.5f,.64f,.35f,.34f,.3f},
 {2,10,105,1.57f,0.84f,0.12f,1.21f,4900,1.19f,195,0.17f,1.59f,0.69f,1,1,0.13f,0,0.05f,125,0.09f,474,0,0,.5f,.64f,.35f,.34f,.3f},
 {1,6.7f,24,1.27f,0.91f,0.24f,0.64f,3800,0.97f,175,0.53f,1.39f,0.46f,1,0,0.13f,0,0.07f,73,0.21f,249,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,5.65f,8,1.22f,0.73f,0.31f,0.86f,9400,0.79f,245,0.19f,1.43f,0.51f,1,1,0.13f,0,0.1f,105,0.12f,383,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,2.8f,27,0.61f,0.66f,1.55f,1.72f,7400,0.81f,365,0.95f,1.17f,0.42f,1,0,0.13f,1,0.31f,57,0.46f,73,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,1.68f,18,0.75f,0.77f,2.18f,1.27f,6550,0.66f,330,0.77f,1.21f,0.38f,1,1,0.13f,1,0.49f,88,0.56f,17,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,5.24f,60,1.23f,0.84f,0.77f,0.89f,7800,0.85f,245,0.66f,1.49f,0.53f,1,0,0.13f,1,0.28f,103,0.28f,194,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,3.81f,144,0.99f,0.91f,0.52f,0.54f,2800,0.78f,375,0.99f,0.82f,0.45f,1,1,0.13f,1,0.56f,117,0.61f,64,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,4.56f,84,1.24f,0.73f,0.25f,1.24f,3650,1.05f,195,0.7f,1.29f,0.49f,1,0,0.13f,1,0.16f,80,0.55f,237,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,6.35f,0,1.38f,0.66f,0.3f,0,8200,0.6f,490,0.44f,1.51f,0.58f,0,1,0.13f,1,0.14f,62,0.07f,305,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,2.33f,31,0.72f,0.77f,1.17f,1.95f,5250,0.88f,280,0.57f,1.44f,0.31f,1,0,0.13f,1,0.37f,67,0.39f,42,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,4.5f,45,1.04f,0.84f,0.87f,1.32f,6100,0.77f,405,0.79f,1.32f,0.52f,1,1,0.13f,1,0.12f,94,0.34f,454,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,0.45f,0,0.58f,0.91f,0.3f,0,2900,0.5f,640,1,0.51f,0.28f,0,0,0.13f,1,0.82f,34,0.85f,0,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,7.2f,115,1.57f,0.73f,0.13f,0.99f,6400,0.97f,235,0.28f,1.55f,0.62f,1,1,0.13f,1,0.18f,138,0.22f,412,0,0,.5f,.64f,.35f,.34f,.3f},
 {0,1.12f,0,0.64f,0.28f,0.19f,0.21f,6500,0.94f,170,0.13f,0.96f,0.24f,0,0,0,0,0,55,0,0,0,1,0.76f,0.53f,0.52f,0.22f,0.21f},
 {0,3.31f,0,1.05f,0.2f,0.19f,0.21f,8600,0.94f,200,0.08f,0.96f,0.42f,0,0,0,0,0,55,0,0,0,1,0.63f,0.94f,0.18f,0.13f,0.43f},
 {0,2.52f,0,1.16f,0.5f,0.19f,0.21f,7300,0.94f,135,0.14f,0.96f,0.3f,0,0,0,0,0,55,0,0,0,1,0.5f,0.56f,0.34f,0.57f,0.21f},
 {0,4.38f,0,1.34f,0.31f,0.19f,0.21f,4750,0.94f,230,0.38f,0.96f,0.54f,0,0,0,0,0,55,0,0,0,1,0.27f,0.87f,0.49f,0.39f,0.69f},
 {0,8.77f,0,1.57f,0.36f,0.19f,0.47f,5900,0.94f,115,0.59f,0.96f,0.65f,1,0,0,0,0,55,0,0,0,1,0.14f,0.91f,0.26f,0.81f,0.45f}};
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
  for(int i=0;i<Count;i++)if(i!=Freeze&&(i!=Mix||!lock))set(i,patch[index][i]);
 }
 std::atomic<int> strike{0};
 std::atomic<float> motion{0};
 Engine engine; std::atomic<float> level{0};
 std::atomic<float>* refs[Count];float params[Count]{};
 Processor():AudioProcessor(BusesProperties().withInput("Input",AudioChannelSet::stereo(),true).withOutput("Output",AudioChannelSet::stereo(),true)){
 for(int i=0;i<Count;i++)refs[i]=state.getRawParameterValue(spec[i].name);}
 void read(){for(int i=0;i<Count;i++)params[i]=refs[i]->load();}
 const String getName()const override{return "dvd.space";}
 bool isBusesLayoutSupported(const BusesLayout& b)const override{return b.getMainInputChannelSet()==AudioChannelSet::stereo()&&b.getMainOutputChannelSet()==AudioChannelSet::stereo();}
 void prepareToPlay(double rate,int)override{read();engine.init(float(rate),params);}
 void releaseResources()override{}
 void processBlock(AudioBuffer<float>& b,MidiBuffer& midi)override{
 ScopedNoDenormals nd;read();auto l=b.getWritePointer(0),r=b.getWritePointer(1);
 int cursor=0;
 auto run=[&](int end){while(cursor<end){engine.step(l[cursor],r[cursor],params);++cursor;}};
 int hit=strike.exchange(0);
 if(params[Spring]>.5f){
  if(hit>0)engine.tank.strike(hit/1000,(hit%1000)*.001f);
  for(auto ev:midi){
   if(ev.numBytes!=3||(ev.data[0]&0xf0)!=0x90||!ev.data[2])continue;
   int note=ev.data[1]-36;if(note<0||note>3)continue;
   run(jlimit(0,b.getNumSamples(),ev.samplePosition));
   engine.tank.strike(note,ev.data[2]/127.f);
  }
 }
 midi.clear();run(b.getNumSamples());motion.store(engine.tank.motion);
 if(b.getNumSamples())level.store(b.getMagnitude(0,b.getNumSamples()));}
 bool acceptsMidi()const override{return true;}bool producesMidi()const override{return false;}bool isMidiEffect()const override{return false;}
 double getTailLengthSeconds()const override{return refs[Freeze]->load()>.5f?3600.:20.;}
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

