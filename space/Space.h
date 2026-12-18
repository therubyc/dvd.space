#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdint>
namespace dvd {
struct Line {
 std::vector<float> b;
 int i=0;
 void init(int n){b.assign(n,0);i=0;}
 void push(float v){b[i]=v;if(++i==(int)b.size())i=0;}
 float tap(float d) const{
  int k=int(d),j=i-k;if(j<0)j+=int(b.size());
  return b[j]+(d-k)*(b[j?j-1:int(b.size())-1]-b[j]);
 }
 float ap(float x,float ms,float g){float y=tap(ms)-g*x;push(x+g*y);return y;}
};
struct Drift {
 float y=0,dest=0,vel=0;uint32_t seed=1;int left=0;
 float next(float spin,float sr){
  if(--left<=0){
   seed=1664525u*seed+1013904223u;
   left=int((.45f+.55f*(seed&65535)/65535.f)*sr/spin);
   dest=float(seed>>16)/32768.f-1;
   vel=(dest-y)/left;
  }
  return y+=vel;
 }
};
struct Tone {
 float lo=0,hi=0,g=0,gb=0;
 void set(float ms,float time,float bass){
  g=std::exp(-.006907755f*ms/time);gb=std::exp(-.006907755f*ms/(time*bass));
 }
 float apply(float v,float h,float k){
  hi+=h*(v-hi);lo+=k*(hi-lo);return hi*g+lo*(gb-g);
 }
};
enum {Mode,Time,Pre,Size,Diff,Spin,Wander,Cut,Bass,HP,Age,Width,Mix,Mod,Wave,Duck,Memory,Early,Spacing,Feedback,Bloom,Freeze,Spring,Tension,Drip,Damper,Coupling,Drive,Count};
#include "Tank.h"
// Capture the wet output, then overlap two half-buffer offsets with complementary
// windows. No gain recirculates and no buffer is copied on the audio thread.
struct Hold {
 std::vector<float> audio[2],window;
 int pos=0,half=0,head=0,filled=0;
 float fade=0,increment=0;
 void init(float rate){
  half=int(.28f*rate);increment=1.f/(rate*.025f);
  for(auto& ch:audio)ch.assign(2*half,0.f);
  window.resize(2*half);
  for(int j=0;j<2*half;j++)window[j]=.5f-.5f*std::cos(3.14159265f*j/half);
  pos=head=filled=0;fade=0;
 }
 void step(float& l,float& r,bool latch){
  if(latch&&filled>=2*half)fade=std::min(1.f,fade+increment);
  else fade=std::max(0.f,fade-increment);
  if(fade==0){
   audio[0][pos]=l;audio[1][pos]=r;
   pos=(pos+1)%(2*half);filled=std::min(filled+1,2*half);head=0;return;
  }
  int x=(pos+head)%(2*half),y=(x+half)%(2*half);
  float a=window[head];
  auto mix=[&](float v,int ch){
   return v*(1-fade)+fade*(audio[ch][x]*a+audio[ch][y]*(1-a));
  };
  l=mix(l,0);r=mix(r,1);head=(head+1)%(2*half);
 }
};
struct Engine {
 Hold hold;
 Tank tank;
 Line onset[2],memory[8];
 Tone mt[8];
 float offsets[2][12]{},dark[30]{},colourCoeff=0,memCoeff=0;
 static constexpr float spans[8]={17.3f,23.1f,32.7f,44.1f,51.7f,63.3f,77.9f,93.1f};
 float sr=48000,u=48,p[Count]{},w[3]{},smooth=0,base=0,h=0,low=0,col=0;
 float hp[2]{},colour[2]{};
 Line pre[2],ap[8],plate[8],ring[12],fd[16];
 Drift drift[30];Tone tone[22];
 unsigned tick=0;
 double phase=0;
 float sn[22]{},cs[22]{},env=0,attack=0,release=0;
 static constexpr float times[16]={29,31.7f,34.9f,37.3f,40.9f,43.7f,47.1f,50.9f,54.1f,57.7f,61.3f,64.7f,68.3f,71.9f,76.1f,81.7f};
 float coeff(float hz){return 1-std::exp(-6.2831853f*hz/sr);}
 void init(float rate,const float* a){
  sr=rate;u=sr*.001f;smooth=coeff(6);base=coeff(360);tick=0;phase=0;env=0;attack=coeff(40);release=coeff(.72f);
  for(int i=0;i<22;i++){sn[i]=std::sin(2.4f*i);cs[i]=std::cos(2.4f*i);}
  std::copy_n(a,Count,p);for(int i=0;i<3;i++)w[i]=int(a[0])==i?1.f:0.f;
  tank.init(sr);hold.init(sr);
  for(int i=0;i<2;i++)for(int k=1;k<=12;k++)offsets[i][k-1]=(k+.16f*std::sin(float(k*7+i)))/12.2f;
  for(auto& z:onset)z.init(int(500*u)+4);
  for(auto& z:memory)z.init(int(165*u)+4);
  for(auto& t:mt)t={};
  std::fill_n(dark,30,0.f);
  for(auto& z:pre)z.init(int(205*u)+4);
  for(auto& z:ap)z.init(int(16*u)+4);
  for(auto& z:plate)z.init(int(245*u)+4);
  for(auto& z:ring)z.init(int(54*u)+4);
  for(auto& z:fd)z.init(int(140*u)+4);
  for(int i=0;i<30;i++){drift[i]={};drift[i].seed=372731u*(i+5);}
  for(auto& t:tone)t={};
  hp[0]=hp[1]=colour[0]=colour[1]=0;
 }
 void update(){
  tank.tune(p);
  float s=p[Size],t=p[Time],b=p[Bass];
  colourCoeff=coeff(12500-10800*p[Feedback]);
  memCoeff=coeff(std::min(7600.f,p[Cut])*(1-.55f*p[Age]));
  for(int i=0;i<8;i++)mt[i].set(spans[i]*s,t*1.12f,b);
  h=coeff(p[Cut]);low=coeff(p[HP]);col=coeff(20000-16200*p[Age]);
  constexpr float lengths[]={357.65f,367.73f,42.9f,48.9f,75.9f,46.7f};
  for(int i=0;i<6;i++)tone[i].set(lengths[i]*s,t*(i<2?1.16f:1.08f),b);
  for(int i=0;i<16;i++)tone[i+6].set(times[i]*s,t*1.22f,b);
 }
 void step(float& l,float& r,const float* a){
  for(int i=1;i<Count;i++)p[i]+=smooth*(a[i]-p[i]);
  for(int i=0;i<3;i++)w[i]+=smooth*((int(a[0])==i?1.f:0.f)-w[i]);
  if((tick++&63)==0)update(); // coefficient cadence
  float d=p[Diff],s=p[Size]*u,x=l,y=r;
  float early[2]{};
  float tankIn[2]{};
  auto input=[&](float v,int i){
   pre[i].push(v);v=pre[i].tap(1+p[Pre]*u);
   auto& source=onset[i];source.push(v);
   if(p[Early]>.00001f){
    constexpr float er[][6]={{.11f,.23f,.39f,.55f,.81f,.96f},{.14f,.29f,.35f,.63f,.73f,1.f}};
    constexpr float gain[]={.43f,-.31f,.23f,.2f,-.16f,.12f};
    for(int k=0;k<6;k++)early[i]+=gain[k]*source.tap(1+u*p[Spacing]*er[i][k]);
   }
   if(p[Bloom]>.00001f){
    // Increasing tap weights build density toward the end of the swell.
    float swell=0;
    for(int k=1;k<=12;k++)swell+=float(k)*source.tap(1+u*p[Bloom]*offsets[i][k-1]);
    v+=std::min(1.f,p[Bloom]/75.f)*(swell*.03922f-v);
   }
   tankIn[i]=v;
   constexpr float dt[]={4.77f,3.59f,12.73f,9.31f,5.23f,3.17f,11.93f,8.63f};
   for(int j=4*i;j<4*i+4;j++)v=ap[j].ap(v,std::round(dt[j]*u),d*(j%4<2?.92f:.76f));
   return v;
  };
  x=input(x,0);y=input(y,1);
  // Crossfade depth and shape so automation cannot jump the delay read heads.
  const float depth=p[Mod]<.00001f?0.f:p[Wander]*p[Mod]*u;
  phase+=6.283185307179586*p[Spin]/sr;
  if(phase>=6.283185307179586)phase-=6.283185307179586;
  const float sine=float(std::sin(phase)),cosine=float(std::cos(phase));
  auto mod=[&](int i){
   if(depth==0)return 0.f;
   float random=drift[i].next(p[Spin],sr);
   float periodic=sine*cs[i]+cosine*sn[i];
   return (random+p[Wave]*(periodic-random))*depth;
  };
  float peak=std::max(std::abs(l),std::abs(r));
  env+=(peak-env)*(peak>env?attack:release);
  float duckGain=1.f/(1.f+10.f*p[Duck]*env);
  auto stain=[&](int i,float sample){
   float amount=p[Feedback];
   dark[i]+=colourCoeff*(sample-dark[i]);
   if(amount<.00001f)return sample;
   float t=(2+12*amount)*dark[i];
   float soft=dark[i]/std::sqrt(1+t*t);
   return sample+amount*(soft-sample);
  };
  auto filter=[&](int i,float v){return stain(i,tone[i].apply(v,h,base));};
  // Cross-fed figure eight, signed output taps
  auto z=plate;
  float aa=z[2].tap(124.99f*s),bb=z[3].tap(106.28f*s);
  float q=z[0].tap(149.6f*s),v=z[1].tap(141.7f*s);
  z[0].push(z[4].ap(x+bb,22.58f*s+mod(0),-.68f*d));
  z[1].push(z[5].ap(y+aa,30.51f*s+mod(1),-.68f*d));
  z[2].push(z[6].ap(filter(0,q),60.48f*s,.61f*d));
  z[3].push(z[7].ap(filter(1,v),89.24f*s,.61f*d));
  float L=.44f*w[0]*(z[0].tap(122.725f*s)+.6f*z[0].tap(4.6f*s)+z[1].tap(40.66f*s)-z[2].tap(54.16f*s)+bb);
  float R=.44f*w[0]*(z[1].tap(102.74f*s)+.6f*z[1].tap(7.95f*s)+z[0].tap(41.27f*s)-z[3].tap(47.53f*s)+aa);
  // Four coupled allpass pairs
  constexpr float t1[]={13.9f,22.7f,31.1f,19.7f},t2[]={7.3f,11.9f,17.1f,8.9f},t3[]={21.7f,14.3f,27.7f,18.1f};
  float e[4];
  for(int i=0;i<4;i++)e[i]=ring[i].tap(s*t1[i]);
  for(int i=0;i<4;i++){
   float in=e[(i+3)%4]+(i==0?x:i==2?-y:0);
   ring[i].push(filter(i+2,ring[8+i].ap(ring[4+i].ap(in,t2[i]*s+mod(i+2),d*.73f),t3[i]*s,-d*.79f)));
  }
  L+=.645f*w[1]*(e[0]-.65f*e[2]+.33f*e[1]);R+=.645f*w[1]*(-.87f*e[2]+.67f*e[1]-.4f*e[3]);
  // Orthogonal Householder matrix
  float sum=0,F[16],fl=0,fr=0;
  for(int i=0;i<16;i++){
   float f=F[i]=filter(i+6,fd[i].tap(times[i]*s+mod(i+6)));
   sum+=f;fl+=i&2?f:-f;fr+=i&4?f:-f;
  }
  for(int i=0;i<16;i++)fd[i].push(F[i]-sum*.125f+(i&8?.25f:-.25f)*(i&1?x:y));
  L+=w[2]*fl*.53f;R+=w[2]*fr*.53f;
  // Memory uses eight coarse delay taps, a separate Hadamard matrix and
  // a bandwidth-limited, truncated feedback path. Truncate toward silence.
  float m[8],ml=0,mr=0;
  for(int i=0;i<8;i++){
   float delay=spans[i]*s+depth*((1-p[Wave])*drift[22+i].next(p[Spin],sr)+p[Wave]*(sine*cs[i]+cosine*sn[i]));
   float tap=memory[i].tap(std::round(delay));
   float sample=stain(22+i,mt[i].apply(tap,memCoeff,base));
   float scale=65536.f/(1+31*p[Age]);
   m[i]=std::trunc(sample*scale)/scale;
   ml+=(i&1?tap:-tap);mr+=(i&2?tap:-tap);
  }
  for(int k=1;k<8;k*=2)for(int j=0;j<8;j+=2*k)for(int i=j;i<j+k;i++){
   float first=m[i];m[i]+=m[i+k];m[i+k]=first-m[i+k];
  }
  for(int i=0;i<8;i++)memory[i].push(.35355339f*m[i]+(i&4?.35f:-.35f)*(i&1?x:y));
  L+=p[Memory]*(.48f*ml-L)+p[Early]*early[0];
  R+=p[Memory]*(.48f*mr-R)+p[Early]*early[1];
  if(a[Spring]>.5f)tank.remaining=int(20*sr);
  if(tank.remaining>0){
   --tank.remaining;
   float sl,srOut;
   float wobble=depth*((1-p[Wave])*drift[0].y+p[Wave]*sine);
   tank.process(a[Spring]>.5f?.5f*((tankIn[0]+tankIn[1])*(1-p[Diff])+(x+y)*p[Diff]):0.f,
                wobble,p,sl,srOut);
   if(p[Spring]>.00001f){
   L+=p[Spring]*(sl+p[Early]*early[0]-L);
   R+=p[Spring]*(srOut+p[Early]*early[1]-R);
   }
  }
  float side=(L-R)*.5f*p[Width],mid=(L+R)*.5f;
  auto finish=[&](float in,float wet,int i){
   hp[i]+=low*(wet-hp[i]);wet-=hp[i];float age=p[Age];
   colour[i]+=col*(wet-colour[i]);
   float drive=1+3*age;
   float sat=std::tanh(drive*colour[i])/drive;
   sat=std::round(sat*8192.f)/8192.f;
   wet+=age*(sat-wet);
   return duckGain*wet;
  };
  float left=finish(l,mid+side,0),right=finish(r,mid-side,1);
  hold.step(left,right,a[Freeze]>.5f);
  l+=p[Mix]*(left-l);r+=p[Mix]*(right-r);
 }
};
}

