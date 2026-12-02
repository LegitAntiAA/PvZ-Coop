#pragma once
#include "FusionPlantAttack41Rules.h"
#include <cmath>
namespace LawnFusion {
inline bool SourceSquashDrone41Phase(SourceAttackPhase41 p)
{return p==SourceAttackPhase41::DroneIdle||p==SourceAttackPhase41::DroneShoot;}
inline uint8_t SourceSquashDrone41Status(const SourceAttackTimeline41&t)
{return t.shootQueued||t.phase==SourceAttackPhase41::DroneShoot||(t.blending&&t.outgoing==SourceAttackPhase41::DroneShoot)?25:0;}
inline bool SourceSquashDrone41TimelineValid(SourcePlantAttack41Policy p,const SourceAttackTimeline41&t)
{
 if(p!=SourcePlantAttack41Policy::DamageOnly||!t.ready||!SourceSquashDrone41Phase(t.phase)||t.nearZombie||t.shoot2Queued||
    !std::isfinite(t.seconds)||t.seconds<0||!std::isfinite(t.outgoingSeconds)||!std::isfinite(t.fadeElapsed)||!std::isfinite(t.fadeDuration))return false;
 const bool idle=t.phase==SourceAttackPhase41::DroneIdle;
 if(idle?(t.seconds>=1||t.shotConsumed):(t.loops||t.seconds>1.875f||t.shotConsumed!=(t.seconds>=1.f)||t.shootQueued))return false;
 if(!t.blending)return t.outgoing==SourceAttackPhase41::Idle&&!t.outgoingLoops&&!t.outgoingSeconds&&!t.fadeElapsed&&!t.fadeDuration;
 if(t.outgoing==(idle?SourceAttackPhase41::DroneShoot:SourceAttackPhase41::DroneIdle)&&t.fadeElapsed>=0&&t.fadeElapsed<.25f&&t.fadeDuration==.25f)
  return idle?(!t.outgoingLoops&&t.outgoingSeconds>=1.875f&&t.outgoingSeconds<=2.125f):t.outgoingSeconds>=0&&t.outgoingSeconds<1;
 return false;
}
}
