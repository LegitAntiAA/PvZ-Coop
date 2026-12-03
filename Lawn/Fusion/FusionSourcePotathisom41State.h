#pragma once
#include "FusionSourcePotathisom41Graph.h"
#include "FusionSourceDeathMine983_41Rules.h"
#include "FusionSourceIceMine1401_41Rules.h"
#include <cmath>
namespace LawnFusion {
struct SourcePotathisom41State {
 bool ready=false,isAready=false,invincible=false;
 float flashInterval=0,flashTime=0;
 SourceAttackTimeline41 flash;
 uint32_t flashEvents=0;
};
inline bool SourcePotathisom41Fresh(const SourcePotathisom41State&s)
{
 const auto&t=s.flash;
 return !s.ready&&!s.isAready&&!s.invincible&&!s.flashInterval&&!s.flashTime&&!t.ready&&t.phase==SourceAttackPhase41::Idle&&
  !t.loops&&!t.seconds&&!t.shootQueued&&!t.shoot2Queued&&!t.nearZombie&&!t.shotConsumed&&!t.blending&&t.outgoing==SourceAttackPhase41::Idle&&
  !t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.flashEvents;
}
inline bool SourcePotathisom41FieldsValid(uint16_t kind,bool source,const SourcePotathisom41State&s)
{
 if(!source||(kind!=1364&&kind!=983&&kind!=1401)||!s.ready)return SourcePotathisom41Fresh(s);
 if(kind==1401){auto copy=s;copy.ready=copy.isAready=copy.invincible=false;copy.flashInterval=copy.flashTime=0;
  return std::isfinite(s.flashInterval)&&s.flashInterval>=.2f&&s.flashInterval<=6&&s.flashTime==2&&SourcePotathisom41Fresh(copy);}
 const auto&profile=kind==983?SourceDeathMine983Graph41::flashProfile:SourceMine1364Graph41::flashProfile;
 return std::isfinite(s.flashInterval)&&s.flashInterval>=.2f&&s.flashInterval<=6&&std::isfinite(s.flashTime)&&s.flashTime>=0&&s.flashTime<=6&&
  !s.flash.shootQueued&&!s.flash.shoot2Queued&&SourcePlantGraph41TimelineValid(profile,s.flash,s.flashEvents,false);
}
inline bool SourcePotathisom41AttackValid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceMine1364Graph41::mainProfile,s.timeline,events,false):events==0);}
}
