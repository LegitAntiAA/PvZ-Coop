#pragma once
#include "FusionSourceShooter33Rules.h"
#include "FusionAttributeClock41Rules.h"
#include <bit>
#include <cmath>
namespace LawnFusion {
inline bool SourceGatling41Kind(uint16_t kind){return kind==1407;}
inline bool SourceGatling41TimerOwner(uint16_t kind)
{return kind==985||kind==1407||kind==1423||kind==1432||kind==1471;}
inline constexpr SourceAttackPhase41 kSourceGatlingShooting41=static_cast<SourceAttackPhase41>(19);
inline constexpr SourceShooter33Profile41 kSourceGatlingPumpkin41Profile={
 1407,0,3.f,2.f,1.f,.8333333f,1.f,1,6,true,false,0,.8333333f,1.f,
 {.25f,.33333334f,.41666666f,.5f,.5833333f,.6666667f}};
inline const SourceShooter33Profile41* FindSourceGatling41Profile(uint16_t kind)
{return kind==1407?&kSourceGatlingPumpkin41Profile:nullptr;}
inline bool SourceGatling41ClockValid(const SourceAttributeClock41&c)
{return SourceAttributeClock41Valid(c)&&c.ready&&c.remaining>=0&&c.remaining<=.02f&&c.maximum==-1&&c.last>=0&&c.last<=.02f;}
inline bool SourceGatling41TimelineStructural(SourcePlantAttack41Policy policy,const SourceAttackTimeline41&t)
{
 return policy==SourcePlantAttack41Policy::Shooter&&t.ready&&t.phase==kSourceGatlingShooting41&&
  !t.blending&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&t.outgoing==SourceAttackPhase41::Idle&&
  !t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&std::isfinite(t.seconds)&&t.seconds>=0&&t.seconds<.16666667f;
}
inline bool SourceGatling41TimelineValid(uint16_t kind,const SourceAttackTimeline41&t,uint32_t events)
{
 const auto*p=FindSourceGatling41Profile(kind);if(!p)return false;
 if(t.phase==kSourceGatlingShooting41)return SourceGatling41TimelineStructural(SourcePlantAttack41Policy::Shooter,t)&&events==0;
 return SourceShooter33TimelineValid41(*p,t,events);
}
inline bool SourceGatling41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events)
{
 const auto*p=FindSourceGatling41Profile(kind);
 return p&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==p->interval&&
  !s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&SourceGatling41TimelineValid(kind,s.timeline,events);
}
// SuperGatlingPumpkin's actual additive graph: shoot must finish; the shooting
// bool is tested on its empty state. A running shooting loop exits immediately
// when ShootingUpdate clears that bool. Both transitions have zero fade.
inline bool StepSourceGatling41Timeline(uint16_t kind,SourceAttackTimeline41&t,uint32_t&events,
 float speed,float timer,float dt,float&used,unsigned&emissions)
{
 used=0;emissions=0;const auto*p=FindSourceGatling41Profile(kind);
 if(!p||!SourceGatling41TimelineValid(kind,t,events)||!std::isfinite(timer)||timer<0||timer>5||
    !std::isfinite(speed)||speed<=0||!std::isfinite(dt)||dt<0||dt>1)return false;
 if(t.phase==kSourceGatlingShooting41&&timer==0){t.phase=SourceAttackPhase41::ShooterEmpty;t.loops=0;t.seconds=0;}
 if(t.phase==SourceAttackPhase41::ShooterEmpty&&timer>0){t.phase=kSourceGatlingShooting41;t.loops=0;t.seconds=0;events=0;}
 if(t.phase==kSourceGatlingShooting41){
  t.seconds+=dt*speed;
  if(t.seconds>=.16666667f){const float whole=std::floor(t.seconds/.16666667f);t.loops+=uint32_t(whole);t.seconds=std::fmod(t.seconds,.16666667f);}
  used=dt;return SourceGatling41TimelineValid(kind,t,events);
 }
 return StepSourceShooter33Timeline41(*p,t,events,speed,1.f,dt,used,emissions);
}
inline uint8_t SourceGatlingPumpkin41Crack(int health,int maximum,uint8_t previous)
{
 // Actual unchecked 2*max, signed integer division, and three strict tests.
 const auto twice=std::bit_cast<int32_t>(uint32_t(maximum)*2u);const int high=twice/3,low=maximum/3;
 if(health>high)return 0;if(health>low&&health<high)return 1;if(health<low)return 2;return previous;
}
}
