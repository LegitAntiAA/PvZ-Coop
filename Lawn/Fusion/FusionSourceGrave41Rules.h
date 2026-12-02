#pragma once
#include "FusionSourcePlantGraph41.h"
#include <cmath>
namespace LawnFusion {
inline bool SourceGrave41Kind(uint16_t kind){return kind==239||kind==361;}
namespace SourceGraveGraph41 {
inline constexpr FusionSourceGraph313Condition condition[]={{FusionSourceGraph313Param::PlantBust41,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{2,.25f,0,.75f,false,true,true,condition,1}};
inline constexpr FusionSourceGraph313Edge afterPre[]={{1,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker preMarkers[]={{.5f,FusionSourceGraph313Event::PlantAnimBustUp41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,0,false,nullptr,0,nullptr,0,-1},
 {"bust","bust",2,2,true,1,false,nullptr,0,nullptr,0,-1},
 {"prebust","prebust",.5f,1,false,1,false,afterPre,1,preMarkers,1,-1}};
inline constexpr uint8_t indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,3,any,1,false}};
inline constexpr FusionSourceGraph313 graph={239,states,3,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1};p.primaryParameter=FusionSourceGraph313Param::PlantBust41;return p;}();
}
inline bool SourceGrave41OffsetValid(uint16_t kind,bool source,float offset)
{return (source&&SourceGrave41Kind(kind))?(std::isfinite(offset)&&offset>=0&&offset<=.677f):offset==0;}
inline bool SourceGrave41AttackValid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceGraveGraph41::profile,s.timeline,events,false):events==0);}
}
