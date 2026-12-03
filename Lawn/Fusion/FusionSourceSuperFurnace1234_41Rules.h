#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
namespace SourceSuperFurnace1234Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{1,.25f,0,.75f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Marker marker[]={{.28333333f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"shoot","shoot",.33333334f,1,false,1,false,nullptr,0,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layer={0,indices,2,any,1,true};
inline constexpr FusionSourceGraph313 graph={1234,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,true,"idle",1};
}
inline bool SourceSuperFurnace1234AttackValid41(const SourcePlantAttack41State&s,uint32_t events){
 return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceSuperFurnace1234Graph41::profile,s.timeline,events,false):!events);
}
}
