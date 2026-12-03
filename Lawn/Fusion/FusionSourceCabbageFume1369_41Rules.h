#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourceCabbageFume1369Graph41 {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.875f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Edge leave[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker markers[]={{.5f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
 {"shoot","shoot",.68333334f,1,false,0,false,leave,1,markers,1,int16_t(FusionSourceGraph313Event::PlantDefaultStatus41)}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1369,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false};
}
inline bool SourceCabbageFume1369Attack41Valid(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceCabbageFume1369Graph41::profile,s.timeline,events,false):!events);}
}
