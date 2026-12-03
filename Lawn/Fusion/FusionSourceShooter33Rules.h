#pragma once
#include "FusionPlantAttack41Rules.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceShooter33Profile41 {
 uint16_t kind,payload;float interval,idleDuration,idleSpeed,shootDuration,shootSpeed;
 uint8_t shootParameter,markers; // 0=fixed,1=Speed,2=shootSpeed.
 bool additive,anyShoot;float fade,exit,layerWeight;
 float marker[8];
 float exitFade=-1; // Negative inherits the original entry fade.
 uint16_t secondaryMask=0; // Actual AnimShoot2 markers; no extra persistent state.
};
inline constexpr SourceShooter33Profile41 kSourceShooter33Profiles41[]={
 {926,91,1.5f,2,1,.8333333f,1,1,2,false,false,.25f,.8333333f*.75f,1,{.33333334f,.6666667f}},
 {939,3,1.5f,1,1,.5f,1,2,1,true,true,.21043864f,-1,.97f,{.33333334f}},
 {939,3,1.5f,1,1,.5f,1,2,1,true,true,.21043864f,-1,.97f,{.33333334f}},
 {1302,9,1.5f,2,1,.5f,1,1,1,false,false,.25f,.375f,1,{.3f}},
 {901,3,1.5f,2,1.4f,1.9166666f,2.4f,1,4,true,false,0,1.9166666f,1,{.5833333f,.9166667f,1.25f,1.5833334f}},
 {237,129,1.5f,2,1,1,1,1,1,false,false,.25f,1,1,{.75f},0},
 {987,18,1.5f,2,1,1.9166666f,1.7f,1,4,false,false,.07769823f,1.9166666f*.8393982f,1,{.5f,.7f,.9f,1.6666666f},.16404015f,8},
 {988,95,1.5f,2,1,1.9166666f,1.7f,1,4,false,false,.07769823f,1.9166666f*.8393982f,1,{.5f,.7f,.9f,1.6666666f},.16404015f,8},
 {989,210,1.5f,2,1.3f,.41666666f,1,0,3,true,false,0,.41666666f,1,{.25f,.25f,.25f},0,6},
 {1004,2,1.5f,2,1,1,1,0,1,true,true,.25f,-1,1,{.75f}},
 {1005,3,3,2,1.4f,1,2,1,1,true,true,.25f,-1,1,{.6666667f}},
 {1216,0,1.5f,1,1,.5f,1,2,1,true,false,0,.5f,.97f,{.33333334f}},
 {1295,2,1.5f,2,1,.5f,1,1,1,true,true,.25f,-1,1,{.25f}},
 {1312,171,3,2,1,1.1f,1,0,1,false,false,.25f,.825f,1,{.9f}},
 {1443,97,1.5f,2,1.3f,1,2,1,1,true,false,0,1,1,{.6666667f}},
 {3000,3,3,2,1.4f,1.9166666f,2.4f,1,4,true,false,0,1.9166666f,1,{.5833333f,.9166667f,1.25f,1.5833334f}},
 {5001,97,1.5f,2,1.3f,1,2,1,1,true,false,0,1,1,{.6666667f}},
};
inline const SourceShooter33Profile41* FindSourceShooter33Profile41(uint16_t kind)
{for(const auto&p:kSourceShooter33Profiles41)if(p.kind==kind)return &p;return nullptr;}
inline bool SourceShooter33Phase41(SourceAttackPhase41 p)
{return p==SourceAttackPhase41::ShooterEmpty||p==SourceAttackPhase41::ShooterShoot;}
inline bool SourceShooter33TimelineStructural41(SourcePlantAttack41Policy policy,const SourceAttackTimeline41&t)
{
 if(policy!=SourcePlantAttack41Policy::Shooter||!t.ready||!SourceShooter33Phase41(t.phase)||
    t.nearZombie||t.shotConsumed||t.shoot2Queued||!std::isfinite(t.seconds)||t.seconds<0||t.seconds>2)return false;
 if(!t.blending)return t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;
 return SourceShooter33Phase41(t.outgoing)&&std::isfinite(t.outgoingSeconds)&&t.outgoingSeconds>=0&&t.outgoingSeconds<=2&&
  std::isfinite(t.fadeElapsed)&&std::isfinite(t.fadeDuration)&&t.fadeDuration>0&&t.fadeDuration<=.25f&&t.fadeElapsed>=0&&t.fadeElapsed<t.fadeDuration;
}
inline unsigned SourceShooter33Reached41(const SourceShooter33Profile41&p,float seconds)
{unsigned n=0;while(n<p.markers&&seconds>=p.marker[n])++n;return n;}
// Existing batchShotCount carries the two genuine event cursors, not time.
// Self-transitions may retain an unconsumed event on the outgoing shoot clip.
inline bool SourceShooter33TimelineValid41(const SourceShooter33Profile41&profile,const SourceAttackTimeline41&t,uint32_t events)
{
 const auto*p=&profile;if(!SourceShooter33TimelineStructural41(SourcePlantAttack41Policy::Shooter,t)||events>0xffff||p->markers>8)return false;
 const auto cursor=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds){
  if(phase==SourceAttackPhase41::ShooterShoot)return !loops&&seconds<=p->shootDuration;
  return p->additive?!loops&&seconds==0:seconds<p->idleDuration;
 };
 if(!cursor(t.phase,t.loops,t.seconds)||t.blending&&!cursor(t.outgoing,t.outgoingLoops,t.outgoingSeconds))return false;
 const unsigned current=t.phase==SourceAttackPhase41::ShooterShoot?SourceShooter33Reached41(*p,t.seconds):0;
 const unsigned outgoing=t.blending&&t.outgoing==SourceAttackPhase41::ShooterShoot?SourceShooter33Reached41(*p,t.outgoingSeconds):0;
 const float fade=t.phase==SourceAttackPhase41::ShooterShoot?p->fade:p->exitFade<0?p->fade:p->exitFade;
 return (events&255)==current&&(events>>8)==outgoing&&(!t.blending||t.fadeDuration==fade);
}
inline bool SourceShooter33TimelineValid41(uint16_t kind,const SourceAttackTimeline41&t,uint32_t events)
{const auto*p=FindSourceShooter33Profile41(kind);return p&&SourceShooter33TimelineValid41(*p,t,events);}
inline float SourceShooter33Rate41(const SourceShooter33Profile41&p,SourceAttackPhase41 phase,float speed,float shootSpeed)
{
 if(phase!=SourceAttackPhase41::ShooterShoot)return p.additive?0:p.idleSpeed*speed;
 return p.shootSpeed*(p.shootParameter==1?speed:p.shootParameter==2?shootSpeed:1.f);
}
inline void SourceShooter33ClearFade41(SourceAttackTimeline41&t,uint32_t&events)
{t.blending=false;t.outgoing=SourceAttackPhase41::Idle;t.outgoingLoops=0;t.outgoingSeconds=t.fadeElapsed=t.fadeDuration=0;events&=255;}
inline void SourceShooter33Enter41(const SourceShooter33Profile41&p,SourceAttackTimeline41&t,uint32_t&events,SourceAttackPhase41 phase)
{
 const unsigned old=events&255;
 const float fade=phase==SourceAttackPhase41::ShooterShoot?p.fade:p.exitFade<0?p.fade:p.exitFade;
 if(fade>0){t.blending=true;t.outgoing=t.phase;t.outgoingLoops=t.loops;t.outgoingSeconds=t.seconds;t.fadeElapsed=0;t.fadeDuration=fade;}
 else SourceShooter33ClearFade41(t,events);
 t.phase=phase;t.loops=0;t.seconds=0;events=fade>0?old<<8:0;
 if(phase==SourceAttackPhase41::ShooterShoot)t.shootQueued=false;
}
// Commit a single event/fade/exit boundary before invoking managed callbacks.
// In particular NutFume emits at .9 on the outgoing .825->idle transition.
inline bool StepSourceShooter33Timeline41(const SourceShooter33Profile41&profile,SourceAttackTimeline41&t,uint32_t&events,
 float speed,float shootSpeed,float dt,float&advanced,unsigned&emissions,uint32_t*eventKinds)
{
 advanced=0;emissions=0;if(eventKinds)*eventKinds=0;const auto*p=&profile;
 if(!SourceShooter33TimelineValid41(profile,t,events)||!std::isfinite(speed)||speed<=0||
    !std::isfinite(shootSpeed)||shootSpeed<=0||!std::isfinite(dt)||dt<0||dt>1)return false;
 if(!t.blending){
  if(t.shootQueued&&(p->anyShoot||t.phase==SourceAttackPhase41::ShooterEmpty))SourceShooter33Enter41(*p,t,events,SourceAttackPhase41::ShooterShoot);
  else if(t.phase==SourceAttackPhase41::ShooterShoot&&p->exit>=0&&t.seconds>=p->exit)SourceShooter33Enter41(*p,t,events,SourceAttackPhase41::ShooterEmpty);
 }
 float take=dt;enum Boundary{None,CurrentMarker,OutgoingMarker,Fade,Exit};Boundary edge=None;float mark=0;
 const auto rate=[&](SourceAttackPhase41 phase){return SourceShooter33Rate41(*p,phase,speed,shootSpeed);};
 const auto limit=[&](float seconds,Boundary candidate,float value){if(seconds>=0&&seconds<=take){take=seconds;edge=candidate;mark=value;}};
 const unsigned current=events&255,outgoing=events>>8;
 if(t.phase==SourceAttackPhase41::ShooterShoot&&current<p->markers)limit((p->marker[current]-t.seconds)/rate(t.phase),CurrentMarker,p->marker[current]);
 if(t.blending&&t.outgoing==SourceAttackPhase41::ShooterShoot&&outgoing<p->markers)limit((p->marker[outgoing]-t.outgoingSeconds)/rate(t.outgoing),OutgoingMarker,p->marker[outgoing]);
 if(t.blending)limit(t.fadeDuration-t.fadeElapsed,Fade,0);
 else if(t.phase==SourceAttackPhase41::ShooterShoot&&p->exit>=0)limit((p->exit-t.seconds)/rate(t.phase),Exit,p->exit);
 const auto advance=[&](SourceAttackPhase41 phase,uint32_t&loops,float&seconds){
  seconds+=take*rate(phase);
  if(phase==SourceAttackPhase41::ShooterEmpty){if(p->additive){seconds=0;loops=0;}
   else if(seconds>=p->idleDuration){const float whole=std::floor(seconds/p->idleDuration);loops+=uint32_t(whole);seconds=std::fmod(seconds,p->idleDuration);}}
  else seconds=(std::min)(seconds,p->shootDuration);
 };
 advance(t.phase,t.loops,t.seconds);if(t.blending){advance(t.outgoing,t.outgoingLoops,t.outgoingSeconds);t.fadeElapsed+=take;}
 if(edge==CurrentMarker||edge==Exit)t.seconds=mark;else if(edge==OutgoingMarker)t.outgoingSeconds=mark;
 unsigned nextCurrent=current,nextOutgoing=outgoing;
 const auto emit=[&](unsigned cursor){if(eventKinds)*eventKinds|=uint32_t((p->secondaryMask>>cursor)&1)<<emissions;++emissions;};
 // Unity clips may have several distinct callbacks at exactly the same time.
 // Consume the complete ordered group before validating the canonical cursor.
 while(t.phase==SourceAttackPhase41::ShooterShoot&&nextCurrent<p->markers&&t.seconds>=p->marker[nextCurrent]){emit(nextCurrent);++nextCurrent;}
 while(t.blending&&t.outgoing==SourceAttackPhase41::ShooterShoot&&nextOutgoing<p->markers&&t.outgoingSeconds>=p->marker[nextOutgoing]){emit(nextOutgoing);++nextOutgoing;}
 events=nextCurrent|(nextOutgoing<<8);
 if(edge==Fade||t.blending&&t.fadeElapsed>=t.fadeDuration)SourceShooter33ClearFade41(t,events);
 advanced=take;return SourceShooter33TimelineValid41(profile,t,events);
}
inline bool StepSourceShooter33Timeline41(const SourceShooter33Profile41&profile,SourceAttackTimeline41&t,uint32_t&events,
 float speed,float shootSpeed,float dt,float&advanced,unsigned&emissions)
{return StepSourceShooter33Timeline41(profile,t,events,speed,shootSpeed,dt,advanced,emissions,nullptr);}
inline bool StepSourceShooter33Timeline41(uint16_t kind,SourceAttackTimeline41&t,uint32_t&events,
 float speed,float shootSpeed,float dt,float&advanced,unsigned&emissions,uint32_t*eventKinds)
{const auto*p=FindSourceShooter33Profile41(kind);return p&&StepSourceShooter33Timeline41(*p,t,events,speed,shootSpeed,dt,advanced,emissions,eventKinds);}
inline bool StepSourceShooter33Timeline41(uint16_t kind,SourceAttackTimeline41&t,uint32_t&events,
 float speed,float shootSpeed,float dt,float&advanced,unsigned&emissions)
{return StepSourceShooter33Timeline41(kind,t,events,speed,shootSpeed,dt,advanced,emissions,nullptr);}
inline bool SourceShooter33ProjectileOrigin41(int from,uint16_t kind)
{if(from==1423&&kind==2)return true;const auto*p=from>=0?FindSourceShooter33Profile41(uint16_t(from)):nullptr;return p&&(p->payload==kind||from==987&&kind==208);}
inline int SourceShooter33Crack41(int hp,int maximum)
{
 const float health=float(hp),max=float(maximum),upper=(max+max)/3.f,lower=max/3.f;
 return health>upper?0:health>lower&&health<=upper?1:2; // ValueBetween B16D90: lower < value <= upper.
}
}
