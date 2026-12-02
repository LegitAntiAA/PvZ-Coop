#pragma once
#include "FusionSourcePeaMine1007Graph41.h"
#include "FusionShooterParent41Rules.h"
#include <cmath>
namespace LawnFusion {
// Actual PotatoMine readiness/flash fields and PeaMine's independent shoot layer.
struct SourcePeaMine1007State41 {
 bool ready=false,isAready=false,invincible=false;
 float flashInterval=0,flashTime=0;
 SourceAttackTimeline41 secondary;
 uint32_t secondaryEvents=0;
};
inline bool SourcePeaMine1007Fresh41(const SourcePeaMine1007State41&s)
{
 const auto&t=s.secondary;
 return !s.ready&&!s.isAready&&!s.invincible&&!s.flashInterval&&!s.flashTime&&!t.ready&&t.phase==SourceAttackPhase41::Idle&&
  !t.loops&&!t.seconds&&!t.shootQueued&&!t.shoot2Queued&&!t.nearZombie&&!t.shotConsumed&&!t.blending&&
  t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.secondaryEvents;
}
inline bool SourcePeaMine1007FieldsValid41(uint16_t kind,bool source,const SourcePeaMine1007State41&s)
{
 if(!source||kind!=1007||!s.ready)return SourcePeaMine1007Fresh41(s);
 return std::isfinite(s.flashInterval)&&s.flashInterval>=.2f&&s.flashInterval<=6.f&&
  std::isfinite(s.flashTime)&&s.flashTime>=0&&s.flashTime<=6.f&&
  !s.secondary.shootQueued&&!s.secondary.shoot2Queued&&
  SourcePlantGraph41TimelineValid(SourcePeaMine1007Graph41::sideProfile,s.secondary,s.secondaryEvents,false);
}
inline bool SourcePeaMine1007AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::PlainPlant&&SourceShooterParent41Fresh(s.parent)&&
  s.interval>=.5f&&s.interval<=1.5f&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourcePeaMine1007Graph41::mainProfile,s.timeline,events,true):events==0);
}
}
