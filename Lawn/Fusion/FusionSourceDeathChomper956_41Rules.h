#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {namespace SourceDeathChomper956Graph41 {
using E=FusionSourceGraph313Event;using P=FusionSourceGraph313Param;
inline constexpr FusionSourceGraph313Condition bite[]={{P::PlantBite41,1,0}},recover[]={{P::Shoot2,1,0}};
inline constexpr FusionSourceGraph313Edge idle[]={{1,.25f,0,.75f,false,true,true,bite,1}},bitten[]={{2,.109533966f,0,.91525406f,true,true,true,nullptr,0}},rest[]={{0,.25f,0,.9166667f,false,true,true,recover,1}};
inline constexpr FusionSourceGraph313Marker marker[]={{.65f,E::PlantAnimBite956_41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,idle,1,nullptr,0,-1},
 {"bite","bite",.85f,1,false,1,false,bitten,1,marker,1,-1},
 {"rest","rest",3,1,true,0,false,rest,1,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1,2};inline constexpr FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={956,states,3,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,P::Shoot2,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,P::PlantBite41};
}
inline bool SourceDeathChomper956AttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&SourcePlantGraph41TimelineValid(SourceDeathChomper956Graph41::profile,s.timeline,events,true);}
}
