#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline bool SourceCabbageCannon41Kind(uint16_t kind){return kind==1342||kind==966;}
namespace SourceCabbageCannonGraph41 {
inline constexpr FusionSourceGraph313Condition shoot[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge any[]={{1,0,0,1,false,true,true,shoot,1}},exit[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.13333334f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"shoot","shoot",.6666667f,1,false,1,false,exit,1,marker,1,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,any,1,true};
inline constexpr FusionSourceGraph313 graph1342={1342,states,2,&layer,1},graph966={966,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile1342={&graph1342,phases,true,"idle",1},profile966={&graph966,phases,true,"idle",1};
inline const SourcePlantGraph41Profile&Profile(uint16_t k){return k==966?profile966:profile1342;}
}
inline bool SourceCabbageCannonAttackValid41(uint16_t k,const SourcePlantAttack41State&s,uint32_t events)
{return SourceCabbageCannon41Kind(k)&&s.policy==SourcePlantAttack41Policy::Shooter&&s.interval==.75f&&
 (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceCabbageCannonGraph41::Profile(k),s.timeline,events,false):!events);}
}
