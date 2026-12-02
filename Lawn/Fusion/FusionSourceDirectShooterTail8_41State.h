#pragma once
#include "FusionPlantAttack41Rules.h"
#include <cstdint>
namespace LawnFusion {
// Actual Shieldshroom.awarded and the independent source Animator layer of
// SuperSeaShroom/AllPeater. Main cursor/parent/countdown remain shared policy6.
struct SourceDirectShooterTail8_41State {
 bool shieldAwarded43=false;
 SourceAttackTimeline41 secondary;
 uint32_t secondaryEvents=0;
};
inline bool SourceDirectShooterTail8SecondaryFresh41(const SourceDirectShooterTail8_41State&s)
{
 const auto&t=s.secondary;
 return !t.ready&&t.phase==SourceAttackPhase41::Idle&&!t.loops&&!t.seconds&&!t.shootQueued&&!t.nearZombie&&!t.shotConsumed&&!t.shoot2Queued&&
  !t.blending&&t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration&&!s.secondaryEvents;
}
inline bool SourceDirectShooterTail8Fresh41(const SourceDirectShooterTail8_41State&s)
{return !s.shieldAwarded43&&SourceDirectShooterTail8SecondaryFresh41(s);}
inline bool SourceDirectShooterTail8FieldsValid41(uint16_t kind,bool source,const SourceDirectShooterTail8_41State&s)
{
 if(!source||(kind!=43&&kind!=1470&&kind!=1175&&kind!=1347))return SourceDirectShooterTail8Fresh41(s);
 if(kind!=43&&kind!=1470&&s.shieldAwarded43)return false;
 if(kind==43||kind==1470)return SourceDirectShooterTail8SecondaryFresh41(s);
 return !s.secondary.shootQueued&&!s.secondary.shoot2Queued&&!s.secondary.nearZombie&&!s.secondary.shotConsumed;
}
}
