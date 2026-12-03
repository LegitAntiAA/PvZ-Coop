#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
inline constexpr const char* SourceLotusAloes1227ShootPath41="ice2";
namespace SourceLotusAloes1227Graph41 {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge idleEdges[]={{1,.25f,0,.875f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Edge shootEdges[]={{0,.25f,0,.8333333f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker markers[]={{.8833333f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,idleEdges,1,nullptr,0,-1},
 {"shoot","shoot",1.5f,1,false,1,false,shootEdges,1,markers,1,-1}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={1227,states,2,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};
}
inline bool SourceLotusAloes1227AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&SourceShooterParent41Fresh(s.parent)&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceLotusAloes1227Graph41::profile,s.timeline,events,false):events==0);}
}
