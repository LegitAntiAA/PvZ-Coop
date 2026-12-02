#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
namespace SourceBambooDragon979_41 {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.8333333f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Edge exit[]={{0,.25f,0,.875f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker markers[]={{.6666667f,FusionSourceGraph313Event::PlantStartShooting41,0},{1.6166667f,FusionSourceGraph313Event::PlantEndShooting41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",1.5f,1,true,1,false,enter,1,nullptr,0,-1},
 {"shoot","shoot",2.f,1,false,1,false,exit,1,markers,2,-1}
};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={979,states,2,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases};
}
inline bool SourceBambooDragon979AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==4.f&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceBambooDragon979_41::profile,s.timeline,events,false):!events);}
}
