#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourceUltimateCorn943Graph41 {
// Actual additive shoot layer1: Any->Shoot/Shoot2, both without exit edges.
// The independent base layer loops idle4; its Super trigger has no ordinary writer.
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Condition shoot2[]={{FusionSourceGraph313Param::Shoot2,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{1,.25f,0,.75f,false,true,true,shoot,1},{2,.25f,0,.75f,false,true,true,shoot2,1}};
inline constexpr FusionSourceGraph313Marker m1[]={{.6666667f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Marker m2[]={{.6666667f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"shoot","shoot",1.1666666f,1,false,1,false,nullptr,0,m1,1,-1},
 {"shoot2","shoot2",1.5f,1,true,1,false,nullptr,0,m2,1,-1}};
inline constexpr uint8_t indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,3,any,2,true}};
inline constexpr FusionSourceGraph313 graph={943,states,3,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,true,"idle",1};
}
inline bool SourceUltimateCorn943AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==2.f&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUltimateCorn943Graph41::profile,s.timeline,events,true):!events);}
}
