#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
namespace SourceUltimateCattail958Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition shot[]={{P::Shoot,1,0}},laser[]={{P::Shoot2,1,0}};
inline constexpr FusionSourceGraph313Edge empty[]={{2,0,0,1,false,true,true,laser,1},{1,0,0,1,false,true,true,shot,1}};
inline constexpr FusionSourceGraph313Edge ordinary[]={{2,.25f,0,.5f,false,true,true,laser,1},{0,0,0,.9360784f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Edge over[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker shots[]={{.083333336f,E::PlantAnimShoot41,0}},beam[]={{1.5f,E::PlantLaserUp958_41,0},{4.5f,E::PlantLaserOver958_41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"New State",nullptr,0,1,false,0,true,empty,2,nullptr,0,-1},
 {"shoot","shoot",.5f,1,false,1,false,ordinary,2,shots,1,-1},
 {"shoot2","shoot2",5,1,false,1,false,over,1,beam,2,-1}};
inline constexpr uint8_t indices[]={0,1,2};inline constexpr FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={958,states,3,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,true,"idle",1,false};
}
inline bool SourceUltimateCattail958AttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==300&&s.interval==.5f&&SourceShooterParent41StateValid(s.parent)&&!s.selfSpeedPresent&&!s.selfSpeed&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUltimateCattail958Graph41::profile,s.timeline,events,true):!events);}
}
