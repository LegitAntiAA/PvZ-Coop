#pragma once
#include "FusionSourcePotathisom41Graph.h"
namespace LawnFusion {
namespace SourceIceMine1401Graph41 {
inline constexpr FusionSourceGraph313Condition condition[]={{FusionSourceGraph313Param::PlantRise41,1,0}};
inline constexpr FusionSourceGraph313Edge rise[]={{2,0,0,1,false,true,true,condition,1}};
inline constexpr FusionSourceGraph313Edge idle[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,nullptr,0,nullptr,0,-1},
 {"Unearthed","Unearthed",.083333336f,1,true,1,false,rise,1,nullptr,0,-1},
 {"rise","rise",1,1,false,0,false,idle,1,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={1401,states,3,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1};p.primaryParameter=FusionSourceGraph313Param::PlantRise41;return p;}();
}
inline bool SourceIceMine1401AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceIceMine1401Graph41::profile,s.timeline,events,false):events==0);}
}
