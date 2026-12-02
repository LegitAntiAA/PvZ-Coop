#pragma once
#include "FusionSourceShooter33Rules.h"
#include "FusionAttributeClock41Rules.h"
#include <bit>
#include <cmath>
namespace LawnFusion {
inline bool SourceGatling41Kind(uint16_t kind){return kind==985||kind==1407;}
inline bool SourceGatling41TimerOwner(uint16_t kind)
{return kind==985||kind==1407||kind==1271||kind==1423||kind==1432||kind==1471;}
inline constexpr SourceAttackPhase41 kSourceGatlingShooting41=static_cast<SourceAttackPhase41>(19);
inline constexpr SourceShooter33Profile41 kSourceGatlingPumpkin41Profile={
 1407,0,3.f,2.f,1.f,.8333333f,1.f,1,6,true,false,0,.8333333f,1.f,
 {.25f,.33333334f,.41666666f,.5f,.5833333f,.6666667f}};
inline constexpr SourceShooter33Profile41 kSourceHelmetGatling41Profile={
 985,204,1.5f,2.f,1.f,1.3333334f,1.f,1,6,true,false,0,1.25f,1.f,
 {.33333334f,.5f,.6666667f,.8333333f,1.f,1.1666666f}};
inline const SourceShooter33Profile41* FindSourceGatling41Profile(uint16_t kind)
{return kind==1407?&kSourceGatlingPumpkin41Profile:kind==985?&kSourceHelmetGatling41Profile:nullptr;}
inline bool SourceGatling41ClockValid(const SourceAttributeClock41&c)
{return SourceAttributeClock41Valid(c)&&c.ready&&c.remaining>=0&&c.remaining<=.02f&&c.maximum==-1&&c.last>=0&&c.last<=.02f;}
inline bool SourceGatling41TimelineStructural(SourcePlantAttack41Policy policy,const SourceAttackTimeline41&t)
{
 if(policy!=SourcePlantAttack41Policy::Shooter||!t.ready||t.nearZombie||t.shotConsumed||t.shoot2Queued||
    !std::isfinite(t.seconds)||t.seconds<0||t.seconds>1.3333334f)return false;
 if(!t.blending)return t.phase==kSourceGatlingShooting41&&t.outgoing==SourceAttackPhase41::Idle&&
  !t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;
 return (t.phase==kSourceGatlingShooting41&&t.outgoing==SourceAttackPhase41::ShooterShoot&&t.fadeDuration==.08965671f||
  t.phase==SourceAttackPhase41::ShooterEmpty&&t.outgoing==kSourceGatlingShooting41&&t.fadeDuration==.051626086f)&&
  std::isfinite(t.outgoingSeconds)&&t.outgoingSeconds>=0&&t.outgoingSeconds<=1.3333334f&&
  std::isfinite(t.fadeElapsed)&&t.fadeElapsed>=0&&t.fadeElapsed<t.fadeDuration;
}
inline bool SourceGatling41TimelineValid(uint16_t kind,const SourceAttackTimeline41&t,uint32_t events)
{
 const auto*p=FindSourceGatling41Profile(kind);if(!p)return false;
 if(t.phase!=kSourceGatlingShooting41&&!(t.blending&&t.outgoing==kSourceGatlingShooting41))
  return SourceShooter33TimelineValid41(*p,t,events);
 if(!SourceGatling41TimelineStructural(SourcePlantAttack41Policy::Shooter,t)||events>0xffff)return false;
 if(kind==1407)return !t.blending&&t.phase==kSourceGatlingShooting41&&t.seconds<.16666667f&&events==0;
 if(t.phase==kSourceGatlingShooting41&&t.seconds>=1.f||
    t.phase==SourceAttackPhase41::ShooterEmpty&&(t.loops||t.seconds!=0)||events&255)return false;
 if(!t.blending)return events==0;
 if(t.outgoing==SourceAttackPhase41::ShooterShoot)
  return !t.outgoingLoops&&t.outgoingSeconds<=p->shootDuration&&(events>>8)==SourceShooter33Reached41(*p,t.outgoingSeconds);
 return t.outgoingSeconds<1.f&&(events>>8)==0;
}
inline bool SourceGatling41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceGatling41Profile(kind);
 return p&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==p->interval&&
  !s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&SourceGatling41TimelineValid(kind,s.timeline,events);
}
inline void EnterSourceGatling41(SourceAttackTimeline41&t,uint32_t&events,SourceAttackPhase41 target,float fade)
{
 const auto old=events&255;
 if(fade>0){t.blending=true;t.outgoing=t.phase;t.outgoingLoops=t.loops;t.outgoingSeconds=t.seconds;t.fadeElapsed=0;t.fadeDuration=fade;events=old<<8;}
 else {SourceShooter33ClearFade41(t,events);events=0;}
 t.phase=target;t.seconds=0;t.loops=0;
}
// Own serialized additive graphs; the base two-state stepper remains shared.
inline bool StepSourceGatling41Timeline(uint16_t kind,SourceAttackTimeline41&t,uint32_t&events,
 float speed,float timer,float dt,float&used,unsigned&emissions)
{
 used=0;emissions=0;const auto*p=FindSourceGatling41Profile(kind);
 if(!p||!SourceGatling41TimelineValid(kind,t,events)||!std::isfinite(timer)||timer<0||timer>5||
    !std::isfinite(speed)||speed<=0||!std::isfinite(dt)||dt<0||dt>1)return false;
 if(!t.blending){
  if(t.phase==kSourceGatlingShooting41&&timer==0)
   EnterSourceGatling41(t,events,SourceAttackPhase41::ShooterEmpty,kind==985?.051626086f:0.f);
  else if(kind==985&&t.phase==SourceAttackPhase41::ShooterShoot&&timer>0)
   EnterSourceGatling41(t,events,kSourceGatlingShooting41,.08965671f);
  else if(kind==1407&&t.phase==SourceAttackPhase41::ShooterEmpty&&timer>0)
   EnterSourceGatling41(t,events,kSourceGatlingShooting41,0.f);
 }
 if(t.phase!=kSourceGatlingShooting41&&!t.blending){
  // 985 Empty->supershoot has a serialized normalized .75 exit on a null
  // Motion. Its length is unbound: keep actual empty/idle presentation for a
  // public Shoot1 rage from this state. Gameplay Attribute pulses still run.
  return StepSourceShooter33Timeline41(*p,t,events,speed,1.f,dt,used,emissions);
 }
 float take=dt;enum Edge{None,OutgoingMarker,Fade};Edge edge=None;float mark=0;
 const auto limit=[&](float at,Edge next,float value){if(at>=0&&at<=take){take=at;edge=next;mark=value;}};
 const unsigned outgoing=events>>8;
 if(t.blending&&t.outgoing==SourceAttackPhase41::ShooterShoot&&outgoing<p->markers)
  limit((p->marker[outgoing]-t.outgoingSeconds)/speed,OutgoingMarker,p->marker[outgoing]);
 if(t.blending)limit(t.fadeDuration-t.fadeElapsed,Fade,0);
 const auto advance=[&](SourceAttackPhase41 phase,uint32_t&loops,float&seconds){
  if(phase==SourceAttackPhase41::ShooterEmpty){loops=0;seconds=0;return;}
  seconds+=take*speed;
  if(phase==kSourceGatlingShooting41){const float length=kind==1407?.16666667f:1.f;
   if(seconds>=length){const float whole=std::floor(seconds/length);loops+=uint32_t(whole);seconds=std::fmod(seconds,length);}}
  else seconds=(std::min)(seconds,p->shootDuration);
 };
 advance(t.phase,t.loops,t.seconds);
 if(t.blending){advance(t.outgoing,t.outgoingLoops,t.outgoingSeconds);t.fadeElapsed+=take;}
 if(edge==OutgoingMarker)t.outgoingSeconds=mark;
 if(t.blending&&t.outgoing==SourceAttackPhase41::ShooterShoot&&outgoing<p->markers&&t.outgoingSeconds>=p->marker[outgoing])
  {events=(outgoing+1)<<8;++emissions;}
 if(edge==Fade||t.blending&&t.fadeElapsed>=t.fadeDuration)SourceShooter33ClearFade41(t,events);
 used=take;return SourceGatling41TimelineValid(kind,t,events);
}
inline uint8_t SourceGatlingPumpkin41Crack(int health,int maximum,uint8_t previous)
{
 // Actual unchecked 2*max, signed integer division, and three strict tests.
 const auto twice=std::bit_cast<int32_t>(uint32_t(maximum)*2u);const int high=twice/3,low=maximum/3;
 if(health>high)return 0;if(health>low&&health<high)return 1;if(health<low)return 2;return previous;
}
}
