#pragma once
// Included inside dvd. Three coupled, dispersive waveguides, two propagation
// bands per spring. Delay and damping encode effective geometry, not SI units.
struct Tank {
 struct Path {
  Line delay;
  std::vector<float> state;
  int stride=1,stages=1,head=0;
  float lp=0,dc=0,gain=0,loss=0,air=0;
  void init(float rate,float transition,int count){
   stride=std::max(1,int(rate/(2*transition)+.5f));
   stages=count;head=0;lp=dc=0;
   state.assign(stride*count,0);delay.init(int(.245f*rate)+8);
  }
  float read(float samples,float k){
   float v=delay.tap(samples);
   // Stretched allpass sections. Low frequencies lead the chirp.
   for(int i=head;i<stages*stride;i+=stride){
    float out=state[i]+k*v;state[i]=v-k*out;v=out;
   }
   if(++head==stride)head=0;
   dc+=air*(v-dc);lp+=loss*(v-dc-lp);
   return lp;
  }
 };
 Path slow[3],fast[3];
 float rate=48000,ms=48,duration[3]{};
 float kick[3]{},impactDecay=0,low=0,driver=0,band=0,hp=0,disp=0,heat=0;
 float motion=0;
 int remaining=0;
 uint32_t rng=12345;
 void init(float sr){
  remaining=0;rate=sr;ms=sr*.001f;low=driver=motion=0;rng=12345;
  for(int j=0;j<3;j++){
   slow[j].init(sr,4050+340*j,52+j*7);
   fast[j].init(sr,8900+560*j,12+j*3);
   kick[j]=0;
  }
  impactDecay=std::exp(-1.f/(.016f*sr));
 }
 void strike(int which,float velocity){
  for(int j=0;j<3;j++)if(which==3||which==j)
   kick[j]=std::max(kick[j],velocity*(which==3?.6f:1.f));
 }
 float pole(float hz)const{return 1-std::exp(-6.2831853f*hz/rate);}
 void tune(const float* p){
  const float travel=p[Size]/std::sqrt(.58f+.84f*p[Tension]);
  disp=.24f+.51f*p[Drip];heat=1+7*p[Drive];
  hp=pole(85+100*p[Drive]);band=pole(std::min(8500.f,p[Cut]));
  for(int j=0;j<3;j++){
   duration[j]=(49.2f+j*6.4f)*travel;
   for(int hi=0;hi<2;hi++){
    auto& q=hi?fast[j]:slow[j];
    float decay=p[Time]*(hi?.49f:.82f+.18f*p[Bass])*(1.f-.46f*p[Damper]);
    float traversal=duration[j]*(hi?.41f:1.f)+q.stages*q.stride*(1-disp)/(1+disp)/ms;
    q.gain=std::min(.989f,std::exp(-.006907755f*traversal/decay));
    q.loss=pole(std::min(p[Cut],(hi?11400.f:5500.f)*(1-.68f*p[Damper])));
    q.air=pole(hi?2050.f:43.f);
   }
  }
 }
 static float saturate(float x){return x/std::sqrt(1+x*x);}
 void process(float input,float wobble,const float* p,float& l,float& r){
  low+=hp*(input-low);
  driver+=band*(saturate((input-low)*heat)-driver);
  float excitation=driver/std::sqrt(heat);
  float a[3],b[3],sum=0;
  for(int j=0;j<3;j++){
   float delay=duration[j]*ms+wobble*(j==1?-.61f:.43f);
   float k=disp-.024f*j;
   a[j]=slow[j].read(delay,k);
   b[j]=fast[j].read(.41f*delay,-k*.68f);
   sum+=a[j];
  }
  float L=0,R=0;
  for(int j=0;j<3;j++){
   rng=1664525u*rng+1013904223u;
   float hit=(float(rng>>16)/32768.f-1)*kick[j];kick[j]*=impactDecay;
   // Convex coupling keeps the return matrix non-expanding.
   float coupled=a[j]+.40f*p[Coupling]*(sum/3-a[j]);
   float fb=slow[j].gain*coupled;
   float c=p[Feedback];
   float coloured=fb+c*(saturate(6*fb)/6-fb);
   float send=excitation+hit;
   slow[j].delay.push(.62f*send-coloured);
   fast[j].delay.push(.32f*send+.045f*a[j]-fast[j].gain*b[j]);
   float wet=a[j]+(.17f+.41f*p[Drip])*b[j];
   L+=wet*(j==0?.86f:j==1?.47f:-.21f);
   R+=wet*(j==2?.86f:j==1?.47f:-.21f);
  }
  l=.91f*saturate(1.3f*L);r=.91f*saturate(1.3f*R);
  motion=std::max(std::max(std::abs(l),std::abs(r)),motion*.999f);
 }
};