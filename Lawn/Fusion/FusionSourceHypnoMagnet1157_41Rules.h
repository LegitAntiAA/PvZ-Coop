#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
namespace SourceHypnoMagnet1157Graph41 {
inline constexpr FusionSourceGraph313Condition summon[]={{FusionSourceGraph313Param::PlantSummon41,1,0}};
inline constexpr FusionSourceGraph313Edge idle[]={{1,.25f,0,.75f,false,true,true,summon,1}};
inline constexpr FusionSourceGraph313Edge leave[]={{0,.25f,0,.8648649f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker events[]={{.6666667f,FusionSourceGraph313Event::PlantAnimSummon41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,idle,1,nullptr,0,-1},
 {"attrack","attrack",1.85f,1,false,1,false,leave,1,events,1,-1}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1157,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::PlantSummon41};
}
inline bool SourceHypnoMagnet1157Attack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceHypnoMagnet1157Graph41::profile,s.timeline,events,false):!events);}
}
