#pragma once
#include "FusionPlantAttack41Rules.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Separate real derived fields; Plant.attributeCount is already canonical.
// The secondary cursor belongs to the actual second Animator layer309/946.
struct SourceSniperLeaves41State {
 int32_t craze1272=0;
 float crazeTimer1272=0;
 int32_t shootCount1290=0;
 bool superShoot309=false;
 float angle946=0;
 SourceAttackTimeline41 secondary;
 uint32_t secondaryEvents=0;
};
inline bool SourceSniperLeaves41SecondaryFresh(const SourceSniperLeaves41State&s)
{
 const auto&t=s.secondary;
 return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&
  !t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.secondaryEvents;
}
inline bool SourceSniperLeaves41Fresh(const SourceSniperLeaves41State&s)
{return !s.craze1272&&!s.crazeTimer1272&&!s.shootCount1290&&!s.superShoot309&&!s.angle946&&SourceSniperLeaves41SecondaryFresh(s);}
inline bool SourceSniperLeaves41FieldsValid(uint16_t kind,bool source,const SourceSniperLeaves41State&s)
{
 if(!source||(kind!=309&&kind!=946&&kind!=1272&&kind!=1290))return SourceSniperLeaves41Fresh(s);
 if(!std::isfinite(s.crazeTimer1272)||s.crazeTimer1272<0||s.crazeTimer1272>8||!std::isfinite(s.angle946))return false;
 if(kind!=1272&&(s.craze1272||s.crazeTimer1272))return false;
 if(s.craze1272<0||s.shootCount1290<0||s.shootCount1290>5||(kind!=1290&&s.shootCount1290))return false;
 if((kind!=309&&s.superShoot309)||(kind!=946&&s.angle946))return false;
 if(kind!=309&&kind!=946)return SourceSniperLeaves41SecondaryFresh(s);
 return !s.secondary.shootQueued&&!s.secondary.shoot2Queued&&!s.secondary.nearZombie&&!s.secondary.shotConsumed;
}
}
