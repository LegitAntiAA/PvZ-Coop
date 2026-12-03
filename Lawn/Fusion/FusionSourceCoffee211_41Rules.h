#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
namespace SourceCoffee211Graph41 {
inline constexpr FusionSourceGraph313Marker markers[]={{.55f,FusionSourceGraph313Event::PlantCoffee211Die41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",1,1,true,1,false,nullptr,0,nullptr,0,-1},
 {"active","active",.55f,1,false,1,false,nullptr,0,markers,1,-1}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={211,states,2,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};
}
inline bool SourceCoffee211AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&SourceShooterParent41Fresh(s.parent)&&
  !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceCoffee211Graph41::profile,s.timeline,events,false):events==0);
}
}
