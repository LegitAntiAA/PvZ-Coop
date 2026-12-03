#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {namespace SourceThornsAloes1409Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.75f,false,true,true,shoot,1}},exit[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.6666667f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",1,1,true,1,false,enter,1,nullptr,0,-1},
 {"shoot","shoot",1.1666666f,1,false,1,false,exit,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1409,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1,false};
}
inline bool SourceThornsAloes1409AttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==1.5f&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceThornsAloes1409Graph41::profile,s.timeline,events,false):!events);}
}
