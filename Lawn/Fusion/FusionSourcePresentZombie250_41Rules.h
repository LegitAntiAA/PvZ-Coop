#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourcePresentZombie250Graph41 {
inline constexpr FusionSourceGraph313Marker markers[]={{1.25f,FusionSourceGraph313Event::PlantPresentZombie250_41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idleAlmanac","idleAlmanac",2,1,true,0,false,nullptr,0,nullptr,0,-1},
 {"idle","idle",1.2666667f,1,true,1,false,nullptr,0,markers,1,-1}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={250,states,2,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};
}
inline bool SourcePresentZombie250AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&
  !s.timeline.shootQueued&&!s.timeline.shoot2Queued&&
  (!s.timeline.ready?events==0:SourcePlantGraph41TimelineValid(SourcePresentZombie250Graph41::profile,s.timeline,events,false));
}
}
