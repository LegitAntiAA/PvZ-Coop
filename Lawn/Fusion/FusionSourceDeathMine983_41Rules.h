#pragma once
#include "FusionSourcePotathisom41Graph.h"
namespace LawnFusion {
namespace SourceDeathMine983Graph41 {
inline constexpr FusionSourceGraph313Condition condition[]={{FusionSourceGraph313Param::PlantRise41,1,0}};
inline constexpr FusionSourceGraph313Edge rise[]={{2,0,0,0,false,true,true,condition,1}};
inline constexpr FusionSourceGraph313Edge idle[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker markers[]={{0,FusionSourceGraph313Event::PlantStartRise41,0},{.8333333f,FusionSourceGraph313Event::PlantRiseOver41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,nullptr,0,nullptr,0,-1},
 {"in","in",1,1,true,1,false,rise,1,nullptr,0,-1},
 {"rise","rise",.8333333f,1,false,1,false,idle,1,markers,2,-1}};
inline constexpr uint8_t indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={983,states,3,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile mainProfile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1};p.primaryParameter=FusionSourceGraph313Param::PlantRise41;return p;}();
inline constexpr FusionSourceGraph313Edge flashEnd[]={{0,0,0,0,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State flashStates[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"flash","flash",.083333336f,1,false,0,false,flashEnd,1,nullptr,0,-1}};
inline constexpr uint8_t flashIndices[]={0,1};
inline constexpr FusionSourceGraph313Layer flashLayers[]={{0,flashIndices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 flashGraph={983,flashStates,2,flashLayers,1};
inline constexpr SourceAttackPhase41 flashPhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
// FlashSpeed has no source writer in PotatoMine; its controller default is1.
inline constexpr SourcePlantGraph41Profile flashProfile={&flashGraph,flashPhases,true,"idle",1,false,FusionSourceGraph313Param::Shoot2,nullptr,nullptr,ReadNativeSourceMine1364Flash41,WriteNativeSourceMine1364Flash41};
}
inline bool SourceDeathMine983AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceDeathMine983Graph41::mainProfile,s.timeline,events,false):events==0);}
}
